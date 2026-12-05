"""Active judge: one model (default cx/gpt-6-astra) drives the council in a loop, choosing each step from a closed menu.

One command (from the repository root):
  python llm-council/active_judge/judge.py                 -> resumes from where it stopped (state.json)
  python llm-council/active_judge/judge.py --max-steps 40 --max-calls 80

It pauses (and exits) when it needs Claude or the owner:
  exit code 10 -> request for Claude in queue/NNN-claude.md; answer in queue/NNN-reply.md and run again
  exit code 11 -> question for the owner in queue/NNN-owner.md; answer in queue/NNN-reply.md and run again
                  (ask_owner is disabled by default, so this code should not appear)
  exit code 0  -> the judge closed the cycle (or the anti-looping brake closed it); do not relaunch, report to the owner
  exit code 12 -> step or call limit of this run reached; relaunch
Everything that happens is recorded in journal.md (readable) and state.json.

Origin: ported on 2026-12-05, by the owner's order, from the original implementation of this structure in another
of the owner's projects, so that TML uses the same structure. Differences from the original: everything is in
English (the TML standard),
the readable paths, the index (fixed-index.md), a fixed preamble sent to every voice (voice-preamble.md), and a
JSON extractor that survives code fences inside the judge's own document text.
See llm-council/README.md for the operating manual.
"""
import argparse
import concurrent.futures
import json
import pathlib
import re
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "llm-council"))
import call_model  # noqa: E402
from jev import jev  # noqa: E402

# The Windows console defaults to cp1252; one character outside it in the judge's text would crash the loop on print.
if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")

VOICES = {"A": "kimi/kimi-k3", "C": "cx/gpt-6.1-sol", "D": "cx/gpt-6-astra", "E": "kimi/kimi-k2.6", "F": "cx/gpt-5.6-terra"}
# G/H are Claude models reached through the gateway. Off while the gateway's Claude login is expired (HTTP 401).
# To switch them on: VOICES.update(CLAUDE_VOICES) and remove the "pending" note in rules.md.
CLAUDE_VOICES = {"G": "cc/claude-fable-5-1", "H": "cc/claude-sonnet-5-5"}
# The judge reads only inside these repository folders and these root files. Left out on purpose:
# .env, .git, .claude (agent memory), build and compiler-tml (frozen).
ALLOWED_DIRS = ("llm-council", "docs", ".rulebook", "compiler", "lib", "scripts")
ROOT_FILES = ("README.md", "CHANGELOG.md", "STATE.md", "AGENTS.md", "AGENTS.override.md", "CLAUDE.md", "VERSION", "tml.toml")
STATE, JOURNAL, QUEUE, OUTPUTS, DOCS = (HERE / "state.json", HERE / "journal.md", HERE / "queue", HERE / "outputs", HERE / "docs")
# fixed-index.md: short list, kept by Claude, of the project documents worth reading (goes whole into the prompt).
# voice-preamble.md: project context and answer rules, pasted at the top of every consultation.
FIXED_INDEX, PREAMBLE = HERE / "fixed-index.md", HERE / "voice-preamble.md"
# 9k truncated Claude's replies of up to 10k; 12k truncated voice answers (up to ~15k) and caused recovery requests.
# MAX_READ is 24k so that one file of a docs/analysis dossier (kept under ~20k characters each) is read whole.
MAX_READ, MAX_REPLY = 24_000, 10_500
# Anti-looping brake: in the original project the loop spun for ~600 steps producing only documents.
# Counts the steps since the last ask_claude of type experiment or code.
# From NO_EXPERIMENT_LIMIT on, only write, ask_claude (experiment/code) and finish are accepted.
# At NO_EXPERIMENT_LIMIT + GRACE_STEPS the loop ends by itself (exit code 0).
NO_EXPERIMENT_LIMIT, GRACE_STEPS = 30, 5
RESET_TYPES = ("experiment", "code")
# Compilation phase: the context grew without an index or a summary.
# docs/00-compiled.md: long-term memory, kept by Claude, goes whole into the prompt of every step.
# docs/00-document-index.md: one line per document, generated here on every run and on every write.
# Every COMPILE_EVERY judge steps the loop pauses by itself (exit code 10, type compilation) for Claude to update it.
COMPILED, DOC_INDEX = DOCS / "00-compiled.md", DOCS / "00-document-index.md"
COMPILE_EVERY, MAX_COMPILED = 50, 12_000


def now():
    return time.strftime("%Y-%m-%d %H:%M:%S")


def journal(text):
    with JOURNAL.open("a", encoding="utf-8") as f:
        f.write(text.rstrip() + "\n\n")


def safe(path):
    """Only relative paths inside the allowed folders, or the allowed root files; never .env."""
    p = (ROOT / path).resolve()
    rel = p.relative_to(ROOT)  # raises if it leaves the root
    at_root = len(rel.parts) == 1 and rel.parts[0] in ROOT_FILES
    if not (at_root or rel.parts[0] in ALLOWED_DIRS) or any(".env" in part for part in rel.parts):
        raise ValueError(f"path not allowed: {path}")
    return p


def read(path, limit=MAX_READ):
    t = safe(path).read_text(encoding="utf-8", errors="replace")
    return t if len(t) <= limit else t[:limit] + f"\n[... truncated: {len(t)} characters in total]"


def extract_json(text):
    """First JSON object of the answer, preferably the one after a ```json fence.

    raw_decode stops at the end of the object, so code fences inside the judge's own strings do not cut it short.
    """
    fence = text.find("```json")
    start = text.find("{", fence if fence >= 0 else 0)
    if start < 0:
        raise ValueError("no JSON object in the answer")
    obj, _ = json.JSONDecoder().raw_decode(text[start:])
    if not isinstance(obj, dict) or "action" not in obj:
        raise ValueError("object without an 'action' field")
    return obj


def index():
    lines = []
    if FIXED_INDEX.exists():
        lines += [FIXED_INDEX.read_text(encoding="utf-8").strip(), ""]
    lines.append("Experiment scripts and results (llm-council/bench):")
    for p in sorted((ROOT / "llm-council" / "bench").rglob("*")):
        if p.is_file() and p.suffix in (".md", ".json", ".py", ".txt", ".log", ".tml") and "__pycache__" not in p.parts:
            lines.append(f"{p.relative_to(ROOT).as_posix()} ({p.stat().st_size // 1024} KB)")
    lines += ["", "Judge documents and the latest voice outputs:"]
    for p in sorted(DOCS.glob("*")) + sorted(OUTPUTS.glob("*.md"))[-30:]:
        lines.append(f"{p.relative_to(ROOT).as_posix()} ({p.stat().st_size // 1024} KB)")
    return "\n".join(lines)


def doc_summary(text):
    m = re.search(r"^## Decision[^\n]*\n+(.+?)(?=\n#|\Z)", text, re.M | re.S)
    if m:
        chunk = m.group(1)
    else:
        body = re.sub(r"^#.*$", "", text, flags=re.M).strip()
        chunk = body.split("\n\n")[0] if body else "(empty)"
    chunk = " ".join(chunk.split())
    return chunk[:200] + ("…" if len(chunk) > 200 else "")


def write_doc_index():
    docs = sorted((p for p in DOCS.glob("*.md") if not p.name.startswith("00-")), key=lambda p: p.stat().st_mtime)
    lines = [f"# Index of the judge's documents (generated by judge.py at {now()}; do not edit)", "",
             "Oldest to newest. Each line: file, size, and the start of its Decision section (or of its first "
             "paragraph). The consolidated state is in docs/00-compiled.md; open a document only when you need "
             "the detail.", ""]
    for p in docs:
        lines.append(f"- `{p.name}` ({p.stat().st_size // 1024} KB): {doc_summary(p.read_text(encoding='utf-8'))}")
    DOC_INDEX.write_text("\n".join(lines) + "\n", encoding="utf-8")


def compiled():
    if not COMPILED.exists():
        return "(does not exist yet; it will be created in the next compilation phase)"
    t = COMPILED.read_text(encoding="utf-8")
    return t if len(t) <= MAX_COMPILED else t[:MAX_COMPILED] + "\n\n[compiled document truncated: tell Claude to condense it]"


def request_compilation(state):
    """Automatic pause for Claude to update the compiled document. Not a judge step; does not count for the brake."""
    since = COMPILED.stat().st_mtime if COMPILED.exists() else 0
    new_docs = [p.name for p in sorted(DOCS.glob("*.md"), key=lambda p: p.stat().st_mtime)
                if p.stat().st_mtime > since and not p.name.startswith("00-")]
    new_queue = [p.name for p in sorted(QUEUE.glob("*.md")) if p.stat().st_mtime > since]
    state["result_before_compilation"] = state.get("last_result")
    state["steps_since_compilation"] = 0
    request = (f"Automatic compilation phase (every {COMPILE_EVERY} judge steps; total step {state.get('total_steps', 0)}). "
               f"Update llm-council/active_judge/docs/00-compiled.md (up to {MAX_COMPILED // 1000} thousand characters), starting "
               "from the current compiled document and from what changed since the last compilation.\n\n"
               f"New or changed documents: {', '.join(new_docs) or 'none'}.\n"
               f"New or changed queue files: {', '.join(new_queue) or 'none'}.\n"
               "Steps of the period: see journal.md and the history in state.json.\n\n"
               "Keep the sections of the compiled document. Cite the source of every decision. Separate measured fact, "
               "decision (judgment) and proposal. Move what was closed to 'Decided; do not reopen' and record corrected "
               "errors under 'Recurring traps'. Do not decide anything new and do not run code. Then write "
               "queue/NNN-reply.md with only what changed (up to 1,500 characters).")
    return pause({"request": request, "type": "compilation"}, state, "claude")


def build_prompt(state):
    hist = "\n".join(state["history"][-20:]) or "(no steps yet)"
    return (f"# Compiled state of the council (docs/00-compiled.md, long-term memory kept by Claude; read before deciding)\n\n"
            f"{compiled()}\n\n"
            f"# Judge memory (written by you in the previous step)\n\n{state['memory']}\n\n"
            f"# Latest steps\n\n{hist}\n\n"
            f"# Result of the last step\n\n{state.get('last_result') or '(none)'}\n\n"
            f"# Project files you may read\n\n{index()}\n\n"
            f"# Limits of this run\n\nStep {state['run_steps'] + 1} of {state['max_steps']}; "
            f"external calls used {state['run_calls']} of {state['max_calls']}.\n\n"
            f"# Anti-looping brake\n\n{brake_notice(state)}\n\n"
            "Decide the next step. Answer only with the ```json block.")


def brake_notice(state):
    n = state.get("steps_without_experiment", 0)
    base = (f"Steps since the last ask_claude of type experiment or code: {n} of {NO_EXPERIMENT_LIMIT}. "
            "See the 'Anti-looping brake' section of the rules.")
    if n >= NO_EXPERIMENT_LIMIT:
        return (base + " LIMIT REACHED: only write, ask_claude (type experiment or code) and finish are accepted. "
                f"At {NO_EXPERIMENT_LIMIT + GRACE_STEPS} steps the loop ends by itself. "
                "If no experiment can be authorized, record the exact reason in docs/ and use finish.")
    if n >= NO_EXPERIMENT_LIMIT - 10:
        return base + " Close to the limit: drive the cycle to an experiment or code request, or to a recorded closing."
    return base


def brake_refusal(action, params, state):
    """Returns the refusal text if the brake blocks the action; None if the action may proceed."""
    if state.get("steps_without_experiment", 0) < NO_EXPERIMENT_LIMIT:
        return None
    if action in ("write", "finish"):
        return None
    if action == "ask_claude" and params.get("type") in RESET_TYPES:
        return None
    return (f"refused by the anti-looping brake: {state['steps_without_experiment']} steps without asking for an experiment "
            "or code. Only write, ask_claude (type experiment or code) and finish are accepted.")


def ask_decision(state, rules, model):
    msgs = [{"role": "system", "content": rules}, {"role": "user", "content": build_prompt(state)}]
    last = None
    for attempt in (1, 2, 3):
        try:
            text, meta = call_model.call(model, msgs, max_tokens=16000)
            state["run_calls"] += 1
            return extract_json(text), meta
        except Exception as e:  # answer out of format, network
            last = f"{type(e).__name__}: {e}"[:400]
            journal(f"*{now()}: invalid decision (attempt {attempt}): {last}*")
            msgs = msgs[:2] + [{"role": "user", "content": f"Your previous answer could not be used ({last}). "
                                                           "Answer only with one ```json block in the format of the rules."}]
            time.sleep(5)
    raise RuntimeError("the judge did not produce a valid decision: " + (last or ""))


# ------------------------------------------------------------------ actions
def act_read(params, state):
    parts = []
    for c in params.get("files", [])[:4]:
        try:
            parts.append(f"## {c}\n\n{read(c)}")
        except Exception as e:
            parts.append(f"## {c}\n\nERROR: {e}")
    return "\n\n".join(parts) or "no files requested: params.files must be a list of paths"


def act_consult(params, state):
    voices = [v for v in params.get("voices", []) if v in VOICES]
    if not voices:
        return "no valid voice in params.voices; the voices that can be consulted are: " + ", ".join(sorted(VOICES))
    label = re.sub(r"[^a-z0-9-]", "-", params.get("label", "consult").lower())[:40]
    body = params["instruction"]
    if PREAMBLE.exists():
        body = PREAMBLE.read_text(encoding="utf-8").strip() + "\n\n---\n\n# Request from the judge\n\n" + body
    for c in params.get("attachments", []):
        body += f"\n\n---\n\n# Attachment: {c}\n\n{read(c, 40_000)}"
    n = state["counter"] = state["counter"] + 1
    (OUTPUTS / f"{n:03d}-{label}-request.md").write_text(body, encoding="utf-8")

    def one(v):
        error = "empty answer"
        for attempt in (1, 2):
            try:
                text, meta = call_model.call(VOICES[v], [{"role": "user", "content": body}], max_tokens=24000)
                if text:
                    (OUTPUTS / f"{n:03d}-{label}-{v}.md").write_text(text + "\n", encoding="utf-8")
                    return v, text, meta
            except Exception as e:
                error = f"{type(e).__name__}: {e}"[:300]
                time.sleep(5)
        return v, None, {"error": error}

    with concurrent.futures.ThreadPoolExecutor(len(voices)) as ex:
        res = list(ex.map(one, voices))
    state["run_calls"] += len(voices)
    parts = []
    for v, text, meta in res:
        if text is None:
            parts.append(f"## Voice {v} ({VOICES[v]}): FAILED ({meta.get('error')})")
        else:
            path = f"llm-council/active_judge/outputs/{n:03d}-{label}-{v}.md"
            t = text if len(text) <= MAX_REPLY else text[:MAX_REPLY] + f"\n[... truncated; full text in {path}]"
            parts.append(f"## Voice {v} ({VOICES[v]}), saved in {path}\n\n{t}")
    return "\n\n".join(parts)


def act_jev(params, state):
    st = {}
    for k, v in params.get("state", {}).items():
        st[k] = read(v["file"], 30_000) if isinstance(v, dict) and "file" in v else v
    r = jev(call_model.load_env()["TYPESAFE_API_KEY"], st, params["questions"])
    state["run_calls"] += 1
    n = state["counter"] = state["counter"] + 1
    label = re.sub(r"[^a-z0-9-]", "-", params.get("label", "jev").lower())[:40]
    (OUTPUTS / f"{n:03d}-jev-{label}.json").write_text(json.dumps({"request": params, "answer": r}, ensure_ascii=False, indent=1),
                                                      encoding="utf-8")
    return json.dumps(r, ensure_ascii=False, indent=1)[:MAX_REPLY]


def act_write(params, state):
    name = re.sub(r"[^A-Za-z0-9_.-]", "-", pathlib.Path(params["file"]).name)
    if name.startswith("00-"):
        return ("refused: 00-* files belong to the compilation phase (Claude and judge.py). Write under another name; "
                "if the compiled document has an error, note it in your memory with the source and the next "
                "compilation fixes it.")
    (DOCS / name).write_text(params["content"], encoding="utf-8")
    write_doc_index()
    return f"written to llm-council/active_judge/docs/{name} ({len(params['content'])} characters)"


def pause(params, state, who):
    n = state["counter"] = state["counter"] + 1
    text = params.get("request") or params.get("question") or ""
    head = f"# Request {n:03d} for {'Claude' if who == 'claude' else 'the owner'}" + (f" ({params.get('type')})" if params.get("type") else "")
    (QUEUE / f"{n:03d}-{who}.md").write_text(f"{head}\n\nRecorded at {now()}.\n\n{text}\n", encoding="utf-8")
    state["waiting"] = {"number": n, "who": who, "reply": f"llm-council/active_judge/queue/{n:03d}-reply.md",
                        "type": params.get("type")}
    return f"paused: waiting for {state['waiting']['reply']}"


# ------------------------------------------------------------------ loop
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", default="cx/gpt-6-astra")
    ap.add_argument("--max-steps", type=int, default=40)
    ap.add_argument("--max-calls", type=int, default=80)
    ap.add_argument("--new-cycle", action="store_true",
                    help="first run of a new cycle: reset the brake and compilation counters (Claude has just "
                         "rewritten the 'Current cycle' section of docs/00-compiled.md)")
    a = ap.parse_args()
    for d in (QUEUE, OUTPUTS, DOCS):
        d.mkdir(exist_ok=True)
    rules = (HERE / "rules.md").read_text(encoding="utf-8")
    state = json.loads(STATE.read_text(encoding="utf-8"))
    state.update({"run_steps": 0, "run_calls": 0, "max_steps": a.max_steps, "max_calls": a.max_calls})
    if a.new_cycle:
        # The brake counts steps without an experiment inside one cycle. Left at its limit by the cycle that
        # closed, it would refuse the first consultation of the next one.
        if state.get("waiting"):
            print("refused: --new-cycle while a request waits for", state["waiting"]["reply"])
            sys.exit(1)
        state.update({"steps_without_experiment": 0, "steps_since_compilation": 0,
                      "last_result": "A new cycle was opened by voice B. Its question, expected product and completion "
                                     "criterion are in the 'Current cycle' section of docs/00-compiled.md, compiled "
                                     "again for this opening. Start at step 1 of the standard cycle."})
        journal(f"## {now()}: new cycle opened (brake and compilation counters reset)")
    if state.get("waiting"):
        reply = ROOT / state["waiting"]["reply"]
        if not reply.exists():
            print("still waiting for", state["waiting"]["reply"])
            sys.exit(10 if state["waiting"]["who"] == "claude" else 11)
        if state["waiting"].get("type") == "compilation":
            state["last_result"] = ((state.pop("result_before_compilation", None) or "(none)") +
                                    f"\n\n(Compiled document updated by Claude in request {state['waiting']['number']:03d}: "
                                    + read(state["waiting"]["reply"], 1_500) + ")")
        else:
            state["last_result"] = (f"Reply to request {state['waiting']['number']:03d}:\n\n"
                                    + read(state["waiting"]["reply"], 20_000))
        journal(f"### {now()}: reply received for request {state['waiting']['number']:03d}")
        state["waiting"] = None
    journal(f"## {now()}: run started (model {a.model})")
    write_doc_index()
    code = 12
    while state["run_steps"] < a.max_steps and state["run_calls"] < a.max_calls:
        if state.get("steps_since_compilation", 0) >= COMPILE_EVERY:
            r = request_compilation(state)
            code = 10
            journal(f"### {now()}: compilation phase: {r}")
            print("compilation phase:", r, flush=True)
            break
        decision, meta = ask_decision(state, rules, a.model)
        state["run_steps"] += 1
        state["total_steps"] = state.get("total_steps", 0) + 1
        state["steps_since_compilation"] = state.get("steps_since_compilation", 0) + 1
        action, params = decision.get("action"), decision.get("params") or {}
        state["memory"] = (decision.get("memory") or state["memory"])[:4000]
        line = f"step {state['total_steps']}: {action}: {decision.get('reason', '')}"[:300]
        state["history"].append(line)
        journal(f"### {now()}: {line}\n\n```json\n{json.dumps(params, ensure_ascii=False, indent=1)[:3000]}\n```")
        print(line, flush=True)
        resets = action == "ask_claude" and params.get("type") in RESET_TYPES
        refusal = None if resets else brake_refusal(action, params, state)
        state["steps_without_experiment"] = 0 if resets else state.get("steps_without_experiment", 0) + 1
        try:
            if refusal:
                r = refusal
            elif action == "read":
                r = act_read(params, state)
            elif action == "consult":
                r = act_consult(params, state)
            elif action == "jev":
                r = act_jev(params, state)
            elif action == "write":
                r = act_write(params, state)
            elif action == "ask_owner":
                r = ("action disabled (the owner's rule for this structure): settle the doubt by consulting all voices, "
                     "Claude (voice B) when code or feasibility is involved, and Jev for a discrete choice; record the "
                     "decision in docs/. If the decision is reserved for the owner (section 'Decisions reserved for the "
                     "owner' of the rules), write the recommendation in docs/ in a file whose name starts with "
                     "owner-pending- and carry on with whatever does not depend on it. "
                     f"Refused question: {params.get('question', '')[:1500]}")
            elif action == "ask_claude":
                r = pause(params, state, "claude")
                code = 10
            elif action == "finish":
                r, code = "cycle closed: " + params.get("conclusion", ""), 0
            else:
                r = f"unknown action: {action}. Use one of the actions of the rules."
        except Exception as e:
            r = f"ERROR while executing {action}: {type(e).__name__}: {e}"[:800]
        if code not in (0, 10, 11) and state["steps_without_experiment"] >= NO_EXPERIMENT_LIMIT + GRACE_STEPS:
            r += (f"\n\nAnti-looping brake: {state['steps_without_experiment']} steps without asking for an experiment or "
                  "code. Loop closed automatically; Claude takes the impasse to the owner.")
            code = 0
        state["last_result"] = f"Action {action}:\n\n{r}"
        journal(f"Result: {r[:1500]}")
        STATE.write_text(json.dumps(state, ensure_ascii=False, indent=1), encoding="utf-8")
        if code in (0, 10, 11):
            break
    if code == 12:
        journal(f"### {now()}: run limit reached")
    STATE.write_text(json.dumps(state, ensure_ascii=False, indent=1), encoding="utf-8")
    print("exit", code, state.get("waiting") or "")
    sys.exit(code)


if __name__ == "__main__":
    main()

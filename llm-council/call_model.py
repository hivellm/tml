"""Send prompts to models behind the local 9router gateway (OpenAI-compatible API) and record the real answers.

Usage (from the repository root):
  python llm-council/call_model.py ping MODEL [MODEL ...]   -> minimal call to see whether each model answers
  python llm-council/call_model.py batch TASKS_FILE.json    -> run the tasks in parallel

Tasks file: a list of objects
  {"id": "...", "model": "...", "prompt": "path of the input .md", "output": "path of the output .md",
   "system": "optional text", "max_tokens": 24000}

For each task it writes the answer to "output" and the metadata (model, duration, usage, stop reason) to
"output" + ".meta.json". On failure it writes "output" + ".error.txt".

Keys live only in .env at the repository root (NINEROUTER_BASE_URL, NINEROUTER_API_KEY). They are never
printed or written anywhere else.

Streaming is mandatory: without "stream": true the gateway has returned broken bodies.

Origin: ported on 2026-12-05 from the original implementation of this structure in another of the owner's
projects. See llm-council/README.md.
"""
import concurrent.futures
import json
import pathlib
import sys
import time
import urllib.error
import urllib.request

ROOT = pathlib.Path(__file__).resolve().parent.parent


def load_env():
    env = {}
    for line in (ROOT / ".env").read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line and not line.startswith("#") and "=" in line:
            key, value = line.split("=", 1)
            env[key.strip()] = value.strip().strip('"').strip("'")
    return env


def call(model, messages, max_tokens=24000, timeout=1500):
    """Call the model with streaming and return (text, metadata)."""
    env = load_env()
    url = env["NINEROUTER_BASE_URL"].rstrip("/") + "/chat/completions"
    body = {"model": model, "messages": messages, "max_tokens": max_tokens, "stream": True}
    req = urllib.request.Request(
        url,
        data=json.dumps(body).encode("utf-8"),
        headers={
            "Authorization": "Bearer " + env["NINEROUTER_API_KEY"],
            "Content-Type": "application/json",
            "Accept": "text/event-stream",
        },
        method="POST",
    )
    start = time.time()
    parts, reasoning = [], 0
    meta = {"requested_model": model, "answering_model": None, "stop_reason": None, "usage": None}
    with urllib.request.urlopen(req, timeout=timeout) as resp:
        kind = resp.headers.get("Content-Type", "")
        if "text/event-stream" not in kind:
            data = json.loads(resp.read().decode("utf-8"))
            choice = (data.get("choices") or [{}])[0]
            parts.append((choice.get("message") or {}).get("content") or "")
            meta["answering_model"] = data.get("model")
            meta["stop_reason"] = choice.get("finish_reason")
            meta["usage"] = data.get("usage")
        else:
            for raw in resp:
                line = raw.decode("utf-8", "replace").strip()
                if not line.startswith("data:"):
                    continue
                payload = line[5:].strip()
                if payload == "[DONE]":
                    break
                try:
                    event = json.loads(payload)
                except json.JSONDecodeError:
                    continue
                if event.get("model"):
                    meta["answering_model"] = event["model"]
                if event.get("usage"):
                    meta["usage"] = event["usage"]
                if event.get("error"):
                    raise RuntimeError("error in the stream: " + json.dumps(event["error"], ensure_ascii=False)[:500])
                for choice in event.get("choices") or []:
                    delta = choice.get("delta") or {}
                    if delta.get("content"):
                        parts.append(delta["content"])
                    r = delta.get("reasoning_content") or delta.get("reasoning")
                    if isinstance(r, str):
                        reasoning += len(r)
                    if choice.get("finish_reason"):
                        meta["stop_reason"] = choice["finish_reason"]
    meta["seconds"] = round(time.time() - start, 1)
    meta["discarded_reasoning_chars"] = reasoning
    text = "".join(parts).strip()
    meta["answer_chars"] = len(text)
    return text, meta


def run_task(t):
    output = ROOT / t["output"]
    output.parent.mkdir(parents=True, exist_ok=True)
    messages = []
    if t.get("system"):
        messages.append({"role": "system", "content": t["system"]})
    messages.append({"role": "user", "content": (ROOT / t["prompt"]).read_text(encoding="utf-8")})
    last_error = None
    for attempt in (1, 2):
        try:
            text, meta = call(t["model"], messages, max_tokens=t.get("max_tokens", 24000))
            if not text:
                raise RuntimeError("empty answer; metadata: " + json.dumps(meta, ensure_ascii=False))
            meta.update({"id": t["id"], "attempt": attempt, "prompt": t["prompt"],
                         "written_at": time.strftime("%Y-%m-%d %H:%M:%S")})
            output.write_text(text + "\n", encoding="utf-8")
            pathlib.Path(str(output) + ".meta.json").write_text(
                json.dumps(meta, ensure_ascii=False, indent=1), encoding="utf-8")
            return f"OK    {t['id']:<28} {t['model']:<24} {meta['seconds']:>7}s {len(text):>7} chars  stop={meta['stop_reason']}"
        except urllib.error.HTTPError as e:
            last_error = f"HTTP {e.code}: " + e.read().decode("utf-8", "replace")[:600]
        except Exception as e:  # network, timeout, interrupted stream
            last_error = f"{type(e).__name__}: {e}"[:700]
        time.sleep(3)
    pathlib.Path(str(output) + ".error.txt").write_text(last_error or "unknown error", encoding="utf-8")
    return f"ERROR {t['id']:<28} {t['model']:<24} {last_error}"


def main():
    if hasattr(sys.stdout, "reconfigure"):  # the Windows console defaults to cp1252
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    if len(sys.argv) >= 3 and sys.argv[1] == "ping":
        for model in sys.argv[2:]:
            try:
                text, meta = call(model, [{"role": "user", "content": "Answer with the single word: ok"}],
                                  max_tokens=2000, timeout=120)
                print(f"OK    {model:<26} {meta['seconds']:>6}s  answered_by={meta['answering_model']}  text={text[:40]!r}")
            except urllib.error.HTTPError as e:
                print(f"ERROR {model:<26} HTTP {e.code}: " + e.read().decode("utf-8", "replace")[:300])
            except Exception as e:
                print(f"ERROR {model:<26} {type(e).__name__}: {e}"[:400])
        return
    if len(sys.argv) == 3 and sys.argv[1] == "batch":
        tasks = json.loads((ROOT / sys.argv[2]).read_text(encoding="utf-8"))
        with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, len(tasks))) as ex:
            for line in ex.map(run_task, tasks):
                print(line, flush=True)
        return
    print(__doc__)


if __name__ == "__main__":
    main()

"""Calibrated judgments from Jev (TypeSafe System One), used by the active judge and by council scripts.

Jev does not write text. Given a state and a set of questions it returns probabilities, choices and scores.

As a module:
  from jev import jev
  r = jev(key, {"field": "text"}, {"id": {"type": "noul|choice|score", "instructions": "...", "criteria": ...}})

Directly, only to check that the key and the service answer (from the repository root):
  python llm-council/jev.py ping

Question types:
  noul    -> probability of "yes"; takes no criteria
  choice  -> criteria is an object {"option": "description"}; returns the choice and the probability of each option
  score   -> criteria is a list of levels in increasing order; returns the score and a confidence

The key lives in .env (TYPESAFE_API_KEY) and is never printed.
Jev does not go through the 9router gateway; it is called on its own API.

Origin: function ported on 2026-12-05 from the original implementation of this structure in another of the
owner's projects. See llm-council/README.md.
"""
import json
import pathlib
import sys
import urllib.error
import urllib.request

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import call_model  # noqa: E402


def jev(key, state, questions):
    body = json.dumps({"model": "jev-latest", "state": state, "questions": questions}).encode("utf-8")
    req = urllib.request.Request("https://api.typesafe.ai/v1/systemone", data=body, method="POST",
                                 headers={"Authorization": "Bearer " + key, "Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req, timeout=120) as r:
            d = json.load(r)
            return {"answers": d["answers"], "usage": d.get("usage")}
    except urllib.error.HTTPError as e:
        return {"error": f"HTTP {e.code}: {e.read().decode('utf-8', 'replace')[:400]}"}
    except Exception as e:  # network, timeout
        return {"error": f"{type(e).__name__}: {e}"[:400]}


def main():
    if len(sys.argv) == 2 and sys.argv[1] == "ping":
        key = call_model.load_env()["TYPESAFE_API_KEY"]
        r = jev(key, {"sentence": "Two plus two equals four."},
                {"is_true": {"type": "noul", "instructions": "Is the statement in `sentence` true?"}})
        if "error" in r:
            print("ERROR jev", r["error"])
            sys.exit(1)
        print("OK    jev  is_true=%.2f" % r["answers"]["is_true"]["noul"])
        return
    print(__doc__)


if __name__ == "__main__":
    main()

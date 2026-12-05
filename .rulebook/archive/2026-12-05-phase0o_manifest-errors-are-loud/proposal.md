# Proposal: phase0o_manifest-errors-are-loud

## Why
A `tml.toml` that cannot be read is treated as if no manifest existed, with no message. That is how a comment added on 2026-07-20 disabled workspace discovery for months without anyone being told (December 2026 review, G-080 and G-084). The reader also accepts malformed lines it should refuse (G-087 and the review of the v0.3.91 repair, `llm-council/active_judge/queue/008-reply.md`).

## What Changes
A manifest that exists and cannot be parsed stops the command with the file, line and reason. The reader rejects the malformed inputs found in the review. Manifests that parse today keep parsing with the same result.

## Impact
- Affected specs: docs/specs (manifest page, if the error text is documented there)
- Affected code: compiler/src/cli/builder/build_config.cpp and the callers that load a manifest; compiler/tests/cli/manifest_parser_test.cpp
- Breaking change: YES for a project whose tml.toml is malformed today: the command stops with a message instead of silently ignoring the manifest
- User benefit: A broken manifest is reported at once instead of degrading every command without a word

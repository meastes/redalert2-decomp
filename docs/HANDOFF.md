# Handoff — original-target decompilation

Current state only. Numbers: [STATUS.md](STATUS.md). Workflow: [process](ORIGINAL_TARGET_PROCESS.md).
Commands: [build](ORIGINAL_TARGET_BUILD.md). Matching rules: [VC6 notes](VC6_MATCHING_NOTES.md). Rulings:
[DECISIONS.md](DECISIONS.md). The dated log up to 2026-12-02 (owner periods, lane results, rulings as they
happened) is [history/HANDOFF_LOG_2026-11.md](history/HANDOFF_LOG_2026-11.md); older periods are in
[history/](history/).

## Done

- **Every code function is matched (2026-12-02).** The last two parked functions landed on the user's word:
  OwnerDraw::List_Proc 0x5F6690 and OwnerDraw::Init_Control_Animation 0x5E8130 (with its helper
  Control_Animation_Loops 0x5E1490), each with one statement flagged `[evidenced-no-op]` whose sister-image
  condition is recorded as unmet (DECISIONS, the two 2026-12-02 rows). Reproduced .text 99.97%; 18,018 functions
  in 444 units; parked 0. The remaining 0.03% of .text (about 1.1 KB, no C/C++ function among it) is still taken
  from the original; STATUS's ledger lines say what it is (for example the 33 import thunks no real input
  reproduces).
- **One tree at the root** since the layout move of 2026-11-25 (`src/`, `include/`, `asm/`, catalog
  `manifests/catalog/`). The earlier tree is the tag `src-final`; its catalog `manifests/original_target/` stays
  read-only as evidence. The native ports and the Yuri's Revenge port live in github.com/meastes/redalert2-modern,
  which vendors this tree at a pinned commit.
- **Whole-file build exact** at every landing (4,485,392 bytes, SHA256 `e6418111…e70f`).

## In flight

- **Data as source** (secondary goal, user 2026-12-02; acceptance and .text unchanged): 64.8% authored, 90.4% with
  the generated fastmath tables (STATUS; by kind in [DATA_AS_SOURCE.md](DATA_AS_SOURCE.md)). The worklist is
  `data\data_worklist_1202.csv` in the Windows coordination folder (referenced ranges first). The Windows Codex
  workers are paused on the user's word (2026-12-02); they resume only when the user says so.
- **Quality review clean-up** (review session, 2026-12-02; the user approved batches 1, 2 and 6 first; the list is
  `private/dossiers/review-quality/section.md`): lanes O274/O275 on tools, provenance.csv and tests (batch 1);
  lane O276 on the public face and documents (batches 2 and 6); an AGENTS.md restructure goes up as a PR for the
  user (item 27). Batches 3-5 (comments and whitespace, byte-neutral source tidying, retired tools) follow.
- **Open with the user:** licence wording for THIRD_PARTY.md and LICENSE.md (draft in
  `private/dossiers/o276/licence_draft.md`); removing local details from git history (a rewrite).

## Next

- Data as source: next ranges from the worklist when the workers resume.
- Review batches 3-5 in the order the review lists them; every source change goes through the whole-file build.

## Environment

- Python with capstone/pefile: `private/matching-pilot/20261020T123117Z/env/bin/python` (`RA2_PYTHON` for
  `build.command`/`test.command`; put its folder first on `PATH` for the tools).
- A fresh worktree needs the `private/` link and a `build/` folder, then copies
  `build/r/{check,last,rebuild-config.json,xcu-table.json}` from a gated checkout before `./build.command`; it may
  point `RA2_OBJECT_CACHE` at that checkout's `build/object-cache`. For `status.py`, copy
  `build/status-history-cache.json` from the main checkout first (30+ min to seconds).
- On the owner's Mac `cp`/`mv`/`rm` are interactive aliases: use `/bin/cp -f` etc.; zsh noclobber is on (`>|`).
- Landing: `private/tools/land_rebuild_lane.sh` (catalog, structure gate, whole-file build, progress.csv); publish
  with `private/tools/publish_github.sh` after each commit to main. Never amend a commit a landing has seen.
- Held functions and packages go up as PRs in meastes/redalert2-decomp; merge main into a PR branch before review
  (catalog conflicts: restore a consistent catalog from the branch, then run `rebuild.py catalog`).
- Standing reference pulls at each landing (at most hourly): `private/reference/ra2-decomp` and
  `private/reference/mischa85-RedAlert2` (`private/tools/pull_references.sh`).
- Windows PC: host, key and mount are in the owner's private notes and `private/tools/sync_windows.sh`. Mirror
  `C:\ra2\repo`, worktrees `C:\ra2\w\codex1..4`, remote-compile jobs `C:\ra2\remote`.
- Cold storage: `private/tools/move_cold.sh`.

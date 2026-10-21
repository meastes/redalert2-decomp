# Handoff — original-target decompilation

Accepted state: through A15 (`2fab41ad`), numbers in [STATUS.md](STATUS.md).
Workflow: [process](ORIGINAL_TARGET_PROCESS.md). Tools/commands:
[build](ORIGINAL_TARGET_BUILD.md). Older per-batch detail: [history/](history/).
The sustained recovery goal is active and incomplete; its text is unchanged.

## 2026-10-20 process reset

The user approved a throughput-oriented workflow (see [AGENTS.md](../AGENTS.md)):
iterate on near misses instead of closing them, score candidates with
`diff_candidate.py`, seed from Ghidra with `seed_candidate.py`, sweep with
`sweep_seeds.py`, select by class with `class_inventory.py`, independent review
only for logic/bounds/policy changes, full build before commits only, generated
status. Earlier "closed at zero", "no steering/tuning" and "do not reopen" holds
in history notes are lifted: they are resumable misses. Original-bound, reference
and padding holds still stand; those are evidence questions, not effort limits.

Trial evidence for the new loop (scratch only, nothing accepted):

- `build/sweep-trial/queue.md`: 300 unrecovered functions seeded and compiled in
  3.6 minutes; 230 compiled, **34 byte-exact from unedited Ghidra seeds**
  (786 body bytes), 26 more scoring ≥75.
- The closed A16 6B1710 first model scores 64 (`diff_candidate.py`, 245-byte
  frozen bound): same calls and constants, differences in register choice and
  store scheduling. A normal iteration target.

Build speed: `build.py` now compiles all 50 groups in one CrossOver session;
a full fresh build takes ~45s instead of ~310s and still matches every target
byte (`build/single-session-fresh/`). **Pending independent review** (build-logic
change authored by the owner). Plain Wine 11.18 is now the default host
(see build doc): full build 35s, `diff_candidate.py` ~2s per run, output
identical to CrossOver. The launcher change is also pending review.

## Next work, in order

1. **Promote the sweep's byte-exact seeds.** Build a population manifest from
   `build/sweep-trial/results.jsonl` rows with `byte_exact` (frozen inventory
   bound, gap-inventory padding, references from `@ref` comments and
   address-named symbols), run `compile_candidates.py`, install under
   descriptive names, build, commit. Then run the full sweep (all ~9K remaining
   contiguous functions, roughly 2 hours of unattended compile) and repeat.
2. **Work the near-miss queue** (score ≥75) with `diff_candidate.py --watch`.
3. **Class sweeps.** Start with the 135-slot vtable hierarchy in
   `build/classes/classes.md` (`0079cbbc`, `007addf8`, `007a3540`, `007a12a0`,
   `007acb80`, `0079b12c` share 79–98 slots): recover the shared base layout from
   its vptr writers into `src/shared/`, then seed and iterate its members.
4. **Resume A16 models with the diff tool:** 6B1710 (64), frame scroll
   410C50/775D60, the seven ready storage-assignment first sources
   (`recovery-a16-storage-assignment/`) and the cell-flag pair 4732D0/473700
   (`recovery-a16-cell-flags/`, original evidence ready, no source yet).
   Private roots are under `private/original-target-20261020/`.

## Environment

- Python with capstone/pefile: `private/matching-pilot/20261020T123117Z/env/bin/python`
  (set `RA2_PYTHON` for `build.command`/`test.command`).
- Working copy: `~/Code/redalert2-native` on the internal SSD. The USB copy at
  `/Volumes/Lesalia/Code/redalert2-native` is the pre-move original; delete it
  only after confirming the SSD copy builds.

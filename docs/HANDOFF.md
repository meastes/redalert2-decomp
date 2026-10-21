# Handoff — original-target decompilation

Accepted state: through A15 (`2fab41ad`), numbers in [STATUS.md](STATUS.md).
Workflow: [process](ORIGINAL_TARGET_PROCESS.md). Tools/commands:
[build](ORIGINAL_TARGET_BUILD.md). Older per-batch detail: [history/](history/).
The sustained recovery goal is active and incomplete; its text is unchanged.

## 2026-10-20 process reset

The user approved a throughput-oriented workflow (see [AGENTS.md](../AGENTS.md)):
iterate on near misses instead of closing them, score candidates with
`diff_candidate.py`, seed from Ghidra with `seed_candidate.py`, sweep with
`sweep_seeds.py`, select by class with `class_inventory.py`, no separate
reviewer requirement, full build before commits only, generated status. Earlier "closed at zero", "no steering/tuning" and "do not reopen" holds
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
byte (`build/single-session-fresh/`). Plain Wine 11.18 is now the default host
(see build doc): full build 35s, `diff_candidate.py` ~2s per run, output
identical to CrossOver.

## Next work, in order

1. **Pass 5 bodies** (`inventory/seeded-pass5`, in progress or done): Ghidra
   flagged operator new/delete and two other returning functions as no-return,
   splitting 3,249 bodies. `repair_bodies.py` merged 2,797 from original bytes
   (2,775 applied by `ghidra/RepairBodies.java`, exported with `-noanalysis`).
   When the export completes: put `seeded-pass5` first in `inventory.PASSES`,
   run `refine_gaps.py` on it, sweep the repaired entries, promote. Pass 4
   (`FixNoReturn.java` with fixup) merged neighbours and is not used.
2. **Unified sweep** `build/sweep2` (all unrecovered functions, improved
   generator) is resumable; promote its exact rows with `promote_sweep.py`.
3. **Class work** (readable source; see `docs/VC6_MATCHING_NOTES.md`):
   - RawFileClass: 15 methods accepted; constructor, destructor and both
     scalar deleting destructors plus FileClass defaults are drafted in
     `build/class-work/RawFileClass/` and plan `rawfileclass-plan-v4.json`
     (needs pass 5 for the FileClass deleting destructor's bound). The audit
     accepts compiler COMDAT copies (vtables, deleting destructors) only when
     they equal original bytes at their bound address.
   - BufferIOFileClass: 13 methods accepted; constructors pending (same path).
   - Next: CDFileClass (search drives, 0x46F000-0x470400), MixFileClass, then
     CCFileClass (0x469000-0x469400) which serves files from mixfiles.
4. Near-miss queue (score >= 75) with `diff_candidate.py --watch`; run
   `permute_seeds.py` on it for signedness.

Interactive compiles use `private/original-target.interactive.json` (own Wine
prefix and lock) so they never wait behind sweeps.

## Environment

- Python with capstone/pefile: `private/matching-pilot/20261020T123117Z/env/bin/python`
  (set `RA2_PYTHON` for `build.command`/`test.command`).
- Working copy: `~/Code/redalert2-native` on the internal SSD. The USB copy at
  `/Volumes/Lesalia/Code/redalert2-native` is the pre-move original; delete it
  only after confirming the SSD copy builds.

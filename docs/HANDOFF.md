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

Build speed: `build.py` compiles every group (about 1,700, one per
population/option set or separate template unit) in four concurrent Wine
sessions in one prefix (`parallel_sessions` in the config, default 4); a full
fresh build takes about 3.7 minutes. Plain Wine 11.18 is the host (see build
doc); `diff_candidate.py` takes about 2s per run.

## Next work, in order

State (2026-10-20, late): 259,703 matched body bytes (6.89%). Readable class
source complete for the file family: FileClass/RawFileClass (23 functions,
RawFile.cpp), BufferIOFileClass (17), CDFileClass (6 core), CCFileClass (14),
Buffer (8). Inventory pass 5 (repaired no-return splits) is primary.

1. **Sweeps** (resumable, promote with `promote_sweep.py`, then
   `organize_by_class.py`, build, commit):
   `build/sweep-pass5b` (repaired bodies, sweep-b prefix) and `build/sweep2`
   (all unrecovered). About 25% of repaired bodies match from seeds.
2. **Workers** (background subagents, outputs in `build/class-work/`):
   INIClass (`INIClass/plan.json`) and VectorClass/DynamicVectorClass templates
   (`Vectors/plan.json`). Review their drafts, copy proposed headers into
   `src/shared/`, run `accept_sources.py` on the plans, build, commit.
3. **Class work queue**: CD/DiskSwap (needed for CCFileClass::Error at
   0x469000), CDFileClass search-drive statics (0x46F8C0-0x46FE70,
   0x470090-0x4702B0), MixFileClass (0x595AA0 area), Straw/Pipe family,
   then larger subsystems by original source file
   (`docs/ORIGINAL_SOURCE_FILES.md`: files are linked alphabetically).
4. Near misses: `permute_seeds.py` on sweep rows scoring >= 75.

Workflow per class: header with `// +0xNN` members in `src/shared/`, drafts
with `class_seed.py`, iterate with `diff_candidate.py` (concatenate the unit
and pass `--symbol` when methods inline each other), accept the whole unit in
address order with `accept_sources.py`, full build, commit. Record names in
`manifests/symbols.json`. Rules that made classes match:
`docs/VC6_MATCHING_NOTES.md`.

## Environment

- Python with capstone/pefile: `private/matching-pilot/20261020T123117Z/env/bin/python`
  (set `RA2_PYTHON` for `build.command`/`test.command`).
- Working copy: `~/Code/redalert2-native` on the internal SSD. The USB copy at
  `/Volumes/Lesalia/Code/redalert2-native` is the pre-move original; delete it
  only after confirming the SSD copy builds.

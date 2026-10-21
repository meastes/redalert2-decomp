# Handoff — original-target decompilation

Accepted state: numbers in [STATUS.md](STATUS.md) (generated per commit).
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

State (2026-10-21): see STATUS.md. Readable class units: file family
(RawFile/BufferIO/CD/CC file classes, Buffer), Straw/Pipe and the
LCW/LZO/Blowfish/PK/Random stream classes, INIClass (complete), Wstring,
MixFileClass<CCFileClass>, Surface/XSurface/BSurface/DSurface (partial),
vector templates. Workers deliver plans in `build/class-work/*-plan-*.json`.

1. **Automated population** (resumable): `sweep_seeds.py` seeds and scores;
   `repair_seeds.py` fixes compile failures from CL diagnostics;
   `permute_seeds.py` (signedness, global signedness, comparison order)
   turns near misses exact; `promote_sweep.py` accepts exact rows (rows with
   a `source` field use that adjusted source). Then `organize_by_class.py`,
   build, commit. In flight: `build/permute-near` (near misses of sweep2,
   pass5b), then permute the repaired near misses (`build/repair-*`).
2. **Workers** (two background subagents): stream worker on LZO do_compress,
   Random3Class, SHAEngine, PKey; surface worker on DSurface completion and
   Display.CPP. Integrate: copy headers from their `shared/` folders, run
   their plans with `accept_sources.py`, build, commit.
3. **Class queue** after that: the movie unit 0x5A1470–0x5A1FBF (a 0x4C-byte
   VQA wrapper initialised at 0x5A1710, VQMovieHandle/BinkMovieHandle, the
   filename factories 0x5A1BB0/0x5A1D30; VQA player 0x71Cxxx and Bink wrapper
   0x42FEE0–0x430820 unrecovered), MSEngine/MS*Anim (0x5AC850–0x5B4670), CD/DiskSwap (CCFileClass::Error 0x469000),
   CDFileClass search-drive statics, then subsystems by original source file
   (`docs/ORIGINAL_SOURCE_FILES.md`).

Audit capabilities added this phase (all in `verify_manifest.py`): verified
COMDAT duplicates (vtables, literals, `??_G`), vtable slots naming
unrecovered virtuals (original slot must be a code address), zero-fill
globals and the empty literal, `.CRT$XC` initializer registrations,
switch tables after a body (`switch_data_bytes`), compiler-local labels,
single-variant class units, replacements claiming the following padding gap.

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

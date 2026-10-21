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

State: see STATUS.md. Readable class units so far: file classes, Straw/Pipe
and the LCW/LZO/Blowfish/PK/Random streams, SHA/PKey/MPMath, INIClass,
Wstring, MixFileClass, the Surface/XSurface/BSurface/DSurface hierarchy and
blitters, Blit.cpp, WWMouseClass, movie playback, PixelFX, MSFont, MSAnim
(partial), MSEngine, MSChoice (partial), message box, CD.CPP, cdctrl.cpp,
WWKeyboardClass (partial), vector templates. Worker plans live in
`build/class-work/*-plan-*.json`.

1. **Workers in flight:** WWKeyboardClass completion (`wwkeyboard-plan-w2`),
   MapStage loader + MSChoice vectors (`mschoice-plan-w2`), then MSAnim slots.
   Integrate: copy headers from their `shared/` folders, run their plans with
   `accept_sources.py`, build, commit.
2. **Automated population** (resumable): `sweep_seeds.py` → `repair_seeds.py`
   → `permute_seeds.py` → `promote_sweep.py`. Sweep 3 (all unrecovered, with
   owner recovery) is done; yields are now small, so improve the generator
   from `nearclass`-style analysis of the remaining near misses (register
   allocation and loop rotation dominate) before another full sweep.
3. **Class queue:** game subsystems by original source file
   (`docs/ORIGINAL_SOURCE_FILES.md`), starting with small self-contained
   files; remaining near misses are listed in each family's NOTES.md.
4. **Debt:** two names for the object at 0x839C68 (`mouse.hpp` WWMouse,
   `ms_engine.hpp`, `movie_globals.hpp`); ~5,400 address-named discovery
   sources still in Ghidra-seed form.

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

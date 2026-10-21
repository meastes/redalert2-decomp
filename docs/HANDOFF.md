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

State: see STATUS.md. Up to six workers (user, 2026-10-21), each with its own
compiler prefix: `private/original-target.{sweep-b,wine,w3,w4,w5,permute}.json`;
the owner uses `interactive`. Recovered class layers: Abstract, AbstractType,
Object, ObjectType, Mission, Radio (Techno pending), GScreen, Map (partial),
plus the utility units (file/stream/surface/mouse/keyboard/movie/MS* etc.),
the header statics of ~360 units and the unit-defined global lists.

Integration flow (the bottleneck): workers deliver plans plus proposed header
copies; when several deliveries touch the same shared headers, one worker
merges them into a single set and writes re-verified `-x`/`-t` plan copies of
every affected plan; the owner installs the set, accepts the plans in
dependency order, runs one full build and commits. `accept_sources.py`
refuses partial replacement of a hand-written unit and plans whose items share
a draft; plans default to `/O2`.

In flight: header merge round 2 (Techno, Anim/AnimType, Map/Display, CCINI
unit) in `build/class-work/Merge2/`; TechnoType; Bullet; Particle; Radar/
Power; rest of CCINI. Held: `HeaderStatics3` plans 005d5560 (ObjectTypeClass
static Array) and 006ec3a0 (list element type conflicts with object.hpp).

Debt: two names for the object at 0x8324E0 (object.hpp UnknownMap8324E0,
gscreen.hpp UnknownScreen8324E0); inline `::Intersect` and
`CCFileClass::Open` defined in drafts; ~5,400 address-named discovery sources
remain in Ghidra-seed form.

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

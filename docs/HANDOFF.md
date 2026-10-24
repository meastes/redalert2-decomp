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

## Owner handoff (2026-10-24)

The Claude owner session paused at the weekly usage limit after landing the
slot-70 rename batch (see the newest commit). A Codex session takes over as
owner/integrator; the prompt is in "Codex owner prompt" below. Numbers:
[STATUS.md](STATUS.md).

**Active owner (Codex).** The 37-plan backlog is committed in `00a5f0be`
(148 new regions / 28,377 body bytes); explicit-only `/GR` tooling is in
`6e61ae62`, with 101 tests and its fresh exact build passing. Both were synced.

The isolated Cell/BaseNodeClass/House landing is complete: all **223 effective
plans / 7,418 items** passed strict checking and canonical acceptance. Fresh
`build/owner-gr-ren-canonical-fresh/build-receipt.json`: **12,576 sources**,
whole-file exact target SHA256, 249.11 seconds. One new region:
HouseClass::Detach004E71E0, **600 body bytes** under explicit `/GR`.
The 61 checked headers use original `class Cell` and `class BaseNodeClass` names;
`CellClass` remains distinct. All 12,575 existing source paths, semantic-name
presence/value, body/padding/full extents and switch bounds remain fixed.
Exactly the 101 existing House entries append `/GR`; all other options are
unchanged. All 12,576 source hashes and the actual executable hash were checked.
Short-path1202 and qualified-`::Cell`1505 repairs are included; failed originals
remain evidence. Details: `Owner/gr-land-6e61ae62/owner-metadata-review.json`,
`OwnerGRRepair/VERIFIED.json` and `OwnerGRReview/`.

Cell is committed and Windows-synced in `15fdd70c`; the separate reviewed
binder/config repair is committed and synced in `1aa9a637`. All four workers
were directly notified. Tooling validation: 111 tests without skips through the
standard entrypoint, 6,000 equal ordered-map comparisons, three current real
maps and a fresh exact 12,576-source build. Source/catalog snapshots were fixed.

Objs12 bool returns are landed: **33 whole-unit plans / 1,838 items**, every
strict item accepted without misses, followed by a fresh exact **12,576-source**
canonical build (250.38 seconds). Receipt:
`OwnerBools/owner-runs/owner-bools-1aa9a637/landing/VERIFIED.json` under
`build/class-work/`. TeamClass006B8FB0 and Techno slot 214 now return bool; the latter
returns its existing bool call. Only two declarations, that return statement
and seven reference annotations change. All existing paths, exact semantic-name
presence/value, options and body/padding/full/switch extents are preserved.
No new regions or matched-body credit. Committed and Windows-synced in
`811a804a`; all four workers were directly notified.

The eight Techno additions are now landed as one current **138-member** unit:
130 retained members plus 8 new regions / **974 body bytes and 50 padding bytes**.
Stock strict/full check and canonical acceptance pass without misses; the fresh
**12,584-source** canonical build is exact. All 12,576 existing source hashes,
paths, exact semantic-name presence/value, options and extents are preserved;
shared headers are unchanged. Receipt:
`OwnerTechno8/owner-runs/owner-techno8-811a804a/landing/VERIFIED.json`.
Commit/sync this checkpoint, then regenerate the effective V8 selection from
that actual clean committed HEAD with fresh contexts before stock checking.

**Prepared after the existing landing queue.** Private paths below are under
`build/class-work/`. Latest immutable capture: `OwnerNext/frozen-1aa9a637-v8/`,
**34 packets / 51 delivered plans, 263 proposed regions / 60,230 body bytes**.
All 2,670 provenance copies rehash; no duplicate/overlap, omitted current-unit
member or body-bound issue. R214 replaces old Conquer, R408 replaces old buffer,
ParticleR72 replaces R61/R70, InfantryR382 replaces R300; R204 display helpers
are additive. Old captures and strict/retained-object limits remain preserved
in `V8Capture-v1/README.md`. These proposals earn no canonical recovery credit.

The effective next landing **excludes only FoggedR210**: **33 packets / 50 raw
plans, 261 proposed regions / 60,088 body bytes**. `FoggedUnitReview-v1/` proves
the natural 21-member unit including preceding accepted initializer004BFF60. Its 21 selected
entries and 24 real accepted copies match, but three additional emitted helpers
still miss (Fetch4C20F0, VectorResize4C2180, DynamicResize4C2330). All 49 emitted functions are accounted for and frozen; no helper suppression or option/padding exception is
approved. `FoggedOwnerReview-v1/` independently checks all 10 original CFGs,
NOP padding and 15 contiguous CRT registrations. Keep current Fogged TREE;
R210's 20-item delivery remains excluded from this landing. Later bounded
`FoggedCtorProof-v1/` recovers a natural zeroing default constructor and
memberwise copy constructor, preserving implicit four-DWORD assignment: all 21
selected entries, 24 accepted copies, four scaffold helpers and one known VC6
array-constructor duplicate are full-extent exact (50 outputs). The initial
extra-output refusal is preserved and no compiler-helper call/allowance was
added. A prospective 25-member unit still needs owner review, fresh current-HEAD
checks and an explicit FF60 option/padding decision. The raw V8 capture and
its effective exclusion stay unchanged.

`OwnerNext/V8Prep-v1/` is frozen compiler-free guarded preparation: 45 passing
private tests, 50 preview plans / 745 items, 484 preserved existing receipts and 871
byte-identical proposed files, zero unresolved static conflicts and READY empty.
Normal mode correctly refuses clean `811a804a` before Techno8 is committed. Normal
regeneration requires the actual committed Cell/tool/bool/Techno8 HEAD, current
config/inventory/gap pins, runtime bool mangling map and fresh TREE/BASE/WORKER/
companion resolution contexts. Old V7 preparation remains diagnostic evidence.
Preserve paths and exact semantic-name presence/value: R382 adds fields to 80
existing canonically absent rows; remove only those additions under fresh
context guards. Keep new-region metadata and the 30 historical R43/R115
normalizations distinct. Expand the full CURRENT Unit cohort for zero-credit
232-byte AnimationStage compatibility; preserve bool slot 214 and Techno8.
Factory bindings remain scoped to evidenced originals.

Prior minimal merge decisions preserve RGB's TREE constructor guard/Difference
while adding only interpolation, and leave abstract.hpp exactly TREE while
exposing only bool22FC in its extracted id_source.hpp owner. Root evidence:
`V7HeaderReview-v1/`, plus `V8WOLReview-v1/`, `V8VideoModeReview-v1/` and
`V8BufferDeltaReview-v1/` for new minimal declarations. Fresh actual-HEAD stock
strict checks and exact whole-file Mac builds remain mandatory.

Original-unit decisions remain Ego8/Palette20, including accepted statics;
`OwnerNext/Units8-20-v1/` has complete diagnostic exact output. Existing option
exceptions are only004B35A0,006010E0,00601180 `/O1`→`/O2`; the sole extent refinement
is35A0 padding0→3 from independently identified original NOPs, unchanged61body,
zero body credit. RGB's specific two-member constructor63CC80+Adjust63CF20 unit
uses allow_split:true; leave the other three existing population1002 units
independent. Root original/declaration/group review: `OwnerNext/RGBReview-v1/`.

Independent retained-output/original/declaration reviews remain in
`OwnerToolsNext/` (initializer128), `OwnerNext/C2NewReview-v1/` (RLE36/seven bounds),
`GDISurfaceReview-v1/`, `BufferReview-v1/`, V7Prep's buffer-object review and
`V7OriginalDeltaReview-v1/` (all10 newly added original CFGs/1,800body).
R292's0046E4C8 witness is JMP, not CALL; buffer identity label004A9450 is an
interior witness window, not a function entry. Retained-versus-strict object/
aggregate identity limits are explicit. Failed zero-accepted R362 and RGBR58
inlining diagnostics earn no credit. Fresh actual-HEAD stock strict/full Mac
build remains mandatory for every selected proposal.

Bounded local Ego drawing004B37C0 is frozen in `OwnerNext/EgoDraw/`: best miss49.74%,
full2960 versus original2928, prior8/8+15 retained copies exact. No credit, resume
notes preserved, reservation released directly to C1. `EgoDrawOwnerReview-v1/`
independently verifies828 CFG instructions/body2924 including80switch+1internalNOP,
plus4 padding to independently referenced4330. Frozen Ego8 is unchanged.

Actual new-population Windows proof is complete in `OwnerWindowsProof-r416-v1/`:
5/5 strict at `1aa9a637`, one new population1818 mapping, inventory/gap hashes verified and
all old mappings/other JSON fields semantically preserved. The writer changes
LF to CRLF and final-newline formatting; raw-byte identity is not claimed.
R416 is tooling proof only, not a new selected delivery or recovery credit.
The later Windows full check passed strict then failed for missing assembler;
no installation/retry is authorized. The Mac supplies the whole-file gate.

The user permits direct worker messaging; shared status/deliveries remain evidence.
C1 may propose minimal WolLadderClient slot7 for481FB0 (slot6/unusedreturn unknown)
and CellClass::unknown_475840(int,int) bool for4BBAA0 (AL/RET8,no const/name claim)
in new private rounds, with owner merge/review/full gates. C1 may also propose
only observed IDirectDraw EnumDisplayModes+20/GetCaps+2C and 316-byte caps fields
for 495F60/495FC0/4962A0, preserving existing declarations and explicit unknown
unused slots; compose with C2's Clipper proposal before owner gates. C2 owns483B00/GDI and
775B80 plus evidenced same-instance buffer members; no broad ZBuffer/ABuffer rename.
775980/4861C0/487080 remain unclassified without assembly proof. C4's narrow
base-declaration/storage permission remains in its assignment; R300 carries only
the used713590 declaration. New header rounds follow actual sync; never rewrite
frozen deliveries or fast-forward from an uncommitted owner state.

**Roles.** The owner integrates: canonical manifest, shared headers, build
logic, `STATUS.md`/`HANDOFF.md`, commits. Workers deliver plans plus header
copies from their own folders. Four Codex workers run on the user's Windows PC
(below); no Claude workers are running.

**Integration loop (the owner's job, in order).**
1. Take a delivery: plans, drafts and header copies in the worker's folder.
   Confirm LF line endings and that existing regions keep their manifest
   `source`/`semantic_name`.
2. Merge the worker's header copies onto `src/shared` with
   `git merge-file TREE BASE WORKER` (BASE = the header at the commit the
   worker based its round on). Never overwrite a tree header wholesale.
3. Check: `RA2_CONFIG=private/original-target.w3.json
   private/matching-pilot/20261020T123117Z/env/bin/python
   tools/original_target/check_plans.py [--build] NAME HEADER_DIR PLAN...`
   (`--build` whenever shared headers change; it runs the full build in the
   throwaway worktree). Deliverable only when every plan shows accepted ==
   candidates and `"missed": []`.
4. Accept into the tree: copy the merged headers to `src/shared`, then per plan
   `private/matching-pilot/20261020T123117Z/env/bin/python -B
   tools/original_target/accept_sources.py --config
   private/original-target.interactive.json --output
   private/original-target-20261020/accept-NAME PLAN`. Hand-edited accepted
   sources or headers need their hashes refreshed: load and dump the manifest
   with `tools/original_target/catalog_io.py` after updating each region's
   `source_sha256` (and `regenerate_seeds.sync_headers`).
5. `RA2_PYTHON=private/matching-pilot/20261020T123117Z/env/bin/python
   ./build.command` (about 5 minutes; must print `"whole_file_exact": true`
   and SHA `e6418111...e70f`), then `status.py --write`, `source_index.py`,
   this file, commit (accepted source, manifest, docs, tools only; never
   `private/` or `build/`).
6. Sync Windows: `private/tools/sync_windows.sh` (bundles `main` to the
   mirror, copies new inventory passes, regenerates the workers' configs), then
   directly notify all four Codex workers to `git merge --ff-only main`.
   Shared status/deliveries remain the evidence record.
Signature-rename batches (they rewrite manglings in the manifest) land alone:
freeze other acceptance, apply the batch's headers, run its manifest rewrite,
accept its plans, build, commit, and only then integrate anything else.

**Windows Codex workers.** `ssh -i ~/.ssh/mike-gaming mike@192.168.4.38`
(C: is mounted on the Mac at `/Volumes/mike-gaming/`). Mirror `C:\ra2\repo`
(fed by git bundle; repo-local `core.autocrlf false`); worktrees
`C:\ra2\w\codex1..4`; coordination `C:\ra2\coordination\ra2-recovery-w1`
(`SESSION.md`, `WORKER.md`, `BOARD.md`, `assignments/`, `status/`,
`messages/`, `deliveries/`; the owner writes assignments, the board and
messages, workers write status and deliveries). Lanes: codex1 unowned
0x480000-0x4BFFFF, codex2 surfaces/blitters, codex3 Particle/ParticleSystem and their Type
classes (generation 2), codex4 InfantryClass. WOL generation 1 is parked
incomplete after R168; its frozen R163 held packet is queued (8 new regions /
1,728 body bytes, including the new 557 counted once). Workers were asked to deliver one cumulative plan per unit
every few hours. On the Mac, `cp`/`mv`/`rm` are interactive aliases that hang
background commands: use `/bin/cp -f` etc.

**Landing queue, in order.**
1. *Codex backlog (complete).* The 37 plans in `build/class-work/Owner/landing1/`
   passed strict acceptance and the fresh canonical build. Do not accept the
   old Integ set again. UnknownTimed uses `UnknownDurationTimer423F60` deriving
   from the 12-byte `UnknownTimer423F60`; Infantry padding-view debt remains.
2. *`/GR` tooling (complete).* The approved patch is applied with synthetic
   RTTI graph/flag regression coverage. All 101 tests and the fresh canonical
   whole-file build pass. `/GR` is explicit-only and RTTI graph bytes stay exact.
3. *Cell/BaseNodeClass rename + HouseClass under /GR (complete).* All 223
   effective plans / 7,418 items passed strict and canonical acceptance; the
   fresh canonical whole-file build is exact. House Detach004E71E0 adds600 body
   bytes. Original class names and all existing metadata/extents are preserved;
   see the owner checkpoint above. Do not accept the GR1 plans again.
4. *Objs12 bool returns (complete).* All 33 cumulative plans / 1,838 existing
   items passed stock strict/full check and canonical acceptance. Fresh canonical
   full build is exact at 12,576 sources; see the owner checkpoint above.
   Commit/sync this isolated rename before queue 5. Do not reuse old previews
   or reaccept the frozen bool plans.
5. *Eight Techno members (complete).* One cumulative 138-item current unit
   passed stock strict/full check and canonical acceptance; fresh canonical
   full build is exact at 12,584 sources. Adds 8 regions / 974 body bytes. See
   `OwnerTechno8/README.md` and the owner checkpoint above; do not accept the
   old seven-item t1x plan or old signature overlays. Map549C50 arg 4 bool,
   Techno slot 263 `(bool,bool,bool,HouseClass*)` and Display49E000 arg 2 bool
   remain separate later signature work.
6. *Effective V8 held packets.* Regenerate the frozen 50-plan selection after
   the Techno8 commit using `OwnerNext/V8Prep-v1/README.md`, the landed bool
   map, actual full HEAD and fresh metadata/resolution contexts. R210 remains
   excluded; all 261 proposed regions / 60,088 body await actual composed stock
   strict/full checking, canonical acceptance and a fresh exact build.

**Parked lanes with resume notes** (each folder's `NOTES.md`): Bldg12
(BuildingClass/BuildingTypeClass; Read_INI 0x459A00 translated at 77.7),
Objs12 (Overlay slot 71, Team AI, House ctor/AI), Objs11 (Wave ctor; Particle/ParticleSystem family now delegated to codex3 g2), Objs10 (Anim, Terrain), Foot11 (FootClass large
members), Unit8 (UnitClass), Objs9 (Bullet). Honest-source refusals to keep:
register-steering casts (BulletClass 0x461C10), hand-written compiler-helper
calls (`__RTDynamicCast`; use `dynamic_cast` under `/GR`).

**Debt.** Two `Adjacent_Cell` forms; stand-in UnitClass/UnitTypeClass in
`foot.hpp`; duplicate `UnknownVector3` in `display.hpp` and
`unknown_vector3.hpp`; repeated `wchar_t` typedef blocks (one shared header
would be cleaner); `UnknownMap8324E0` vs `Map`; a very long
`DynamicVectorClass_DiscreteDistributionClass_...` path (225 characters).

### Codex owner prompt

```text
You are the owner/integrator of the Red Alert 2 exact-match decompilation in
/Users/ivalice/Code/redalert2-native (macOS; the build runs VC6 under Wine).
Read AGENTS.md, then docs/HANDOFF.md ("Owner handoff (2026-10-24)" is your
starting point), docs/ORIGINAL_TARGET_PROCESS.md (workflow, Worker rules,
completion criteria), docs/ORIGINAL_TARGET_BUILD.md and
docs/VC6_MATCHING_NOTES.md. Goal: continue the recovery until the full
executable is recovered, keeping the recovered code clean and organized
(the text in docs/ORIGINAL_TARGET_GOAL.md). Work the landing queue in
HANDOFF.md in order, following its integration loop exactly: check every plan
with tools/original_target/check_plans.py (with --build when shared headers
change), accept with accept_sources.py, run ./build.command and commit only on
an exact whole-file build, then sync the Windows mirror with
private/tools/sync_windows.sh and message the Codex workers through
C:\ra2\coordination\ra2-recovery-w1 (mounted at /Volumes/mike-gaming/ra2/).
Integrate the workers' deliveries continuously, reassign lanes as they finish
(class layers, one cumulative plan per unit), and recover functions yourself
when the queue is empty. Never stage private/ or build/, never weaken
acceptance (no masks, no steering source, no hand-written compiler-helper
calls), use /bin/cp -f, /bin/mv -f and /bin/rm -f, and keep HANDOFF.md current.
```

## Earlier notes (before 2026-10-24; the landing queue above takes precedence)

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

Round 3 (`build/class-work/Merge3/`) is committed. Round 4 is being merged in
`build/class-work/Merge4/`: Building/BuildingType, House, triggers (Tag,
TagType, Trigger, TriggerType, TEvent, TAction), Teams (TaskForce, Script,
TeamType, Team), Super/SuperWeaponType, Side/HouseType regroup, Cell and the
Overlay/Terrain/Smudge classes, Objects2 (BuildingLight, IsoTile, Wave,
Veinhole, EMPulse, LightSource), Gadgets (11 units), locomotors (9 units),
surfaces, Matrix3D, WOL sinks, Unit, Foot, Radar, ParticleSystem, VoxelAnim.
Every plan includes a unit whose header changed, so all need acceptance; a
"re-verified only" plan failed the fresh build audit in round 3.

Unit grouping rule: a unit's `_$E` header-static initializers are the
contiguous block immediately *before* its first member. Two accepted units
break it and are regrouped in round 4: population-571 (Side took Sidebar's
0x67B2C0 statics; its own are 0x67AC40) and population-570 (CCINI took
0x46DDD0; its own are 0x4694C0). `sidebar-plan-s2-y` waits on that.

Debt: names with two spellings — 0x8324E0 (UnknownMap8324E0 /
UnknownScreen8324E0), 0xABFF58 (object vs techno index), 0xA3D290
(UnknownIDSource / scenario view); `unknown_geometry.hpp` must leave
`abstract.hpp` so map.hpp can use the real CellClass; WWKeyboardClass::Down
returns bool (rename); ATL code in WOnline.cpp (~1.5 KB) has no ledger
category yet; inline `::Intersect` and `CCFileClass::Open` defined in drafts;
~5,400 address-named discovery sources remain in Ghidra-seed form.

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
- Canonical working copy: `/Users/ivalice/Code/redalert2-native` on the
  internal SSD. Current owner commands use that absolute path.

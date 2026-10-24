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

Cell is committed and Windows-synced in `15fdd70c`; all four workers were
directly notified. The separate reviewed binder/config repair is installed and
validated in `OwnerToolsNext/15fdd70c-land/`: 111 tests without skips, 6,000 equal
ordered-map comparisons, three current real maps and a fresh whole-file exact
12,576-source build. The one-line test.command discovery correction also passes
all 111 tests through the standard entrypoint. Source/catalog/config snapshots
remained unchanged. Commit and sync this tooling checkpoint before queue4;
Codex2 then supplies a bounded actual new-population `.win` config proof.

Next source work: regenerate Objs12 bool returns from the committed tooling
HEAD, then all eight Techno additions, then latest held worker packets below.
Keep acceptance serialized; old previews are not ready.

**Prepared after the existing landing queue.** Private paths below are under
`build/class-work/`. Latest immutable selection: `OwnerNext/frozen-6e61ae62-v7/`,
**32 packets / 49 delivered plans, 252 proposed regions / 55,268 body bytes**
against immutable6e61. All2,006 provenance copies rehash; no duplicates, overlaps,
unknown bounds, omitted current units or accepted source/semantic drift. Older
captures remain unchanged. These proposals earn no canonical recovery credit.

V7 replaces only the selected predecessors: R192→R140 height, R185→R141/R183
Conquer, R189→R108 launcher (retain redraw/expansion), R156→R70 callback once,
R311→R259 RLE, R304→R268 DSurface, ParticleR61→R44/R26/R6, InfantryR300→R293/R187.
R178/R180 and bufferR361 are additive; R363 replaces only the R311 header overlay,
leaving R279/R311/Point plans unchanged. See `OwnerNext/V7Capture-v1/` and the
capture's `CAPTURE_VERIFIED.json`. Read live status before later selection.

`OwnerNext/V7Prep-v1/README.md`: guarded preview49 cumulative plans /736items,
484 existing receipt expectations,859 reproducible proposed files,14 guarded
resolutions,39 passing compiler-free tests, zero blockers and READY empty.
Regenerate after the actual committed Cell/tool/bool/Techno8 prerequisites with
explicit expected HEAD, new bool mangling map, fresh TREE/BASE/WORKER and companion
pins, exact reviewed tools and current local/w3 population/inventory/gap configs.
Preserve paths and exact semantic-name presence/value, including Factory/R115/
Infantry drift. Include the full CURRENT Unit cohort for zero-credit232-byte
AnimationStage compatibility. Factory bindings stay scoped to evidenced originals.

Two new minimal merge decisions preserve RGB's TREE constructor guard/Difference
while adding the interpolation declaration, and leave abstract.hpp exactly TREE
while exposing only bool22FC in its extracted id_source.hpp owner. Root review:
`OwnerNext/V7HeaderReview-v1/`. Old contexts never approve later header fields.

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

The binder optimization and narrow CONFIGS repair are now validated separately
after the Cell commit; see the owner checkpoint above and `OwnerToolsNext/README.md`.
The repair includes original-target.win.json. Actual new-population Windows
proof is a post-sync follow-up; no assembler installation or full Windows build
success is implied. The Mac continues to supply held packets' whole-file gate.

The user permits direct worker messaging; shared status/deliveries remain evidence.
C1 may propose minimal WolLadderClient slot7 for481FB0 (slot6/unusedreturn unknown)
and CellClass::unknown_475840(int,int) bool for4BBAA0 (AL/RET8,no const/name claim)
in new private rounds, with owner merge/review/full gates. C2 owns483B00/GDI and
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
4. *Objs12 bool returns.* TeamClass 0x6B8FB0 and TechnoClass slot 214 return
   `bool`. Rerunnable preparation: `build/class-work/OwnerBools/README.md` and
   `mk_bool_batch.py`. After the Cell and separate tooling commits, follow
   `OwnerBools/OWNER_LANDING.md`: `owner_land.py --check` freezes all artifacts
   before the stock full check; default verifies, `--land` performs acceptance
   and the fresh build. Seven private gate tests pass; no compiler/acceptance
   ran during preparation. The old preview is not checked/accepted. Preserve
   current metadata and land as an isolated rename.
5. *TechnoType2 next round.* `build/class-work/TechnoType2/t1/d`: eight exact
   TechnoClass members for population-1414 (see its NOTES "Resume"), plus two
   evidenced signature changes for a later rename batch
   (`Unknown_00549C50` arg 4 bool; slot 263 `(bool, bool, bool, HouseClass *)`).
   The old `t1x-1414.json` contains only seven additions. Build a fresh current
   cumulative plan for all eight; fixed bounds and dependencies are recorded
   in `OwnerBools/README.md`. Rerunnable preparation is now in
   `build/class-work/OwnerTechno8/README.md`: static preview 138 items
   (130 existing +8 new /974 body bytes), not checked or ready. Regenerate
   after committed Cell and bool signatures; no batch is accepted yet.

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
- Working copy: `~/Code/redalert2-native` on the internal SSD. The USB copy at
  `/Volumes/Lesalia/Code/redalert2-native` is the pre-move original; delete it
  only after confirming the SSD copy builds.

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
This checkpoint is committed and Windows-synced in `1d952a23`; all four workers
were directly notified.

FacingClass::Set_Desired at 004B8A30 now has its evidenced bool return declaration.
This isolated signature batch passed **33 current whole-unit plans / 1,846
items**, stock strict/full checking, canonical acceptance and a fresh exact
**12,584-source** executable. It changes one shared declaration and seven
reference annotations, preserving every existing path, exact semantic-name
presence/value, option and body/padding/full/switch extent. No new region or
body credit. Receipt: `Owner/FacingBool-1d952a23/landing/VERIFIED.json`.
`OwnerFacingBool/` holds the independent original-return/declaration review,
minimal whole-unit package and runtime mangling map. Regenerate V8 from this
actual committed checkpoint after Windows sync; do not reuse old plans.

The three active Mac configs now contain exactly the canonical population IDs.
Unused orphan population 80 was removed only after proving it has no current
catalog member;
all other config bytes and inventory/gap inputs were preserved. Backups and
review: `Owner/ConfigOrphan80-1d952a23/`. Standard Windows sync regenerates its
configs from the corrected interactive profile.

The first Facing checker passed all 33 strict plans but failed copying reports
with Errno28 (disk full); its whole-build result was not retained and is not
claimed. The successful retry is `Owner/FacingBool-1d952a23-r2/`. Five inactive
completed historical check directories were losslessly archived under
`build/archived-checks/`, every file hash verified before removing uncompressed
copies. Restore commands and hashes: `Owner/StorageArchive-1d952a23/`. No current
candidates, parent proofs, original inputs or accepted sources were removed.

**Prepared after the existing landing queue.** Private paths below are under
`build/class-work/`. Latest immutable capture: `OwnerNext/frozen-1aa9a637-v8/`,
**34 packets / 51 delivered plans, 263 proposed regions / 60,230 body bytes**.
All 2,670 provenance copies rehash; no duplicate/overlap, omitted current-unit
member or body-bound issue. R214 replaces old Conquer, R408 replaces old buffer,
ParticleR72 replaces R61/R70, InfantryR382 replaces R300; R204 display helpers
are additive. Old captures and strict/retained-object limits remain preserved
in `V8Capture-v1/README.md`. These proposals earn no canonical recovery credit.

The effective next landing **excludes only FoggedR210**: **33 packets / 50 raw
plans, 261 proposed regions / 60,088 body bytes**. No part of this selection is
canonically accepted yet. Keep its immutable raw V8 capture and exclusion.

Two actual `1d952a23` composed stock checks are preserved. `Owner/V8-1d952a23/` passed
48/50 plans but refused stale Coop field identifiers, an extra Conquer static
initializer and global Building include collisions. The separately reviewed
`Owner/V8Repair2-1d952a23/proposal/` fixes only five Coop drafts, extracts the
verbatim FrameRateControl declaration/extern to its own header, makes 00482FE0 use
that receiver header and removes only Infantry's added global Building include.
The genuine first-unit Building include stays fixed. Independent review:
`Owner/V8R214HeaderReview-1d952a23/FINAL_REVIEW.json`.
The repaired stock check passed **50/50 plans / 745 items** but its whole build
refused the stale Facing return mangling. Both failed gates remain evidence;
neither permits acceptance. This prompted the isolated Facing correction above.

`OwnerNext/V9Prep-v1/` replaces the old guarded V8 preparation after the actual
committed Facing HEAD. Require fresh TREE/BASE/WORKER, metadata and resolution
contexts, current inventories/configs and both landed runtime bool maps.
Keep the real Facing modified/deleted extraction conflict: resolve only the
reviewed extracted block, carrying bool Set_Desired into facing.hpp and
preserving every current non-Facing Techno byte, bool 214 and Techno8. Never
normalize that declaration away or copy an old whole overlay. Carry only the
reviewed Repair2 source/header deltas. Old `1d952a23` previews/checks stay frozen.
Preserve all current source paths and exact semantic-name presence/value:
remove only R382's 80 added fields from canonically absent old rows, distinct
from the 30 historical R43/R115 normalizations. Expand the current whole Unit
cohort for zero-credit 232-byte AnimationStage compatibility. Factory bindings
remain scoped to evidenced originals. Fresh stock strict/full, canonical
acceptance and a fresh exact executable are still mandatory.

Fogged remains later work. `FoggedUnitReview-v1/`, `FoggedCtorProof-v1/` and
`FoggedFutureReview-v1/` retain original bounds, real zeroing/default and
memberwise copy constructors, implicit four-DWORD assignment and complete
50-output diagnostics. Assignment copies the padding bytes; copy construction
does not. The old diagnostic vtable model lacked two genuine overrides and
rebound base/purecall names, so it must not be reused for acceptance. The owner
approved only two evidenced future Load/Compute_CRC declarations with their own
manglings, preserving the true base/purecall bindings and existing Save.
`FoggedDeclarationOwnerReview-v1.json` independently checks the original slots,
base calls and cleanup. `FoggedOwnerDecision-v1.json` approves the prospective
25-member genuine unit and only FF60's O1-to-O2 / padding0-to9 refinement,
unchanged 39-byte body and zero body credit. Preserve all 19 old receipts;
6 proposed new functions total 793 body bytes. Fresh post-V8 headers, consumers,
selectors, all-output accounting, strict/full and canonical gates remain
required. No Fogged credit or new compiler-helper allowance is granted.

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
for 495F60/495FC0/4962A0. Later private permission extends exactly GetDisplayMode+30,
RestoreDisplayMode+4C, SetCooperativeLevel+50, SetDisplayMode+54,
WaitForVerticalBlank+58 and DWORD VidMemTotal+3C, preserving all other slots,
layout and unknowns. HWND-first fastcall video mode remains an explicit private
source hypothesis. Compose with C2's Clipper proposal before owner review/gates.
C2 owns 483B00/GDI and
775B80 plus evidenced same-instance buffer members; no broad ZBuffer/ABuffer rename.
R479's published-assembly span comparison is provenance research only;
775980/4861C0/487080 remain unclassified, without exclusion or C/C++ credit.
C3 may privately propose the evidenced nonconst Cell bool predicate, Coord
reference return and Tactical::unknown_6a7110(CoordStruct const&) receiver;
no layout/global accepted body changes. See `ParticleReceiverReview-v1/`.
C2 has rotated to BuildingTypeClass; its Surface misses remain resumable.
Latest cumulative R525/R528 is queued after V 8: 65 members, 3 proposed regions /
3,035 body bytes, superseding R516/R500 in full. Its Point2D animation Offset
hypothesis has independent original/layout/all-output review in
`BuildingTypeR525Review-v1/`; fresh current-HEAD owner gates remain. Preserve the
five current canonical selectors. The strict object is unavailable, while the
retained R523 object replays all selected extents/references; identities stay
explicit. Its unbound 48-byte iterator is stock-kept-elsewhere, with separate
40AED0 equality, no new binding or credit.
C1 R233 and C3 R144 are also later replacements, never additive old cohorts.
R144 supersedes R 116: 135 items include the entire 34-member Matrix3D unit with
ordinary by-value inverse and the new 25-byte Coord setter; raw capture and
independent setter review are in `ParticlesR144Capture-v1/`.
`ParticlesR144Review-v1/` independently verifies all 19 original CFGs, 116 old
receipts, full Matrix34 and seven original inverse caller ABIs. Its bounded
review has no objects; `ParticlesR144RetainedAddendum-v1/` separately replays all
34 R142 Matrix functions and emitted sections under explicit reconstructed refs.
The aggregates are byte-identical, but the R144 strict object remains absent
and object identities stay distinct. Particle is parked incomplete at R154;
C3 now owns a WaveClass generation 3 sweep. C4's later R476 replaces
R382 with 98 members and the new 763-byte placement 00506650. Independent original,
Cell-declaration and exact specialization-extraction reviews are frozen in
`InfantryR476Review-v1/` and `InfantryR476ContextAddendum-v1/`, with no COFF
available. R476 already preserves all 83 old semantic absences; no R382-style
normalization applies to that later raw packet. The frozen V8 R382 selection
and its separate 80-field metadata rules stay unchanged. Parked Objs11 evidence
was exported
with 1364 verified file hashes to C3's private owner-inputs folder; old 807-byte
constructor notes are stale, so prove the complete 810-byte original body. C4's narrow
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
0x480000-0x4BFFFF, codex2 BuildingTypeClass (surfaces/blitters parked incomplete),
codex3 WaveClass (generation 3; Particle family parked incomplete), codex4 InfantryClass. WOL generation 1 is parked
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
   Committed/synced in `811a804a`. Do not reuse old previews or reaccept the frozen
   bool plans.
5. *Eight Techno members (complete).* One cumulative 138-item current unit
   passed stock strict/full check and canonical acceptance; fresh canonical
   full build is exact at 12,584 sources. Adds 8 regions / 974 body bytes. See
   `OwnerTechno8/README.md` and the owner checkpoint above; do not accept the
   old seven-item t1x plan or old signature overlays. Map549C50 arg 4 bool,
   Techno slot 263 `(bool,bool,bool,HouseClass*)` and Display49E000 arg 2 bool
   remain separate later signature work.
6. *Facing bool return (complete).* Strict/full and canonical gates pass at
   33 plans / 1, 846 items with fresh exact 12, 584-source build and zero body credit.
   See the checkpoint above; do not reaccept the old signature batch.
7. *Effective V8 held packets.* Regenerate the frozen 50-plan selection using
   `OwnerNext/V9Prep-v1/`, the actual post-Facing committed HEAD, both runtime
   bool maps and fresh metadata/resolution contexts. Carry only reviewed Repair2
   deltas; preserve the Facing extraction conflict/resolution. R210 remains
   excluded; all 261 proposed regions / 60, 088 body await composed stock strict/full,
   canonical acceptance and a fresh exact build. Later R233/R144/BuildingType
   replacements follow this gate; do not mix their new additions into V8.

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

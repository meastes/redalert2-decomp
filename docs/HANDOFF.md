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

Codex is the active owner/integrator. Full executable recovery is active and
incomplete. Current accepted counts are generated in [STATUS.md](STATUS.md).

**Current exact checkpoint.** C1 R470, C2 R698 and C4 Unit R75 pass **three
plans / 216 strict items**, canonical acceptance and a separate fresh exact
executable. They add **three regions / 3,197 body bytes + 19 padding**:
**12,897 regions, 926,403 C/C++ body bytes / 24.57% of .text**, and 104,492
padding bytes. The 4,485,392-byte executable has the target SHA256. Proof:
`build/class-work/Owner/Next-d0e52aa0-v1/landing/VERIFIED.json`.
Original scaffold remains explicit; full source recovery and the native port
remain incomplete.

All 213 selected old source paths/bytes, exact optional semantic/switch metadata,
options, symbols, used operands, complete extents and quality remain fixed.
All 12,681 unselected old rows remain verbatim, including grouping/reference
order. R470 combines the complete collection/static20 and counter1 cohorts;
Building118 and Unit74 also remain complete. Actual fresh owner strict COFFs
and all nonempty output sections are independently replayed. Stock --build
and canonical whole builds pass separately. No new output allowance, alias,
mask, compiler-helper call, trimmed extent or source-quality exception.

Real TREE/BASE/WORKER merges add only four declarations across three headers:
Convert selector, Rect point constructor and two owned nonvirtual Unit methods.
All other bytes of the 310-header context survive, including Aircraft R34 and
R449's IDSource/UnknownLoadout arrangement. The sole old raw omission,
Unit6FBC90 switch48, is explicitly inherited against the identical frozen688
receipt; its 638 code + original8BFF alignment + 48-byte table stay unchanged.
Unselected Aircraft4174B0 and its current36 remain verbatim.

R470 whole22 adds only Draw_Type_Details4A97B0/827+5; R449's422 bytes are
already landed. Original free-fastcall owner, void return, blit int/pointer
payload and operation labels remain hypotheses. Ordered reads, two weapon
lookups and original narrow-name/wide-varargs behavior are preserved.
Historical raw-population/policy JSON is absent; fresh actual owner proof
supplies the current whole-unit/all-output gate without inferring that history.
R698 whole119 adds only cell-action443BA0/446+2. Its full DWORD key load and
callee low-byte mask, separate map/weapon reads and owner adjustments survive.
R690's successor-entry provenance limits450F00/447260 remain explicit.
Unit R75 whole75 adds only AI6FB100/1,924+12. Original577-instruction body,
Y-before-X RNG calls, coordinate lifetimes and const-reference Anim calls are
preserved. Two void-return declarations and local450F90 free-fastcall owner
remain hypotheses. Historical literal external inventory/gap files are absent;
embedded ranges and fresh owner original/full-build gates were verified.

Composer and actual merge proof: OwnerNext/AfterNextR2Framework-v1 and its
actual-d0e52aa0-v1 child; independent root review:
AfterNextR2FrameworkReview-d0e52aa0-v1. Preserve sealed intake reviews
TypeDetailsR470Review-deeb4e8a-v1, BuildingR698Review-deeb4e8a-v1 and
UnitR75Review-deeb4e8a-v1. Historical worker controls remain distinct from
actual fresh owner proof.

**Next queue, in order.** Complete commit/sync/all-four notices, freeze the
new committed TREE, preserve frozen packets and check complete current cohorts:

1. C3 latest R96 supersedes R60/R75 cumulatively: whole93 Aircraft + separate
   mixed107,200 worker strict. Beyond landed R34:12 regions/2,719+113;
   never repeat R34's1,685. Raw244-file/204-input local intake is frozen under
   OwnerNext/AircraftR96Intake-d0e52aa0-v1. Retained actual objects/aggregates,
   raw populations and reports are present. AircraftR96Review-d0e52aa0-v1
   independently verifies all188 old receipts, twelve original complete CFGs
   and all200 selected/all1,635 semantic sections. Root reviewed the minimal
   declaration/new-prefix delta; fresh current whole-unit/--build gates remain. It includes full
   Aircraft AI1,429+11, damage371+13, landing371+13, vector geometry and two
   naturally emitted index methods. Source/type associations remain explicit
   hypotheses. Header proposal: own landing declaration, six approved Cell
   declarations in its existing partial view and a two-double XY prefix view;
   no Bullet or Rules changes. R60/R75/R34 remain independently frozen.
2. C2 R725 replaces R698/R690 in full and must land ALONE: radial4519D0 adds
   517+11 beyond now-landed R698 and migrates existing callback451BE0 into its
   naturally emitted class context. Old callback1+15 extent/path/optional
   absence, empty operands and boundary-confidence hypothesis stay fixed.
   BuildingR725Review-d0e52aa0-v1 independently replays121 selected/all336
   output sections, original radial517+11/vtable74/atexit registration, and
   all26 baseline/all25 remaining seed full functions, operands and sources.
   Explicit selector/source/seed-quality migration is zero callback credit;
   fresh actual current-unit/remaining-seed/full owner gates remain. Raw:
   LaterIntakes-deeb4e8a-v1/codex2-r725. No automatic alias/output exception.

3. C4 R135 supersedes R75 cumulatively: whole76 worker strict, only harvesting
   7013A0/477+3 remains new after this checkpoint. Local93-file/79-input raw
   intake UnitR135Intake-d0e52aa0-v1 is frozen; independent original/output
   review and fresh whole-current owner gates remain. Same two Unit declaration
   additions are now canonical. R132 parsing failure remains non-deliverable;
   R136 reader/Scatter diagnostics remain misses outside the packet.

**Previous checkpoints.** d0e52aa0 landed Rect R664, Aircraft R34 (81+107),
Unit R49 and Building R690, five/420 strict,ten new/3,095+57,
12,894/923,206/104,473. Proof Owner/Next-deeb4e8a-r2. Its failed first stock
run passed420 but refused whole verification for OS no-space; preserve
Owner/Next-deeb4e8a/REFUSED.json and captured objects. R2 repeated every gate
after verified lossless archival; no failed run earned credit. Aircraft's two
static INI declarations/source association/void returns remain hypotheses.
Rect42BCD0 complete four-int constructor32+0 was naturally emitted; point
constructor453E40 remains its Leaf source. Building slot67 int/address view
and successor witnesses remain limited as recorded.

deeb4e8a landed R449 alone,20 strict/three new422+26,
12,884/920,111/104,416; proof Owner/Collection-5a4e2a2f-r449. Swizzle void
return remains provisional (original leaves Count in EAX; caller-result use
unreviewed); Find association/name and Add4A6940 aligned unreferenced entry
remain hypotheses/full193+15. External House44-byte view/binding stays fixed.
Preserve failed R404 missing-template proof and R448 diagnostic; R449 repaired
include order without policy changes. 5a4e2a2f landed FactoryR388,
BuildingTypeR636 and UnitR14,six/1,094+58,12,881; ea4ad3c0 Fogged/Wave
seven/1,795,12,875. Manifests and Git are the ledger; old proofs stay frozen.

**Worker controls.** Commit/sync/all-four direct-notice receipts live beside
the current VERIFIED.json. Clean fast-forward only after verified sync.
Direct lanes: C1 unowned480000-4BFFFF; C2 BuildingClass generation1;
C3 AircraftClass generation1; C4 UnitClass. Wave, BuildingType, Infantry,
Surface, Particle and WOL stay parked incomplete. Preserve best-score misses.
Timer704A80 full32 still overlaps accepted RET704A9F: no trimming/removal/credit.
Anim by-value remains unproved/out of scope. R76/R89 reader extras stay excluded.
No class or full-goal completion is claimed.

Private scopes do not alter frozen packets or earn credit. Scopes3 allows C3
six exact canonical Cell declarations in its private partial view, with no
Kind/Size inline bodies, construction or global ABI change. Scopes4 covered
R470's two declarations. WorkerPrivateScopes5-d0e52aa0-v1 independently
verified both Rules+10E0 DWORD reads and signed /256 in4185B0/651+5, original
vtable95 successor418840 and five NOPs. Owner directly authorized a FRESH
PRIVATE Rules byte-hole split at10E0 (unknown int, same size/offsets/alignment)
and its own landing-destination declaration only. That uncompiled draft is
outside R96; other pending Cell/Bullet changes remain unapplied. Earlier
PostV8/InfantryR530/Scopes2 holds remain. C4's outside-worktree coordination
publication is unnecessary: read frozen local files and communicate directly.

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
0x480000-0x4BFFFF, codex2 BuildingClass (generation 1; BuildingType/surfaces parked incomplete),
codex3 AircraftClass (generation 1; Wave/Particle parked incomplete), codex4 UnitClass (Infantry parked incomplete). WOL generation 1 is parked
incomplete after R168; its frozen R163 held packet is queued (8 new regions /
1,728 body bytes, including the new 557 counted once). Workers were asked to deliver one cumulative plan per unit
every few hours. On the Mac, `cp`/`mv`/`rm` are interactive aliases that hang
background commands: use `/bin/cp -f` etc.

**Landing queue, in order.**
1. Codex37-plan backlog: complete in00a5f0be,148 new/28,377body.
2. Explicit-only /GR tooling: complete in6e61ae62,101 tests and fresh exact build.
3. Cell/BaseNode rename +House/GR: complete in15fdd70c,223 plans/7,418items,
   one600-byte HouseDetach; separate binder/config repair1aa9a637 has111 tests,
   6,000 ordered-map comparisons and fresh exact build. Both Windows-synced.
4. Objs12 bool returns: complete in811a804a,33 plans/1,838items, zero body credit.
5. Eight Techno additions: complete in1d952a23,whole138-member unit,974body.
6. Facing bool return: complete inf5e00e6c,33 plans/1,846items, zero body credit.
7. Effective V8 held packets: complete in347a3861 at50/745,261 new/60,088body.
8. Six cumulative follow-ons: complete at12/370,23 new/10,425body and fresh exact
   12,868-source executable; current checkpoint above. Do not reaccept them.
9. Fogged25 + Wave38: complete at4/231,seven new/1,795body and fresh exact
   12,875-source executable; current checkpoint above.
10. C1 R388 Factory, C2 R636 BuildingType, C4 UnitR14: complete3/174,
    six new/1094body and fresh exact12,881; R14 supersedes R3.
11. R449 collection, Rect/Aircraft/Unit/Building follow-ons and R470/R698/UnitR75:
    complete at the current exact checkpoint above. Aircraft R96 then isolated
    Building R725 remain queued; never repeat earlier packet credit.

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

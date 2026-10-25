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

Updated 2026-10-25. Codex owns integration. Full executable recovery remains
active and incomplete. Generated counts: [STATUS.md](STATUS.md).

**Current exact checkpoint.** Building R752 adds object-action event handling
at 0043FD30: one new region, **684 body bytes + 4 padding**. One complete
122-item plan passed strict checking, canonical acceptance and a separate fresh
whole-file build: **12,912 regions / 930,800 C/C++ body bytes (24.69% of .text)
/ 104,623 padding bytes**. The complete 4,485,392-byte executable matches the
target SHA256. Proof: `build/class-work/Owner/Building-92500193-r752-v1/landing/VERIFIED.json`.
Full source recovery and native adaptation remain incomplete.

All 121 previous Building receipts stay fixed: source paths/bytes, exact optional
semantic and switch metadata, options, natural symbols, used references,
complete extents and source quality. All 12,790 unselected old rows stay verbatim,
including Unit76 and the remaining 25 seed siblings. The existing 451BE0 callback
keeps its legacy path, natural _$E54, hand-written quality, 1+15 extent and empty
operands. Radial and callback earn zero repeated credit. All 311 headers remain
byte-identical; no migration, alias, output allowance, mask or bound change.

Fresh actual artifacts retain the raw population, aggregate and COFF. Independent
replay verifies all 122 complete original extents, 159 actual functions
and 338 nonempty semantic sections under unchanged stock rules. Prelaunch
code/input pins were written before the real driver started. Preserve the sealed
AfterUnitR135BuildingR752Framework-v1, StockFramework-v1, LandingFramework-v1,
root reviews and STOCK_SOURCE_VERIFIED.json. The stale raw R752 plan supplied
118 old members; composition supplied the three current companions from TREE.
Historical R750 same-source callback evidence never substituted for fresh output.
Root review v1 indexes that included their own empty file were refused; v2
indexes preserve the same reviewed code/logs with corrected membership. Runtime
pins, checked inputs and actual compiler output were unchanged.
Canonical accept122 succeeded, then the landing driver refused a missing
new_entries metadata key before the build. Preserve that failed run. Forward
recovery checked the complete accepted tree and previously unreached config/
inventory branch using the explicit new-receipt keys, without reacceptance or
policy changes, then ran the required separate fresh whole build.

Original vtable slot78, the full 207-instruction event body and 684+4 bounds were
independently verified. Ordered packed-event construction/queue copies, timestamps,
count/tail updates, independent action4 calls and signed Cell conversion survive.
Action names, source ownership, parameter/return ABI spelling and semantic names
remain bounded hypotheses. Existing stock kept-elsewhere output earns no credit.
The empty overlay needs no stock --build; separate canonical whole-file exactness
is mandatory. Commit/sync/all-four notice receipts belong beside VERIFIED.json.

**Next queue, in order.** Freeze the committed TREE and compose complete
current cohorts:

1. C2 R783 refresh 453450/630+10: frozen in
   LaterIntakes-7570d6d0-v2/codex2-r783. BuildingLaterReviews-efe2154a-v1/a2
   independently verifies the old119, actual120/157 functions/334 sections,
   complete original205-instruction body, literal bounds and sole owned
   nonvirtual declaration. Preserve all current122, event, radial and callback.
   The two original CALL-byte witnesses are verified; full parent-entry
   provenance remains unproved. Merge TREE/BASE/WORKER, then stock --build.
2. C1 R500 DropList copy 4A5390/249+7: same frozen intake root. Independent
   DropListR500Review-7570d6d0-v1 verifies old24, actual25/33 functions/73
   sections, aligned full body after the false interior Ghidra entry and the
   sole copy-constructor declaration. Const spelling and incoming-caller
   provenance remain hypotheses. Fresh current whole25/merged-header --build
   and separate canonical exact build remain required.

Later frozen intakes are references, not accepted increments:

- BuildingR812Intake-92500193-v1: 151 published inputs/152 copies, worker125
  strict on b688a677. Event, refresh, PowerOn44D3E0/333+3 and frame43BE20/401+15
  total2,048+32 there. Event is now canonical; never repeat its credit. Refresh
  precedes the newer power/frame bodies. Raw declaration/comment changes and
  all125 outputs still need independent/current owner gates. Historical
  R788/R793 packets remain frozen and are superseded cumulatively by R812.
- UnitR171Intake-b688a677-v1: 79 inputs/107 copies, worker77 strict on efe2154a.
  Only disguise AI709EC0/537+7 remains new after harvesting. Original review
  UnitR171OriginalReview-92500193-v1 proves the genuine accepted Unit AI call,
  complete158-instruction reachable CFG, all18 branches and7 NOPs. Full fresh
  actual-output/current gates remain; no new header belongs to that packet.
- FactorySaveR578Intake-92500193-v1:124 inputs/125 copies, worker whole34/33old
  plus Save4B9B90/101+11, empty header overlay. Original review verifies the
  genuine IPersistStream slot6 and complete46-instruction CFG/RET12/NOPs.
  Element-write failure returns S_OK; base/count-write failures propagate.
  Actual-output replay/current owner gates remain.

New worker notices await owner capture and independent review: Aircraft R168
reports current whole94+107 strict items and mission137 414D90/1,024+0; Unit R205
reports whole78 and two pending regions versus current Unit76, disguise709EC0
537+7 and709C70 167+9. They do not reorder R783/DropList or earn accepted credit.

**Previous checkpoints.** 92500193 UnitR135: whole76, new harvesting477+3,
12,911/930,116/104,619; all75 old and12,835 unselected fixed, original switch48
and full688 retained. All76/95 functions/214 sections and a separate fresh exact
build passed. Its owner label refusal and truthful late-pin annotation remain
frozen; R752 uses strict prelaunch pins. Unit build is losslessly archived;
reference.exe/build-receipt/fresh-verification remain uncompressed in place.

b688a677 R725 landed alone: radial517+11, whole121; callback source/hash/selector/
seed-quality migration had ZERO new callback credit. Full1+15/path/method/optional
absence/operands/bounds were fixed. MAIN121 and diagnostic CONTROL25 replayed
all146/387 sections; only MAIN entered canonical. All311 headers stayed fixed.
Preserve its original bounds/atexit evidence and schema-refusal controls.
efe2154a AircraftR96 added2,719+113/12, whole200: ordered reads/writes/RNG/x87,
source-object damage argument and partial layout/source hypotheses remain.
Earlier checkpoints and misses stay in git/manifests/frozen proof directories.
No failed, diagnostic or historical run earns additional credit.

**Worker controls.** Direct lanes remain C1 unowned480000–4BFFFF, C2
BuildingClass generation1, C3 AircraftClass generation1 and C4 UnitClass.
Reassign when a class lane finishes; preserve cumulative plans and best misses.
Other class lanes stay parked incomplete. Timer704A80/full32 overlaps the accepted
RET704A9F: no trim/removal/credit. Anim by-value remains unproved.

Fresh private scopes earn no canonical approval or byte credit. Scope5 permits
only C3's existing Rules+10E0 byte-hole split and own landing declaration.
Scope6-v2 permits only House4EF600's nonvirtual vector-reference declaration
and forward declaration if needed. ECX/RET4/vector reads are verified; const/
name and caller-entry provenance remain hypotheses. Its v1 refused an incorrect
slot association: Unit slot132 is702F60, not6FD930;6FD930/6FDFC0 are absent from
the313-slot primary table. Scope7 permits only fresh private Unit slots310/311
prototypes with X,Y,16-byte Rect by value and depth, retaining provisional int
return. Original vtable/RET1C and genuine slot67 copy contexts are independently
verified; no fields, base, virtual order/count, slot312 or reader changes.
All combined proposals need explicit scope and normal owner merge/full gates.

Scope8 permits only fresh private ZBuffer ctor/destructor/region-fill declarations
and Height+2C in current blit.hpp (partial view44 to48). Original allocations,
field reads/writes and separate ZBuffer/ABuffer return stores are verified.
No ABuffer change or Surface constructor declaration guard is approved.
C1 evidence/proposal is at d/g1-r553; canonical buffer changes still need gates. C2 Tactical/Techno/BuildingType proposals and C4 Tube/
Foot/other House interfaces remain separate review requests. No outside
publication or reverse-owner-chat retry is needed; retrieve frozen local files
and message the existing workers directly. No class or full-goal completion.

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
    complete at the current exact checkpoint above. Building R725 is now complete;
    Unit R135 and Building event R752 are complete; refresh R783 and DropList R500 remain queued; never repeat earlier packet credit.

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

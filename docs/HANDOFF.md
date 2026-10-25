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

**Current exact checkpoint.** Building R783 adds animation-state refresh at
00453450: **630 body bytes + 10 padding**, one complete current 123 plan.
Strict checking with the merged shared header and mandatory stock --build,
canonical acceptance, and a separate fresh whole-file build all passed:
**12,913 regions / 931,430 C/C++ body bytes (24.71% of .text) / 104,633 padding**.
The 4,485,392-byte executable matches the target SHA256. Proof:
`build/class-work/Owner/Building-48468737-r783-v1/landing/VERIFIED.json`.
Full source recovery and native adaptation remain incomplete.

All 122 old Building receipts, including event43FD30, radial4519D0 and callback
451BE0, stay fixed: source paths/bytes, exact optional semantic/switch keys,
options, quality, natural symbols, used operands and full body/padding extents.
All 12,790 unselected old rows and existing population records remain unchanged.
Callback retains its legacy path, natural _$E54, hand-written quality, full 1+15
and empty operands; it earns no repeated credit. No migration or new allowance.

Only building.hpp changed: the owned noarg nonvirtual refresh declaration and
one blank line. Actual TREE/BASE/WORKER merge was independently reproduced;
removing the insertion restores TREE byte-for-byte. All 310 unrelated headers
stay exact,311 total. Actual dependency census found three complete affected
compile groups/245 old sources. The mandatory stock full build verified all
current groups, not just those consumers; no guessed compatibility acceptance
plan was added. Keep the actual raw population/COFF/aggregate, complete stock
build/compile receipts and independent all-output replay: 160 actual
functions/340 nonempty semantic sections. Prelaunch code/input pins
preceded the real driver. Source-only and historical120 proofs earn no credit.

Original630+10 bounds and205-instruction body were independently reviewed.
The two direct CALL-byte witnesses are verified; full parent-entry provenance
remains unproved. Class ownership, void-return spelling and names remain source
hypotheses. Existing ??_H kept-elsewhere classification adds no new allowance.
The root reviewed complete guard-tail/config/inventory paths with explicit
selected-new receipt keys. Commit/sync/all-four direct notice receipts belong
beside VERIFIED.json. Preserve sealed composer, stock/landing adapters, root
reviews and actual proof folders; no production acceptance/build policy changed.
The first stock audit wrapper incorrectly required an empty executable-wide
output ledger; its refusal and sealed runtime remain intact. Recovery replays the
two existing A14 zero-credit helper omissions with unchanged production classify,
complete actual COFF/source/header/compiler pins and frozen original evidence.
Their full records equal the preceding checkpoint apart from temporary paths.
No additional output allowance, mask, binding or acceptance change was introduced.

**Next queue, in order.** Freeze the committed TREE and compose complete cohorts:

1. C1 R500 DropList copy4A5390/249+7 in
   LaterIntakes-7570d6d0-v2/codex1-r500. Independent
   DropListR500Review-7570d6d0-v1 verifies old 24, actual 25/33 functions/73
   sections, aligned full body after the false interior Ghidra entry, and sole
   copy-constructor declaration. Const spelling/incoming-caller provenance
   remain hypotheses. Fresh whole 25/merged-header --build and separate
   canonical whole-file exactness remain mandatory.
2. Reconcile later frozen deliveries against the new TREE. Prefer the latest
   cumulative whole class unit; do not repeat event/radial/refresh credit.

Later intakes and original reviews are references, not accepted increments:

- BuildingR880Intake-48468737-v2:156 published inputs/174 copies, current
  worker132 strict and retained actual artifacts. Ten pending3,354+70 versus
  R752 include refresh; after R783 only nine2,724+60 remain new. Owned finder/
  refresh declarations, frame comment and Building slot287 bool proposal still
  need explicit header/ABI review and fresh current full gates. It supersedes
  R812/R875 cumulative comparisons, never additive.
- BuildingR881Intake-48468737-v2:139 inputs/155 copies, overlapping header-free
  current125 strict packet with sensor452940/327+9, companion452A90/327+9 and
  assault4536D0/373+11, total1,027+29. It overlaps R880; accept each address once.
  Its stale raw122 cohort must gain current refresh from TREE before use.
- UnitR205Intake-48468737-v1:80 published inputs/103 copies, actual strict
  artifacts retained, worker 78/current canonical 76. Pending disguise709EC0
  537+7 and target709C70 167+9. The first original review is
  UnitR171OriginalReview-92500193-v1; the second is
  UnitR205OriginalReview-48468737-v1 (genuine slots255/256, complete 57 reachable
  instructions, two RET4 and9 NOPs). No header delta belongs to R205. Broader
  Techno target compatibility remains a hypothesis; current owner gates remain.
- AircraftR168Intake-48468737-v1:205 inputs/234 copies, worker whole 94+107/201
  strict, actual objects/aggregates/raw reports retained. Mission137414D90 adds
  1,024+0 including20 switch bytes. AircraftR168OriginalReview-48468737-v1 proves
  genuine slot137, accepted successor slot146, all296 reachable code instructions
  and five-way table. CargoABIReview independently observes197 reachable helper
  instructions/three RET0 exits and the genuine ECX/no-stack-argument caller;
  no certified full cargo-helper bound is claimed. Two own declarations still
  require explicit merge/full gates; no Rules/Cell/Bullet overlay or credit.
- FactorySaveR578Intake-92500193-v1:124 inputs/125 copies, whole 34/33old plus
  Save4B9B90/101+11, no header delta. Original review verifies genuine
  IPersistStream slot6 and46 reachable instructions/RET12/11 NOPs. Element-write
  failure returns S_OK; base/count-write failures propagate. Actual-output
  replay/current gates remain.

**Previous checkpoints.** 48468737 R752 added event684+4, whole 122, separate
canonical exact build, verified Windows mirror and four notices. All 121 old,
12,790 unselected and311 headers stayed fixed. Its original landing driver
accepted122 then refused a missing new_entries key before the build. Preserve
failed PROCESS unchanged. Sealed forward recovery audited the complete accepted
catalog/config/inventory using explicit receipt keys, then built exact without
reacceptance or policy changes. Root self-index v1 refusals/v2 corrected indexes
also stay preserved; code, inputs and compiler output were unchanged. The R752
expanded build is losslessly archived; executable/build-receipt/fresh-verification
remain in place. 92500193 UnitR135 added harvesting477+3, whole 76; b688a677 R725
landed alone with radial517+11 and zero-credit callback selector/quality migration;
efe2154a AircraftR96 added2,719+113/12. Earlier checkpoints/misses remain in git,
manifests and frozen private proof folders. No diagnostic/historical repeat credit.

**Worker controls.** Direct lanes remain C1 unowned480000–4BFFFF, C2 Building,
C3 Aircraft and C4 Unit. Reassign when a class finishes; keep cumulative plans
and best misses. Other lanes stay parked incomplete. Timer704A80/full 32 overlaps
accepted RET704A9F; no trim/removal/credit. Anim by-value remains unproved.

Fresh private scopes give no canonical approval or byte credit. Scope5 permits
only C3's existing Rules+10E0 byte-hole split and own landing declaration.
Scope6-v2 permits only real House4EF600 vector-reference declaration/needed
forward declaration, retaining const/name/caller-entry hypotheses. Its v1 wrong
slot association was refused: Unit slot132 is702F60;6FD930/6FDFC0 are absent from
its313-slot primary table. Scope7 permits only Unit slots310/311 prototypes with
X,Y,16-byte Rect and depth, provisional int return; no slot312/layout/vtable edit.
Scope8 permits only ZBuffer ctor/destructor/region-fill declarations and Height
+2C in fresh blit.hpp. ABuffer and Surface constructor guards remain outside scope.

Scope9 at WorkerPrivateScopes9-48468737-v1 permits only identical nonvirtual
MapClass::Unknown_0054E580(Cell,int) declarations in fresh private map.hpp and
map_view.hpp. Root verified genuine Unit slot86/call6FD178, packed Cell/second
DWORD,119 reachable callee instructions and two RET8/AL1/0 exits. Source types,
names and owner remain hypotheses; no certified Map successor/full-bound claim.
No callee implementation, fields/layout/statics/virtuals/other bodies are approved.
Combined proposals need explicit scope and normal owner merge/full gates.
C2 Tactical/Techno/BuildingType and C4 Tube/Foot/other House requests remain
separate evidence reviews. Retrieve local frozen files and message workers
directly; no outside publication/reverse-owner retry or goal changes.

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
    Unit R135 and Building event R752/refresh R783 are complete; DropList R500 remains queued; never repeat earlier packet credit.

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

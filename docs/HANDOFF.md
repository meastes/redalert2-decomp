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

Updated 2026-10-25. Codex is the active owner/integrator. Full executable
recovery remains active and incomplete. Generated counts: [STATUS.md](STATUS.md).

**Current exact checkpoint.** C4 Unit R135 passed one complete plan /76
strict items, canonical acceptance and a separate fresh exact executable.
The Unit harvesting update adds only7013A0, **one region /477 body bytes +3
padding**: **12,911 regions,930,116 C/C++ body bytes /24.67% of .text**,
104,619 padding. The 4,485,392-byte executable has the target SHA256. Proof:
`build/class-work/Owner/Unit-b688a677-r135-v1/landing/VERIFIED.json`.
Full source recovery and the later native port remain incomplete.

All75 existing Unit source paths/bytes, exact semantic/switch metadata, options,
symbols, used operands, complete extents and source quality remain fixed. All
12,835 unselected old rows remain verbatim, including R725's complete121-member
Building context, its natural callback/quality and all25 remaining seed rows.
Shared headers do not change: all311 actual identities are exact. The raw plan's
sole6FBC90 switch48 omission explicitly inherits only the identical current
full688 receipt (638 code, original8BFF alignment and48 table bytes). Canonical
6FBC90 stays unchanged; no bound refinement or generic optional-field shim.

Fresh owner stock strict and independent actual-object replay verify76 original
full bodies/operands, all95 emitted functions and all214 semantic sections.
Actual aggregate07497166... matches the historical actual aggregate; it is not
frozen concatenation9ff74e.... The original477+3/139-instruction harvesting body,
vtable137 successor and genuine vtable131/switch->CALL70291F/TEST AL path were
independently reviewed. Ordered storage reads, x87 stores, ordinary integer
conversion and stage/rules writes survive, including the map-cell access before
its early return. Source/method/ABI associations remain hypotheses. Compiler
FTOL is natural output, not a hand-written helper call. Existing H48 remains
stock unbound kept-elsewhere/no credit, with no new policy, alias or allowance.

Preserve UnitR135Intake-d0e52aa0-v1 and UnitR135Review-7570d6d0-v1. Composer
AfterR725UnitR135Framework-v1, its actual-b688a677-v1 child, root reviews and
Owner/Unit-b688a677-r135-v1/STOCK_SOURCE_VERIFIED.json distinguish historical
worker proof from fresh owner evidence. Sixteen composer guard tests passed.
Owner verifier-label authoring refusal and explicit late pin timing remain
preserved; actual checker/observer/candidates were unchanged. Fresh actual
output supplies the acceptance evidence. R132 malformed-reference failure,
R136 reader/Scatter misses, pending slot310/311 declarations and timer/Anim
interfaces remain excluded. Stock --build is unnecessary for the empty overlay;
the separate fresh canonical whole-file build is mandatory and passed.

**Next queue, in order.** Complete commit/sync/all-four notices, freeze the
new committed TREE, then check complete current cohorts:

1. C2 event R752 is frozen in LaterIntakes-7570d6d0-v2/codex2-r752,
   134inputs/139files. Worker119/119 carries stale118 plus event43FD30/684+4.
   BuildingLaterReviews-efe2154a-v1/a2 verifies all118 retained receipts,
   actual119/all156 functions/all332 semantic sections, original207-instruction
   full684+4, literal inventory/gaps and original vtable78. Fresh complete current
   Building composition remains; preserve all121 class/callback receipts.
   Never repeat R690/R698/radial credit or invent an output alias.

Later intakes in that frozen folder also await owner gates. C2 R783 refresh
453450/630+10 has137inputs/142files, worker120/120 and one owned nonvirtual
Building declaration. The same a2 review verifies119 retained receipts, actual
120/all157 functions/all334 sections, full205-instruction630+10, literal bounds
and the sole declaration delta. Two original CALL-byte witnesses are verified;
full caller-entry provenance is unproved. Fresh current composition/merged-header
--build/canonical gates remain. C1 R500 DropList copy4A5390/249+7 has82inputs/
84files and worker25/25. DropListR500Review-7570d6d0-v1 independently verifies
all24 old receipts, aligned complete249+7 after false interior Ghidra4A5393,
all33 actual functions/all73 sections, original Edit slot35 target4A5550 and
one copy-constructor declaration. Const spelling/incoming-caller provenance
remain hypotheses. Fresh current-cohort/--build/canonical gates remain; zero
landed credit for these later packets.

**Previous checkpoints.** b688a677 R725 landed alone: one/121 strict,
one new517+11,12,910/929,639/104,616. Proof Owner/Building-efe2154a-r725-v1.
Its callback451BE0 migrated source/hash/selector/seed quality with ZERO new
callback credit; original1+15/path/method/optional absence/empty operands and
boundary hypothesis remain fixed. Fresh MAIN121 plus diagnostic CONTROL25
replayed all146/all387 sections; only MAIN121 entered canonical. All119 old
Building receipts,12,789 unselected rows and25 seed context were preserved;
all311 headers unchanged. Original radial156-instruction CFG/eight targets,
vtable74/atexit and seed26->25 controls are reviewed. Radius/mode/filled names
remain hypotheses; ordinary sqrt game wrapper and compiler FTOL stay separate.
Commit/Windows/all-four notices are finalized. Preserve original review seals,
R725 V1 schema refusal and V2 exact finalized_head closure guards.

efe2154a AircraftR96: two/200 strict,12new/2,719+113,
12,909/929,122/104,605; proof Owner/Aircraft-7570d6d0-v1. All188 old fixed and
12,709 unselected verbatim. AI1,429+11, damage371+13, landing371+13, vectors
and naturally emitted index methods; source/free/member/static/void/behavior
hypotheses and ordered reads/writes/RNG/x87 stores remain explicit. Damage's
final virtual argument is source object. Header changes only landing predicate,
six canonical Cell declarations in the partial view and16-byte XY prefix;
no Rules/Bullet changes. Preserve R96 original-caller provenance limits,
header conflict/minimal whitespace resolution and refused precompiler pin
attempts. All200/all1,635 sections and separate header-stock/canonical builds
passed; commit/Windows/all-four notice receipts are finalized.

7570d6d0 R470/R698/UnitR75 added3,197+19/three,12,897; d0e52aa0 RectR664/
AircraftR34/UnitR49/BuildingR690 added3,095+57/ten,12,894; deeb4e8a R449 alone
added422+26/three,12,884. Preserve old source/ABI/successor hypotheses and
refused/no-space controls in their frozen reviews; no failed-run credit.
Git/manifest are the ledger. Expanded completed builds may be losslessly
archived only after every member/hash verifies; executable/final reports remain
uncompressed at their original paths.

**Worker controls.** Commit/sync/all-four notice receipts beside current
VERIFIED.json; clean fast-forward only after verified sync. Direct lanes:
C1 unowned480000-4BFFFF; C2 BuildingClass generation1; C3 AircraftClass
generation1; C4 UnitClass. Other class lanes stay parked incomplete. Preserve
best-score misses. Timer704A80/full32 overlap at accepted RET704A9F remains
held; no trimming/removal/credit. Anim by-value is unproved. C4 slots310/311
seven-stack-word evidence/proposal belongs in a fresh private header round;
canonical shared review remains. C1 buffer-interface evidence/proposal paths
were requested. No class/full-goal completion is claimed.

Private scopes earn no credit or canonical writes. Prior Scopes3/4 remain
bounded. WorkerPrivateScopes5-d0e52aa0-v1 proved two Rules+10E0 DWORD reads,
signed /256 and vtable95 successor in4185B0/full651+5. C3's explicit approval
is FRESH PRIVATE Rules byte-hole split only (unknown int at10E0, same size/
offsets/alignment) plus its own landing-destination declaration. R102/other
Cell/Bullet changes remain separate from landedR96. Preserve earlier interface
holds. C4 outside-worktree publication/reverse-owner-chat retry is unnecessary;
read frozen local files and communicate directly.

WorkerPrivateScopes6-b688a677-v2 permits only a fresh private HouseClass
4EF600 nonvirtual declaration (BuildingType pointer, vector const reference)
and a forward declaration if needed. Original ECX/RET4/vector reads and four
call/BuildingType-receiver observations were checked; source const/name remain
hypotheses. No canonical approval, Cell/Rules/Tube/Foot changes or new credit.
The first scope attempt refused an incorrect slot132 association: original Unit
slot132 is702F60;6FD930/6FDFC0 do not appear in its313-slot primary table.
Caller-entry/full-bound provenance remains required for delivery. Refused v1
and corrected v2 proof are retained. C4 R171 additional disguise helper and C2
newer helper/state-power packets await frozen intake; preserve the queue above.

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
    Unit R135 is now complete; Building event R752 remains queued; never repeat earlier packet credit.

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

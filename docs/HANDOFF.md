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

**Current exact checkpoint.** Aircraft R96 passes **two complete plans / 200
strict items** (93 main + separate mixed107), canonical acceptance and a
separate fresh exact executable. It adds **twelve regions / 2,719 body bytes +
113 padding**: **12,909 regions, 929,122 C/C++ body bytes / 24.65% of .text**,
and 104,605 padding bytes. The 4,485,392-byte executable has the target SHA256.
Proof: `build/class-work/Owner/Aircraft-7570d6d0-v1/landing/VERIFIED.json`.
Original scaffold remains explicit; full source recovery/native port incomplete.

All188 selected old sources/paths, exact optional metadata, quality, options,
symbols, used operands and full extents remain fixed. All12,709 unselected old
rows remain verbatim, including source grouping/reference order; Unit6FBC90's
current688/switch48 stays untouched. Only old raw4174B0's omitted switch field
is explicitly inherited as current36 against the identical original receipt.
Actual fresh strict COFFs and all nonempty output sections are independently
replayed. Stock --build and canonical fresh whole builds pass separately.
No new mask, alias, output allowance, compiler-helper call, trimmed extent or
source-quality exception. Both current81+107 cohorts remain whole.

Real TREE/BASE/WORKER Aircraft merge preserves the conflict between landed
INI blank line and new predicate, then resolves only the reviewed additions.
All current TREE bytes survive, including that blank line: stripping new
declarations/comment restores TREE exactly. New declarations: six canonical
Cell methods in the existing partial view (five overrides, one const occupant
method) and own bool/RET8 landing predicate. No new Cell fields, inline
Kind/Size bodies, construction or global ABI change. New aircraft_vector_xy.hpp
contains only the observed16-byte/two-double prefix; full original type/size
is unknown. Of310 existing headers, only Aircraft changes; final count311. No Bullet,
Rules, R102/R77, inherited-getter or mission-miss changes are included.

Twelve new full original regions: AI4147F0/1,429+11; damage415E70/371+13;
landing419250/371+13; vector41B630/25+7,41B750/34+14,41B780/49+15;
velocity41B7C0/45+3,41B7F0/61+3,41B830/34+14,41B860/45+3;
index41B900/134+10 and41B990/121+7. Growth/search bodies already live in
shared/techno_index.hpp and emit naturally; comment-only records add no fake
body/instantiation/keep call. Original RNG/read/write/position ordering and
real coordinate lifetimes survive. Damage's final virtual call uses the
original source object, not the old draft's warhead argument. AI uses ordinary
const-reference bitfield materialization and coordinate copies; exact physical
output does not establish unique original source spelling.

Preserve source/free/member/static/void/behavior hypotheses and x87 stores.
Predicate's original aligned418F10 caller824+8 is decoded after independently
vtable-addressed418E00;418F10's own incoming-entry witness is not claimed.
Original virtual7256C0->41B890 independently witnesses the vector successor.
Main H48 remains stock unbound kept-elsewhere/no credit despite diagnostic
40AED0 full42+6 equality; no helper binding was added. Historical actual200
selected/all1,635 semantic sections remain distinct from fresh owner proof.

Sealed intake review: OwnerNext/AircraftR96Review-d0e52aa0-v1. Composer:
AfterAircraftR96Framework-v2 and actual-7570d6d0-v2, independent root review,
and AircraftR96MergeResolution-7570d6d0-v2. V1's blank-line loss was caught
before actual preparation; V2 fixes it with exact TREE-preservation tests.
Actual first conflict attempt stays refused/zero-credit. Scratch driver first
refused before compiler for two missing resolution pins; preserved and fixed
with explicit sealed inputs, never ignored. Frozen predecessors stay intact.

**Next queue, in order.** Complete commit/sync/all-four notices, freeze the
new committed TREE, then check complete current cohorts:

1. C2 R725 replaces R698/R690 in full and must land ALONE. Only radial4519D0
   adds517+11 beyond landedR698. Existing451BE0 callback moves into naturally
   emitted Building context with zero new callback credit. Same1+15/full16,
   legacy source path, optional absence, empty operands and original
   boundary-confidence hypothesis stay fixed. Explicit source/selector/seed
   quality migration only; all25 remaining seed-population130 members must
   stay unchanged. BuildingR725Review-d0e52aa0-v1 independently replays121
   selected/all336 sections, original radial/vtable74/atexit callback and
   seed26/25 full functions/sources/operands. OriginalBranchAddendum confirms
   all156 instructions/eight jump targets. Fresh whole current class121 plus
   remaining25 seed outputs, strict/full/canonical exact gates remain.
   Raw: LaterIntakes-deeb4e8a-v1/codex2-r725. No automatic alias/exception.
2. C4 R135 supersedes R75 cumulatively: whole76, only harvest7013A0/477+3
   remains new after landedAI. UnitR135Intake-d0e52aa0-v1 frozen93files/79inputs;
   UnitR135Review-7570d6d0-v1 independently verifies all75 old receipts, raw
   header equal757, actual76/all214 sections, original139-instruction477+3,
   vtable137 successor and genuine vtable131/switch->CALL70291F/TEST AL.
   Its raw plan still omits6FBC90 switch48; future proposal must inherit only
   identical current48/688, all other optional metadata exact. Actual compiler
   aggregate07497166... differs from frozen concatenation9ff74e...; use the
   retained actual artifact. R132 parse failure and R136 reader/Scatter
   eight-miss diagnostics remain excluded. Fresh whole-current owner gates remain.
3. C2 event R752 remains separate from required isolatedR725 migration. Its
   raw134-input/139-file intake is frozen in LaterIntakes-7570d6d0-v2/codex2-r752;
   worker119/119 carries stale118 plus event43FD30/684+4. Independent review
   and a fresh complete current Building cohort are pending; preserve every
   newly landed radial/callback/cell receipt and do not repeat carried credit.

Fresh later intakes in the same frozen folder also await independent review:
C2 R783 refresh453450/630+10 (137 inputs/142 files, worker120/120, one owned
nonvirtual declaration) and C1 R500 DropList copy4A5390/249+7 (82 inputs/84
files, worker25/25, one copy-constructor declaration). R500 preserves24 old
members across two cohorts; its corrected aligned entry follows a false Ghidra
interior entry4A5393. R783 original/current-cohort/header/all-output review remains pending.
DropListR500Review-7570d6d0-v1 independently verifies the aligned249+7 body,
all24 retained receipts, all33 actual functions/all73 semantic sections, original
Edit vtable35 target4A5550 and the sole declaration delta. Const spelling and
incoming-caller provenance remain hypotheses. Fresh current-cohort/--build/
canonical owner gates remain for both packets, with zero landed credit.

**Previous checkpoints.** 7570d6d0 landed R470/R698/UnitR75,three/216 strict,
three new/3,197+19,12,897/926,403/104,492; proof Owner/Next-d0e52aa0-v1.
R470 merged full collection20+counter1;827+5 type details, provisional original
freefastcall/void/blit payload. R698446+2 preserves full DWORD key load/low-byte
callee mask/separate map and weapon reads. UnitAI1,924+12 preserves577 original
instructions,Y-before-X RNG,real coordinate lifetimes,const-ref Anim; two void
method and450F90 freefastcall identities remain hypotheses. Shared only four
declarations in Convert/Rect/Unit; old partial inventory/raw-policy limits stay
in frozen intake reviews, superseded by actual fresh owner proof for that build.

d0e52aa0 landed RectR664/AircraftR34/UnitR49/BuildingR690,five/420,ten new/
3,095+57,12,894/923,206/104,473; proof Owner/Next-deeb4e8a-r2. Preserve failed
first OS-no-space run; lossless verified archival preceded R2, zero failed-run
credit. R34 static INI/void association, slot67 int/address view and Building
successor limits450F00/447260 stay explicit. deeb4e8a R449 alone added422+26;
Swizzle void result remains provisional (EAX Count/caller use unreviewed),
Find association and Add aligned unreferenced entry/full193+15 remain hypotheses.
External House44-byte view/binding unchanged. Preserve R404/R448 failures and
R449 include-order fix. Older checkpoints/proofs stay frozen; Git/manifest are
ledger. Expanded completed builds may be losslessly archived only after per-file
verification; final receipts/executables remain uncompressed at original paths.

**Worker controls.** Commit/sync/all-four notice receipts beside current
VERIFIED.json; clean fast-forward only after verified sync. Direct lanes:
C1 unowned480000-4BFFFF; C2 BuildingClass generation1; C3 AircraftClass
generation1; C4 UnitClass. Continue class sweeps and retain best-score misses.
Wave/BuildingType/Infantry/Surface/Particle/WOL parked incomplete. No class or
full-goal completion. Timer704A80 full32 still overlaps accepted RET704A9F:
no trimming/removal/credit. Anim by-value remains unproved; R76/R89 extras excluded.

Private scopes never alter frozen packets or earn credit. Scopes3's six Cell
declarations are now landed as above; no inline bodies or global ABI expansion.
Scopes4's statistics declarations are landed. WorkerPrivateScopes5-d0e52aa0-v1
allows only FRESH PRIVATE Rules10E0 unknown-int hole split (same offsets/size/
alignment) and own landing-destination declaration, after independent original
651+5/two signed DWORD reads/div256/vtable95 successor proof. It is outside
R96; other pending Cell/Bullet changes stay unapplied. Earlier PostV8/InfantryR530/
Scopes2 holds remain. Read workers' frozen local files and message directly;
outside-worktree publication or approval retries are unnecessary for intake.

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
    complete at the current exact checkpoint above. Isolated Building R725 then
    Unit R135 remain queued; never repeat earlier packet credit.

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

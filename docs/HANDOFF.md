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

**Current exact checkpoint.** The standalone Building factory-bib signature
batch adds one region, 357 body bytes and 11 padding bytes. Its cumulative 138-source
plan, shared-header stock `--build`, complete strict/raw/COFF output replay,
canonical acceptance and separate fresh whole-file build passed:
**12,939 regions /941,590 C/C++ body bytes (24.98% of .text) /104,793 padding**.
The 4,485,392-byte executable matches the target SHA256. Proof:
`build/class-work/Owner/BuildingBib-dfa67213-r990-v1/landing/VERIFIED.json`.
Full executable recovery and native adaptation remain incomplete.

The sole header change makes 4454B0's return `bool`. All 137 old source texts,
physical receipts, paths, options, quality and optional metadata stay fixed.
Exactly one used relocation name changes from void to bool at 445620+537;
its target, addend and resolved original bytes stay exact. All 12,801 unselected
rows and ordered references, Aircraft97/compat107, CStream25/seed84, Matrix,
int-state443D60 and 310 other headers remain fixed. Unused void availability and
the old source annotation remain historical. No alias, overload, policy or
acceptance tool change.

All three actual Building-header consumers (25+98+138 sources) were replayed in
both full builds: exactly one genuine bool operand/one caller, one 357+11
definition, no void uses or hidden helper consumers. Full 357-byte original CFG,
119 reachable instructions, both AL1/0 exits, genuine Building vtable129 caller
and independently accepted 445620 successor support this batch. An additional
original CALL/TESTAL window corroborates the return; its parent entry/bounds are
not certified here. Bool versus another AL-sized return, operation and owner
spelling remain explicit source hypotheses. Historical raw/accepted manifests
were not captured; report-derived single-body review is distinct from the fresh
current full-output proof. Preserved wrapper refusals are evidence, not credit.

**Next queue.** Review C1 R845's score-provider338+14 and C2 R1055's
cumulative eight Building additions1000+40, including the sole new nonvirtual
cell-row declaration. Both complete published input sets are sealed locally at
`build/class-work/OwnerNext/C1R845Intake-dfa67213-v1-v2/` and
`build/class-work/OwnerNext/C2R1055Intake-dfa67213-v1/`. Original/source/ABI/full-output
reviews and current composition remain pending; the first C1 transport-path
refusal is preserved. Reconcile onto current Building138 and Coop23 without
recrediting bib/state/Matrix or earlier scores. These are cumulative overlapping
packets, not additive earlier rounds. Keep any new signature migration separate.
Other workers continue their class sweeps and best misses; private interface
requests retain their stated scopes below.

**Previous checkpoints.** dfa67213 added Aircraft destination/passenger1423+1
and natural existing COM support136+8, separately recorded as library support.
7f847ca0 added state443D60/795+5 and three name-only operands; both builds replayed
all260 header-consumer bodies. bcfcd20e added SavedMap729+7 and Building785+15.
059a9961 added CStream385+15 plus zero-credit typed-null migration/seed84 replay;
aec7efa4 added14 Building/Unit/Factory/Aircraft regions5301+91. Earlier checkpoints,
exact builds, refusals, commits, sync and actual worker notices remain in git and
private evidence. Expanded completed outputs are archived locally with every
member verified and final reports/executables retained. SMB is optional: the
private sync script uses the existing SSH transport when the mount is absent,
verifying raw changed-file, inventory and worker-config hashes/native Git state.
No repeated credit or class/full-goal completion.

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
Scope10 at WorkerPrivateScope10-bcfcd20e-v1 permits only the paired private
Techno base/Building override slot170 declarations with existing UnknownFacingDir
return and Abstract target. Original full 995/376-byte CFGs, RET8, vtables and
Building13NOP-to-VT285 successor are verified; zero canonical uses. Incoming
callers and exact source ABI spellings still require review. No base source,
layout, fields, vtable-count, aliases or availability cleanup is approved.
C1's R820 statistics-helper request is stale:4A97B0/827+5 is already canonical
at Draw_Type_Details_004a97b0.cpp; the worker was told to move on.

C3 may also iterate the owned nonvirtual418F10 private declaration using existing
Abstract types; no Rules1425/Cell/Bullet/foreign fields, slot126 or layout change.
This grants private exploration only, with original bounds/source ABI evidence
still required before canonical adoption.

Other C2 Tactical/Techno/BuildingType and C4 Tube/Foot/House requests remain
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
    Unit R135, Building event R752/refresh R783, DropList R500 and the compatible14-method batch are complete; never repeat earlier packet credit.

12. C1 R656 CStream, SavedMap R676, compatible Building R989 and the isolated
    R991/R950 int-state signature, C3 R284 Aircraft97 and the isolated R990 bib
    signature are complete. Current Building and co-op score deliveries remain queued.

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

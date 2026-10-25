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

**Current exact checkpoint.** Building radius selection451930, voxel barrel
fire coordinates44ED60 and SHP turret animation frame43BD40 add three regions,
**736 C/C++ body bytes +16 padding**. One complete155-source Building plan,
stock shared-header `--build`, canonical acceptance and a separate fresh
whole-file build passed. Counts: **12,966 regions /946,105 C/C++ body bytes
/104,998 padding**. The 4,485,392-byte executable matches target SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Proof: `build/class-work/Owner/Building155-5d9681ab-v1/landing/VERIFIED.json`.
Full executable recovery and native adaptation remain incomplete.

Radius selection preserves signed byte radii and signed weapon-range division
by256. Barrel coordinates preserve previous-burst selection, mirrored barrel
Y offset, matrix transform, integer FP conversion, world coordinate addition
and the turret pixel offset. The SHP frame operation removes Anims9 first;
frame-1 does not store the current frame, while a real frame builds the image,
underscore and wrapping frame letter before starting the new animation and
storing the frame. Ordinary string operations generate automatic compiler
inlining; no dummy helper emitter, manual compiler-helper call or extra guard.

Independent original checks cover all three complete CFGs (251 instructions),
RET0/RET12/RET4 contracts, fixed NOPs, canonical successors and actual outcalls.
Two complete original barrel callers are interface witnesses only, with zero
source credit. The turret has no discovered incoming entry or primary virtual
slot; member ownership, visibility, void/int and original name remain explicit
compatible source hypotheses. Existing6D8640 ignores ECX and cleans one stack
word; the radius caller consumes AL through the existing shared declaration.
Its older canonical seed definition/signature remains untouched. Matrix/vector
and Tactical callees remain external where unrecovered; original string data
and compiler-inlined copies receive zero new data credit.

Both immutable worker packets retain complete actual raw/accepted/report,
aggregate, script, command and COFF hash chains. Full-output replays preserve
all152 existing sources and receipts, all189 existing emitted functions and
all211 nontext sections; only three new functions/FPO records are added in the
combined unit. All12811 unselected rows and ordered reference maps stay verbatim.
The real TREE/BASE/WORKER header merge adds only one own nonvirtual declaration;
all312 other headers and all layouts/vtables are fixed. Every complete affected
consumer (25+98+155=278 sources) was replayed in both full builds, including the
existing full INI writer and its single wrapper call. Existing two A14
zero-credit policies are unchanged. No new allowance, alias or acceptance change.

**Next queue.** C1 R1184 current ordinary-source refresh is captured at
`C1R1184Intake-5d9681ab-v1` (602 frozen inputs plus index). It supersedes
R1113/R997 source for the two launcher/registry and three trig proposals,
551 body+41 padding. Probe now has one five-entry ref block and ordinary
RegCloseKey(key); trig uses ordinary double sample locals. Source-read qualifier
holds are resolved by these replacements. Independent full original CFGs,
API/import identities, FP widths and all15 actual functions/sections/relocations
have been replayed at `C1OrdinaryOriginal-5d9681ab-v1` and
`C1OrdinaryWholeReview-5d9681ab-v2`; all ten old canonical receipts stay fixed.
Current owner plan checks, canonical acceptance and fresh whole-file gates remain. Probe's unaccepted zero-argument symbol changes cdecl to fastcall; source
convention/bool spelling stays explicit, with no old canonical alias or receipt
migration approved. Do not repeat earlier packet credit or add rendering386+14
without its own review. All older packets remain frozen.
BufferGet/Put176+16 and these Building736+16 are now canonical: never repeat
older packet credit. Constructors/deleting dtors still require genuine original
emitting units. Current Building155 includes the reset at its retained flat
path. Selection/name migration, offset ownership, new Rules fields and foreign
interfaces retain separate reviews. Reassign only completed classes; recover
locally when no deliverable is ready. Direct worker messages are authorized;
keep delivery artifacts frozen and retrieve them through the existing transport.

Scope13 at `C2RulesFieldsScope13-5d9681ab-v3` permits only a fresh private
Rules hole split for BuildingTypeClass*+3F0 and signed DWORD+3F8, retaining3F4
and3FC..433 as reserved bytes and every existing interface/layout. Independent
original proof covers slot126 full2336 (2290 code/738 instructions,2 internal
alignment,44 switch data), primary Building VT126 and canonical447240 boundary.
Pointer/cap meaning remains a hypothesis; zero canonical/source credit. These
fields alone do not guarantee compilability. Slot221 ABI and Random header/
compiler-counter issues retain separate evidence holds; no casts through stand-in
owners, duplicate classes, foreign implementations or sparse1057 source cut.
Normal current cumulative/header/full-output/full-build gates still apply.

**Previous checkpoints.** 5d9681ab recovered buffer stream transfers176+16.
e8ee708e normalized the existing fence reset with zero new credit. c854c718
added Building fence/upgrade938+22. Earlier exact checkpoints and refusals remain
in git/private evidence. Verified expanded build outputs are archived locally
only after every member is checked, retaining final reports and executable.
Existing SSH mirror verification remains the fallback when SMB is absent.
Full recovery remains active and incomplete.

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

Scope11 at `BufferStreamsOriginal-59331472-v1` permits C1 private recovery of
BufferStraw::Get773840 and BufferPipe::Put773730 outside its address lane.
Owner independently verified the original RTTI names, primary Straw/Pipe bases,
3/5 vtable slots and both observed 88-byte CFGs with +C/+10/+18 field accesses.
Use existing Straw/Pipe/Buffer types and propose fresh derived-header copies.
1C is a minimum observed prefix, without a certified allocation/class size;
complete boundaries, padding and source ABI still need review before adoption.
No constructor/destructor implementation, reserved display/INI caller source,
dummy emitter or manual compiler-helper call is authorized. The deleting
destructors49ED60/49EDD0 remain pending genuine original emitting units.
This is private scope only, with zero canonical approval or byte credit.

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
    signature, co-op player-score provider and current Building extensions are complete.
    C3 R385 Abstract, R394 Cargo and cumulative R410 Radio are complete at the
    59331472 checkpoint. C2 R1101 psychic/INI is complete at the current checkpoint.
    New deliveries and interface requests retain their gates.

13. The isolated47FCC0/51FC60 helper definition cleanup is complete with zero new credit.

14. Building fence traversal and upgrade animation are complete:938 body +22 padding.

15. Existing44E570 reset identity cleanup is complete with zero new credit.

16. BufferStraw Get and BufferPipe Put are complete:176 new body+16 padding; constructors/dtors still pending.

17. Building radius, voxel barrel coordinates and SHP turret frame are complete:736 body+16 padding.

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

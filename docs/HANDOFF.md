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

**Current exact checkpoint.** C1 collection R449 replaces R404/R393 in full
and lands ALONE: **one plan / 20 strict items**, canonical acceptance and a
fresh exact **12,884-source** executable. It adds **three regions / 422 body
bytes + 26 padding**: **920,111 C/C++ body bytes / 24.41% of .text**, with
104,416 padding bytes. The actual executable is 4,485,392 bytes with the target
SHA256. Proof under `build/class-work/`: `Owner/Collection-5a4e2a2f-r449/landing/VERIFIED.json`.
Original scaffold remains explicit; full source recovery and the native port
remain incomplete.

The 44-byte collection now has one shared declaration, an original timer,
five type pointers, count and aggregate cost. The 17 prior complete bodies,
padding and options remain exact; four selected definition/four used-operand
spellings change while their physical targets/addends/bytes stay fixed. Only
three reviewed seed rows become handwritten. All 12,864 unselected old rows,
all old paths and exact optional semantic/switch metadata remain unchanged.
The full thirteen-static cohort and the original separate Clear-only split
remain explicit. External House keeps its existing 44-byte UnknownHouseBase
view and constructor binding at 4A6910; no alias/global rewrite was introduced.

IDSource gains only forward declarations and three typed accessor declarations;
its physical storage is unchanged. Their inline definitions live in the new
collection header, preserving existing template implementation guards. Swizzle's
C++ void return remains a source hypothesis: the original leaves Count in EAX,
and caller-result use is still unreviewed. Find's static class association and
the original developer class name remain hypotheses. Add 4A6940 retains its
aligned unreferenced-entry hypothesis after the independently observed preceding
RET/NOP gap; its complete 193+15 extent is fixed, not candidate-derived.

The first actual R404 stock check passed strict20 but its full build refused
20 missing template selectors across four cohorts; preserve `Owner/Collection-5a4e2a2f/REFUSED.json`.
R448 is a diagnostic, not an accepted delivery. R449 repairs the include-order
failure. Independently retained controls verify 273 old complete regions and
455 emitted functions; five local-label spellings have identical values and
existing `$local` receipts, with no verifier-policy change. Fresh owner stock
and canonical builds both pass separately. Actual fresh strict output is replayed
as all twenty selected extents / 54 sections plus one uncredited iterator. The
iterator is stock UNBOUND kept-elsewhere, not original_duplicate: its complete
48 bytes equal the original 40AED0 copy (42 code+6 NOP), with no relocations,
new binding, hand-written helper call or output allowance.

Independent frozen intake, guard and actual-context reviews are sealed as
OwnerNext/CollectionR449Review-5a4e2a2f-v1, CollectionR449GuardReview-5a4e2a2f-v1
and CollectionR449ActualReview-5a4e2a2f-v1. The closed correction framework has
31 compiler-free guard tests. Historical worker/control proof, actual owner
strict objects and fresh whole-file proof remain distinct evidence categories.

**Next queue, in order.** Freeze new actual committed-TREE contexts after this
checkpoint, commit/sync/notices first, and preserve every frozen worker packet:

1. C2 R664: whole40 WWMouse, 39 unchanged plus naturally emitted real Rect
   four-int constructor42BCD0 / 32+0; no headers or caller edits. Independent
   RectR664Review-ea4ad3c0-v1 replays all40 retained selected extents. Historical
   strict object is absent; current stock/all-output/full gates remain. The
   broader incompatible Rect zero-default experiment is excluded.
2. C3 Aircraftg1 R34 replaces R18/R25/R31: plans81+107, four proposed new
   regions / 1,685 body+27 padding (includes R18's474; never additive). Header
   changes only two static Read/Write_INI declarations; physical ABI/source
   association and void return stay explicit hypotheses. All184 current paths,
   source and used receipts are exact. The raw old4174B0 row omits canonical
   switch_data_bytes36: explicitly inherit that same current36 before checking.
   AircraftR34Review-5a4e2a2f-v1 independently replays actual188 strict extents
   and all1,614 nonempty output sections. No private Cell-view experiment is
   included; all actual-current/owner gates remain.
3. C4 Unit R49 replaces R31/R14/R3: whole74, all73 current unchanged; only
   6FBC90 / 688+0 remains new. Complete688 includes638 code, original8BFF
   alignment and a48-byte/twelve-target dispatch table. The external frame
   table is writable original .data; extern const is a read view, not protected
   storage. UnitR49Review-5a4e2a2f-v1 preserves all74 R31 receipts. The actual
   strict COFF is absent, so independent fresh owner output proof remains;
   no header change. R14's708 bytes are already landed, not pending again.
4. C2 Buildingg1 R690 replaces R686/R678: whole118, 114 current exact plus
   four proposed / 690 body+30 padding; no headers. Forwarders447240/50 add10,
   cached bounds450DD0 adds302, visible draw43A200 adds378. Mixed Object107
   stays a separate whole cohort. BuildingR690Review-5a4e2a2f-v1 independently
   replays actual118 extents / all330 nonempty sections; distinct private
   object identities stay explicit. The slot67 int/int address-cast view and
   successor-entry provenance limits450F00/447260 remain explicit; no silent
   bound/padding exception. Actual-current and all owner gates remain.

These five plans total420 selected items and ten prospective regions / 3,095
body+57 padding, with no credit until their own gates pass. The Unit704A80
full32-byte wrapper remains held: its final RET704A9F is accepted separately.
No trimming, old-leaf removal or extra credit. Anim constructor by-value remains
unproved/out of scope.

**Previous checkpoints.** Parent5a4e2a2f landed FactoryR388, BuildingTypeR636
and UnitR14: 3/174 strict, six/1,094 body, fresh12,881/919,689/104,390; proof
Owner/Next-ea4ad3c0. All12,875 preceding receipts stayed exact. ea4ad3c0 landed
Fogged6/793 and WaveUpdate724200/1002,4/231 strict,seven/1,795,fresh12,875;
Owner/FoggedWave-b8e76d5f-r2 retains its failed checks and the exact FF60
option/padding/operand exceptions, now fixed current receipts. b8e76d5f landed
23/10,425 through12/370;347a3861 landed261/60,088 through50/745. Older
independent bounds, ABI, output and failure records stay under their existing
Owner/OwnerNext proofs; no failed gate counted as acceptance.

**Worker controls.** Commit/sync/all-four direct-notice receipts live beside
the current VERIFIED.json. Clean fast-forward only after an explicit verified
sync notice. Direct lanes: C1 unowned480000-4BFFFF; C2 BuildingClass generation1;
C3 AircraftClass generation1; C4 UnitClass. Waveg3 is PARKED INCOMPLETE after
R12050.94 cell rebuild; preserve geometry77.88,pixel84.72,Load80.67,sonic15.78.
BuildingType, Infantry, Surface, Particle and WOL remain parked incomplete.
C2 Cell action97.16/100shape and coordinate offset47.06, C3 runtime misses,
and C4 idle95.02, explosion87.54/81.21, weapon21897.38/18267.31 and reader71.21
remain resumable misses, with no accepted credit.

Private scopes remain separate from frozen deliveries. Prior scopes are
WorkerPrivateScopes-PostV8-v1, InfantryR530PrivateScope-b8e76d5f-v1 and
WorkerPrivateScopes2-b8e76d5f-v1. New WorkerPrivateScopes3-5a4e2a2f-v1 allows
C3 to reuse six exact canonical Cell signatures in its private partial view,
with no Kind/Size inline bodies, construction or global ABI change.
WorkerPrivateScopes4-5a4e2a2f-v1 allows C1's later statistics4A97B0 caller
(Surface inECX, Convert inEDX, two stack inputs), declaration-only Convert
selector485AA0 and real Rect point constructor453E40 in fresh private headers.
The accepted453E40 Leaf transliteration and all callee bodies remain untouched.
No private scope itself earns source credit or waives full owner gates.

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
11. C1 R404 collection alone, then C2 R664 Rect, C3 AircraftR18 and C4 UnitR31:
    actual committed-TREE composition and all owner gates; no additional credit yet.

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

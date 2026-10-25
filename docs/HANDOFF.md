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

Codex is the active owner/integrator. The full recovery goal is active and
incomplete. Current accepted counts are generated in [STATUS.md](STATUS.md).

**Current exact checkpoint.** The six post-V8 packets passed all **12 plans /
370 strict items**, canonical acceptance and a fresh exact **12,868-source**
executable. They add **23 regions / 10,425 body bytes**. Current coverage is
**916,800 C/C++ body bytes / 24.32% of .text**. The actual fresh executable is
4,485,392 bytes with the target SHA256. Receipt under `build/class-work/`:
`Owner/PostV8-347a3861/landing/VERIFIED.json`. Original scaffold remains explicit;
this is not full source recovery or playability evidence.

Every one of the 12,845 previous paths, exact semantic-name presence/value,
body, switch extent, options and frozen padding/full extent is preserved.
There are no new option exceptions or padding refinements. The six changed old
sources equal their checked drafts; all other old source hashes remain fixed.
Eleven shared headers changed, including the new real Infantry piggyback-pointer
header. Current Unit's 70-member compatibility cohort was already exact and was
not reaccepted or credited.

The successful stock check is `build/check/owner-post-v8-347a3861/`; its combined
whole-file check also matched all 12,868 sources. Actual committed-TREE merge,
normalization and independent review are sealed under
`OwnerNext/PostV8Framework-v1/actual-347a3861-normal-v1/` and
`actual-347a3861-review-v1/`. Current TREE/BASE/WORKER preserved all landed bool,
Facing, FrameRate, Techno8 and Unit declarations. RGB's true conflict retained
TREE byte-for-byte because the incoming interpolation declaration already existed.
Three omitted old switch fields inherit their exact current values; an explicit
contradiction refuses. Only five BuildingType selector prefixes were normalized
to actual canonical selectors. No old semantic key was added, removed or renamed.

**The six follow-ons are complete.** Do not reaccept old worker packets:

1. C1 R305 DirectDraw: seven new / 1,198 body, superseding R233/R222/R218/R204.
   Current Clipper slots/SetHWnd remain. New Restore+4C and VerticalBlank+58 COM
   declarations have independent original evidence. The existing display-mode
   callback uses real vector destructor/accessor macros; no new helper binding.
2. C1 R339 EMPulse: one new 981-byte Apply, whole 25-member unit. Only the
   AnimTypeClass pointer at Rules1438 is added; bool1498 remains current.
3. C3 R144 particles/math: seven plans / 135 items, five new / 297 body.
   Matrix34 includes the ordinary by-value inverse and real copy constructor;
   three Vector3 members and the Coord setter complete the increment. Current
   INI and RGB declarations remain. Earlier strict/retained object distinctions
   are preserved in ParticlesR144Review-v1 and its RetainedAddendum.
4. C2 R532/R535 BuildingType: four new / 4,978 body, whole 66-member unit.
   Point2D animation Offset keeps the same 0x44 layout; genuine pointer fields
   DoorAnimData11C0/SpecialZOverlayData11C4 and five current selectors are retained.
   Image loading preserves the roof fallback flag11A4 and original string identity.
5. C4 R476 Infantry: one new / 763 body, whole 98-member unit. Existing semantic
   absences/values, real first-unit Building include and extracted Facing/FrameRate
   remain. The 509860 specialization has its sole consumer at the old unit position.
   R522 is a later rebase of this placement, not additional recovered body.
6. C3 WaveR55: five new / 2,208 body, whole 37-member unit; supersedes R45/R36.
   Full 810/548-byte constructors, tables/direction and 392-byte Damage_Cell are
   accepted. WaveR55DeltaReview-v1 verifies the actual object and all outputs,
   six minimal shared deltas and the same-ABI Damage_Cell purpose name at 721EB0.
   Its two old caller references retain exact target/kind/addend/resolved bytes.
   The earlier optional R45 physical-storage diagnostic refused the BSS raw-pointer
   model; this is preserved separately from successful stock semantic accounting.
   No production verifier/output allowance changed.

Independent originals/declarations remain in FollowonOriginalReview-f5e00e6c-v1,
DirectDrawR305DeclarationReview-v1, ParticlesR144Review-v1,
BuildingTypeR525Review-v1, InfantryR476Review-v1 and its ContextAddendum,
WaveR45Review-Final-v1 and WaveR55DeltaReview-v1. Keep object identities explicit:
R144's strict Matrix object is absent; its distinct retained R142 object was
replayed under reconstructed refs. R525's distinct R523 retained object has an
unbound 48-byte iterator kept elsewhere by stock rules, with no new binding or credit.
R476 has no published COFF. Fresh owner stock and canonical builds supply the
actual acceptance evidence.

**Next queue, in order.**

1. Fogged is separate: prospective 25 members, 19 old plus six new / 793 body.
   FoggedUnitReview-v1, FoggedCtorProof-v1, FoggedFutureReview-v1,
   FoggedOwnerDecision-v1.json and FoggedDeclarationOwnerReview-v1.json retain
   reviewed evidence. Only FF60 may change O1-to-O2/padding0-to9/full39-to48;
   its 39-byte body earns no new credit. All19 old paths/exact semantic keys and
   receipts remain. Future Load/const Compute_CRC use genuine own manglings;
   keep true purecall4B8960/baseCRC4101B0 and existing Save. The old misleading
   50-output model lacked these overrides and must not be reused. Default
   construction zeroes members; memberwise copy construction excludes padding,
   while implicit assignment copies four DWORDs including padding. Fresh actual
   committed-TREE composition, header/consumer/output review and all owner gates
   remain. No canonical Fogged increment is claimed.
2. C3 WaveR80 is a later frozen cumulative38-member proposal rebased on347a3861.
   Its six pending regions overlap all five now-accepted R55 additions, so only
   Update_Wave724200 (1,002+6) is prospective new credit. Preserve current 37
   members and purpose names, actual headers and old receipts. Two real projected
   Point2D fields D8/E0 are the new own-Wave layout delta; E8..117 stays a hole.
   Actual original/declaration/output review and all owner gates remain.

**Prior checkpoint.** V8 landed in 347a3861: 50 plans / 745 strict items,
261 new /60,088 body and fresh exact12,845 sources. The only reviewed old option
exceptions were O1-to-O2 at 4B35A0/6010E0/601180, with original padding +3/+9/+12;
all bodies were unchanged, zero body credit. Those are now fixed current receipts.
Owner/V9-f5e00e6c retains the fresh exact build and the postaccept Dialog padding
refusal, original/reference review and narrowly reviewed resume. Earlier failed
V8 checks and the private wrapper's diagnostic ordering repair remain distinct
from acceptance. The immutable raw selection and full composition/review remain
under OwnerNext/frozen-1aa9a637-v8 and OwnerNext/V9Prep-v1.

**Worker controls.** All four workers received the committed 347a3861 sync notice;
the current exact checkpoint is committed before its Windows sync/direct notice.
Fast-forward only after an explicit committed sync notice. Lanes: C1 unowned
480000-4BFFFF; C2 BuildingTypeClass; C3 WaveClass g3; C4 InfantryClass. Surface,
Particle and WOL remain parked incomplete with resumable misses. No Windows
full-build retry, installation or reverse direct-chat retry is requested.

New private scopes were directly granted after bounded original checks in
WorkerPrivateScopes-PostV8-v1: C1 R368 may test the observed nonvirtual House
4E5E30 call interface (return/fourth argument/full callee ABI remain provisional);
C2 R616 may extend its genuine Rect/NoInitClass experiment to the BuildingType
load-constructor initializer; C3 R81 may declare the separate Cell58DB50 comparison
(two WORDs, full EAX0 equal/1 unequal, RET4) and reuse current Coord Set434820.
These are private hypotheses, no canonical adoption or credit. Preserve existing
frozen packets and every required compiler output. Root's House evidence is an
entry window only, not a complete callee/return proof. Earlier narrow timer,
DirectDraw/WOL/video and Particle hypotheses retain their recorded limits.

**Storage.** Five inactive old checks and two inactive auto full builds are
losslessly archived under build/archived-checks and build/archived-builds, with
per-file restore/hash receipts in Owner/StorageArchive-1d952a23 and
Owner/StorageArchive-f5e00e6c. No original input or candidate/proof was discarded.
FreshManifestStorageResearch-347a3861-v1 is sealed compiler-free research only:
synthetic contracts pass and compact storage is promising, but no production
schema/tool changes or real-build savings are claimed. Its finish guard records
concurrent owner acceptance honestly. Any implementation is a separate reviewed
tooling batch with unchanged acceptance and a fresh exact build.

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
9. Separate Fogged25, then later WaveR80 (+1/1,002 after current R55): actual
   committed-TREE composition and all owner gates; no additional credit yet.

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

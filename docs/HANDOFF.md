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

**Current exact checkpoint.** Factory R388, BuildingType R636 and Unit R14
passed **3 plans / 174 strict items**, canonical acceptance and a fresh exact
**12,881-source** executable. They add **six regions / 1,094 body bytes**:
**919,689 C/C++ body bytes / 24.40% of .text**. The actual fresh executable is
4,485,392 bytes with the target SHA256. Receipt under `build/class-work/`:
`Owner/Next-ea4ad3c0/landing/VERIFIED.json`. Original scaffold remains explicit;
full source recovery and the later native port remain incomplete.

All 12,875 old source bytes/paths, exact semantic-name and switch key presence/
values, symbols/selectors, options, bodies, padding/full extents and relocation
records remain exact. No old option, bound, padding or reference exception was
introduced. The sole raw Factory 4B9EB0 selector-prefix refinement was normalized
back to its actual current prefix before checking; its full symbol never changed.
The three shared-header merges preserve current TREE and add only the reviewed
House/Factory/Unit nonvirtual declarations. No global ABI/binding/output-policy
change, alias or hand-written compiler-helper call was introduced.

Factory Start_Next_Queued at 4B9D70 adds 114 body and 14 padding bytes. The
complete original House 4E5E30 body (1,464+8, four tables and eleven RET16
paths) supports its int status interface, including status 3. Exact enum/name/fourth-argument meaning remains provisional;
no House body is recovered here. BuildingType's two cost methods add 272 body and 16 padding bytes with
no own header changes. Unit R14 supersedes R3: 73 selected regions, three new / 708 body+28 padding.
Turning at 6FB890 adds 544 body bytes (165 instructions); 6FBAB0 adds 129+15,
and 7049F0 adds 35+13. Do not count R3 or the old R532 additions again.

Actual committed-TREE composition/original/declaration reviews are sealed in
OwnerNext/NextDeliveriesReview-b8e76d5f-v1, UnitR14Review-ea4ad3c0-v1 and
NextDeliveriesActual-ea4ad3c0-v1. Sixteen compiler-free guards pass. All 168 old
selected receipts and 1,149 old used relocation contexts remain exact. Historical
strict COFFs were absent; distinct retained C1/C2 objects supplied selected-only
proof, Unit had none. Fresh owner stock objects were retained and all 174 actual
strict complete extents independently replayed exact; stock strict supplied full
output-policy accounting. The actual combined stock full report/reference.exe
was also retained and target-hashed. Canonical acceptance and the separate fresh
whole-file build then passed. These are distinct evidence categories.

**Next queue, in order.** Freeze new actual committed-TREE contexts after this
checkpoint; preserve every frozen worker packet:

1. C1 R404 collection: cumulative 20, replacing R393 in full; three prospective
   new 422 body+26 padding bytes. CollectionR404Review-ea4ad3c0-v1 independently replays the actual
   strict 20 extents / 52 sections and pins four old symbol/four operand-name changes.
   This changes C++ owner/signature spellings and must land ALONE before R664.
   Only three reviewed seed rows become handwritten; full 13 statics and the
   separate Clear-only split stay explicit. Preserve external House's existing
   UnknownHouseBase constructor view/binding at 4A6910 as unresolved organization,
   with no new alias/global rename. Add's aligned unreferenced-entry hypothesis
   remains explicit. Actual new committed-TREE preparation and all gates remain;
   R400 is diagnostic, not the frozen delivery. No additional credit yet.
2. C2 R664: cumulative 40 WWMouse, 39 unchanged plus naturally emitted real
   Rect four-int constructor 42BCD0 / 32+0; no headers or caller edits. Independent
   intake RectR664Review-ea4ad3c0-v1 replays all 40 selected full extents from the
   distinct retained object. Historical strict object is absent; actual-current
   composition, all-output/whole-file/canonical gates remain. The broader private
   Rect zero-default experiment is globally nonviable and excluded.
3. C3 Aircraftg1 R18: cumulative 79, 77 current plus two proposed / 474+22 padding,
   no header changes. Independent intake/current contexts/all owner gates remain.
4. C4 UnitR31 supersedes R14/R3: cumulative 74; after this checkpoint only
   6FBC90 / 688 is prospective new. Its complete body includes 638 code bytes,
   two alignment bytes and a 48-byte/twelve-target dispatch table. Preserve all 73 current
   receipts; independently review full original extent/table/ABI before promotion.
   The 688-byte increment is not yet accepted; all owner gates remain.

The Unit 704A80 full 32-byte timer wrapper remains held: its final RET 704A9F is
already accepted separately. No trimming, old-leaf removal or extra credit.
Resolve this original shared-tail connection independently before any promotion.

**Previous checkpoints.** ea4ad3c0 landed Fogged6/793 and Wave Update724200/1002,
4/231strict,seven/1795body,fresh12,875. Proof is Owner/FoggedWave-b8e76d5f-r2.
Its reviewed FF60 O1-to-O2/pad0-to9/full39-to48 and exact ten Fogged operand/
three-selector changes are now fixed current receipts, not generic exceptions.
Fogged Load/CRC declarations use genuine own targets; their bodies remain open.
Index20/DrawRecord16 preserve widths and copy-padding distinctions. Old Infantry
506650 uses DrawRecords[0].unknown_00. Wave now38; R80/R103 are already landed,
zero additional credit. The preserved first check's old Infantry accessor error,
strict BSS diagnostic refusal and prewrite tuple/list wrapper repair remain under
existing Owner/OwnerNext proofs. No failed gate counted as acceptance.

b8e76d5f landed23/10,425body through12/370,fresh12,868; proof
Owner/PostV8-347a3861. V8 is347a3861,261/60,088body through50/745,fresh12,845;
its three old O1-to-O2/padding exceptions are fixed receipts. All prior original,
declaration, strict/retained distinctions and failed checks remain preserved.

**Worker controls.** All four received the verified ea4ad3c0 Windows sync notice;
this checkpoint is committed before its Windows sync/direct notice. Clean
fast-forward only after an explicit committed sync notice. Direct lanes:
C1 unowned480000-4BFFFF; C2 BuildingClass generation1; C3 AircraftClass generation1;
C4 UnitClass. Waveg3 is PARKED INCOMPLETE after bounded R12050.94% cell rebuild;
retain geometry77.88,pixel84.72,Load80.67,sonic15.78 and all resume evidence.
BuildingType, Infantry, Surface, Particle and WOL remain parked incomplete. C2
Read_INI76.95, bounds57.44 and gradient86.96 remain resumable misses. C4 idle95.02,
explosion87.54/structural81.21 and harvesting97.12 are misses, no credit.

Private scope receipts remain hypotheses only: WorkerPrivateScopes-PostV8-v1,
InfantryR530PrivateScope-b8e76d5f-v1 and WorkerPrivateScopes2-b8e76d5f-v1.
Coord413770's original54-byte hidden-result/RET4 evidence permits the private
To_Cell hypothesis; preserve its accepted explicit-output source and free helper.
C2's global Rect experiment regresses WWMouse/MSFont and stays excluded. Shared
Anim constructor by-value is unproved/out of C4 scope. Preserve every required
output and frozen packet; no aliases/pragmas/suppression/ordinal allowance,
Windows full-build retry, install, reverse-chat retry or other-chat goal change.

**Storage.** Five old checks and eight old auto full builds are losslessly
archived under build/archived-checks and build/archived-builds. Two inactive
prior owner fresh-build trees were also losslessly archived under
StorageArchive-ea4-owner-full, retaining their reports and exact executables
uncompressed. Existing receipts preserve every file's restore hash; no original
input or unique proof was discarded. FreshManifestStorageResearch-347a3861-v1 remains
compiler-free research only, with no production schema/tool change or measured
real-build savings. Any implementation is a separate reviewed tooling batch.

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

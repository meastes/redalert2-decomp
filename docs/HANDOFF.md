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

**Current exact checkpoint.** Fogged25, current Unit70, Infantry98 and Wave38
passed **4 plans / 231 strict items**, canonical acceptance and a fresh exact
**12,875-source** executable. They add **seven regions / 1,795 body bytes**:
**918,595 C/C++ body bytes / 24.37% of .text**. The actual fresh executable is
4,485,392 bytes with the target SHA256. Receipt under `build/class-work/`:
`Owner/FoggedWave-b8e76d5f-r2/landing/VERIFIED.json`. Original scaffold remains
explicit; full source recovery and the later native port remain incomplete.

All 12,868 prior paths, exact semantic-name presence/value, bodies and switch
extents remain fixed. Only the previously independently reviewed FF60 exception
changes old options/extents: O1-to-O2, pad0-to9/full39-to48, its39-byte body
unchanged and zero body credit. Every other old option/padding/full receipt is
fixed. The Index static's FF60 semantic key remains absent. Current Unit70 and
Infantry98 are complete companion cohorts; they add no recovered body.

**Fogged layer.** The complete bounded25-member layer includes19 old plus six
new /793 body: Index cleanup64, NoInit constructor78, DrawRecord Fetch41,
Vector equality82, Vector Resize259 and Dynamic Resize269. Genuine Load and const
Compute_CRC declarations use their own names/targets; their bodies remain
unrecovered. True purecall4B8960 and Abstract CRC4101B0 remain distinct. The old
misleading inherited-name-to-derived-address availability was corrected only in
this unit's reference map. No global binding policy or compiler-output allowance
changed. The real Index20 model and DrawRecord16 layout preserve ordered widths;
copy construction skips padding while implicit assignment copies four DWORDs.

Fresh strict output and independent original/COFF review pin exactly ten old
Fogged operand-record changes and three natural static selectors. Four FF60
field addresses now use Index base865E40 plus4/8/C/10 instead of separate opaque
names; each effective address/resolved byte is identical. The exact ten records
are pinned, with no general equivalent-addend or alias rule. All15 original CRT
slots and selectors E46/E43/E52 were verified from the actual fresh object.
`OwnerNext/FoggedFF60ReferenceReview-b8e76d5f-v1/` and the landing owner's narrow
reference decision retain evidence. Its initial diagnostic correctly remained a
refusal: Index occupies part of shared BSS, not its own20-byte COFF section.
This is separate from the passed full stock output audit.

Current Infantry placement506650 is a newly discovered Fogged consumer. Its only
source compatibility edit replaces DrawRecords[0].unknown[0] with the same DWORD0
field unknown_00; all763+5 bytes remain exact, zero new credit. The initial
Fogged/Wave check refused at this old accessor and its full build failed at the
same compile error. Those reports remain in Owner/FoggedWave-b8e76d5f and the
matching build/check directory. The successful r2 inputs are frozen separately;
no failed gate was counted as acceptance. Actual committed-TREE preparation and
17 compiler-free guards are in FoggedActualPrepFramework-v1; initial a3 output
without genuine overrides remains diagnostic only and must not be reused.

**Wave increment.** Update_Wave724200 adds1,002+6, full original CFG278
instructions. Wave now has38 members. Only two projected Point2D fields D8/E0
replace part of the old hole; E8..117 remains opaque. The real occupied-cell
operation723360 is declared, with source-name/unused-return hypotheses explicit.
Three old calls change only the same-ABI724200 purpose name and retain exact
kind/target/addend/resolved bytes. WaveR80Review-b8e76d5f-v1 independently replays
all38 full extents, all53 previous function bytes and every54 emitted function /
126 nonempty semantic section. Its two actual header conflicts were resolved to
precisely the incoming minimal chunks, preserving all other current TREE bytes.
R103 is a later rebase of the same update, not another recovered function.

The stock combined check also retained its actual full report/reference.exe,
verified at12,875 sources before canonical acceptance. The first canonical
wrapper stopped before writes because three Python selector tuples were compared
with their JSON lists. FoggedWaveSnapshotReview-b8e76d5f-v1 independently reviews
the exact three-pair comparison repair and seven guards; all other frozen fields,
source/tool/header hashes and stock checks remain exact. Stock tools are unchanged.

**Next queue, in order.** Freeze new actual committed-TREE contexts after this
checkpoint before composing; preserve all pending worker packets:

1. C1 R388 Factory: cumulative33,32 old plus Start_Next4B9D70 /114 body. Review
   actual House4E5E30 full1464+8/int-return evidence and the two minimal nonvirtual
   declarations. The provisional earlier void-return experiment is superseded
   only by independently verified evidence, not a global signature rewrite.
2. C2 R636 BuildingType: cumulative68,66 current plus two /272 body, no header
   changes; supersedes R628. Keep the separate Rect/Read_INI misses and experiments
   apart from this strict cost packet.
3. C4 UnitR3: cumulative72,70 current plus two /164 body. Review the two genuine
   nonvirtual declarations/current whole cohort. The complete32-byte timer wrapper
   at704A80 overlaps an accepted RET at704A9F and is held separately; no trimming,
   removing the old leaf or extra credit. Preserve this unresolved original-bound
   connection for later independent treatment.

The previous b8e76d5f checkpoint landed23 /10,425 body through12/370 strict and a
fresh exact12,868-source build, including R305/R339, ParticleR144, BuildingType
R532/R535, InfantryR476 and WaveR55. They are already accepted; do not reaccept
old rebases or count their additions again. Its proof is Owner/PostV8-347a3861.
Earlier V8 is347a3861,261 /60,088 body through50/745 and fresh12,845 sources.
Its three reviewed O1-to-O2/padding exceptions at4B35A0/6010E0/601180 are now fixed
current receipts. All previous original, declaration, strict/retained distinctions
and preserved failed checks remain under their existing Owner/OwnerNext folders.

**Worker controls.** All four workers received the b8e76d5f committed sync notice;
this new checkpoint is committed before its Windows sync/direct notice. Clean
fast-forward only after an explicit committed sync notice. Current direct lanes:
C1 unowned480000-4BFFFF; C2 BuildingTypeClass; C3 WaveClass g3; C4 UnitClass.
Infantry is parked incomplete after a final bounded drawing pass; preserve its
resume notes. Surface, Particle and WOL remain parked incomplete. No Windows
full-build retry, installation, reverse-chat retry or other-chat goal change.

Private source/declaration scopes remain hypotheses, not canonical adoption:
WorkerPrivateScopes-PostV8-v1 covers C1 House call interface, C2 genuine NoInit
extension and C3 Cell58DB50 comparison. InfantryR530PrivateScope-b8e76d5f-v1
covers Tactical6AA510 and scalar-fastcall6A2970. WorkerPrivateScopes2-b8e76d5f-v1
allows C2 the three real Rect consumer source experiments plus genuine Free_Buildup
scalar delete, and C3 real CoordStruct To_Cell413770 by-value/const hypothesis.
The original54-byte body has the hidden-result pointer/RET4 interface; keep its
accepted explicit-output body/path and free Coord_Cell unchanged. Preserve every
required output/current cohort and all frozen packets; no helpers/aliases/pragmas,
output suppression or generic ordinal allowance. C2's no-header cost packet is
independent of its Rect research. The four workers are notified directly.

**Storage.** Five inactive old checks and eight inactive auto full builds are
losslessly archived under build/archived-checks and build/archived-builds, with
per-file restore/hash receipts in Owner/StorageArchive-1d952a23,
Owner/StorageArchive-f5e00e6c, Owner/StorageArchive-b8e76d5f and
Owner/StorageArchive-b8e76d5f-2. No original input
or unique proof/candidate was discarded. FreshManifestStorageResearch-347a3861-v1
remains sealed compiler-free research only; no production schema/tool change or
real-build savings is claimed. Any implementation is a separate reviewed tooling
batch with unchanged acceptance and a fresh exact build.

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
codex3 WaveClass (generation 3; Particle family parked incomplete), codex4 UnitClass (Infantry parked incomplete). WOL generation 1 is parked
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
10. New C1 R388 Factory, C2 R636 BuildingType, C4 UnitR3: actual committed-TREE
   composition and all owner gates; five prospective new/550body, no credit yet.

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

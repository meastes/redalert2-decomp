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

**Current exact checkpoint.** Rect R664, Aircraft R34 (including its whole
compatibility cohort), Unit R49 and Building R690 pass **five plans / 420
strict items**, canonical acceptance and a separate fresh exact executable.
They add **ten regions / 3,095 body bytes + 57 padding**: **12,894 regions,
923,206 C/C++ body bytes / 24.49% of .text**, and 104,473 padding bytes.
The 4,485,392-byte executable has the target SHA256. Proof under
`build/class-work/Owner/Next-deeb4e8a-r2/landing/VERIFIED.json`.
Original scaffold remains explicit; full source recovery and the native port
remain incomplete.

All 410 selected old source paths/bytes, exact optional semantic/switch metadata,
options, symbols and used operands remain unchanged. All 12,474 unselected old
rows remain verbatim, including grouping/reference order. The five current
cohorts become complete new populations in queue order. Actual owner strict
objects and all nonempty output sections are independently replayed; stock and
canonical whole builds pass separately. No new output allowance, alias, mask,
compiler-helper call, trimmed extent or source-quality exception was introduced.
Only two static Aircraft INI declarations augment the actual shared TREE; all
other bytes of its 310-header context, including R449's IDSource/UnknownLoadout
arrangement, survive. The real TREE/BASE/WORKER merge is retained.

Rect42BCD0 is the complete four-int constructor32+0 naturally emitted by the
whole40 WWMouse unit; the existing point constructor453E40 remains its Leaf
source. Aircraft's whole81+107 adds four/1,685+27, including R18's474 once.
Its static class association, names and void-return spelling remain source
hypotheses. The sole existing raw metadata omission, Aircraft4174B0 switch36,
was explicitly inherited from the identical current receipt. No private
partial-Cell experiment was included.

Unit's whole74 adds only6FBC90/688+0:638 code, original8BFF alignment and the
48-byte/twelve-target table. Its raw new-plan switch omission stays absent;
the newly derived canonical receipt contains48. The external frame table is
writable original .data; extern const is a read view. R14's708 bytes were
already landed. Building's whole118 adds four/690+30: forwarders447240/50,
cached bounds450DD0 and visible draw43A200. The mixed Object107 cohort remains
whole. Slot67's int/address view and successor-entry provenance limits
450F00/447260 remain explicit; no new bound/padding exception.

The first actual five-plan stock run passed420 but its whole verification
refused OS no-space; preserve `Owner/Next-deeb4e8a/REFUSED.json` and its captured
objects. R2 repeats all gates after verified lossless archival of inactive
outputs. No failed run earned credit. Composer/actual merge/landing reviews
are under OwnerNext/AfterCollectionR449Framework-v1 and its actual child,
AfterCollectionR449LandingFramework-v2 and their independent root reviews.
Historical worker controls remain distinct from actual fresh owner proof.

**Next queue, in order.** Commit/sync/all-four notices first, freeze the new
committed TREE, preserve all frozen packets and check complete current cohorts:

1. C1 R470 replaces R457 only: whole current20 collection/static plus counter1
   and statistics4A97B0;22 strict, only827+5 new. Two declaration-only additions
   to Convert/Rect, no fields/bodies/virtuals/defaults; typed R449 source and
   include arrangement remain unchanged. Its original free-fastcall owner,
   void-return spelling and blit int/pointer payload stay provisional. Raw
   intake: OwnerNext/LaterIntakes-deeb4e8a-v1/codex1-r470. Independent original,
   shared-declaration and derived-map output review is sealed as
   TypeDetailsR470Review-deeb4e8a-v1. The historical raw population/policy is
   absent/unproved; fresh actual owner strict/all-output/--build gates remain.
2. C2 R698 whole119: only cell-action443BA0/446+2 remains new after R690.
   No headers; all earlier119 outputs include the now-landed four, never
   repeat690 credit. Independent intake BuildingR698Review-deeb4e8a-v1 is
   sealed; actual current whole-unit/strict/full gates remain.
3. C4 R75 supersedes R49/R59: whole75, only AI6FB100/1,924+12 remains new.
   Its target-action688 is now canonical, not pending again. Only two owned
   nonvirtual Unit declarations; full original577-instruction body and real
   coordinate lifetimes. Local frozen delivery and actual strict artifacts
   are captured under LaterIntakes-deeb4e8a-v1/codex4-r75. UnitR75Review-
   deeb4e8a-v1 independently verifies the original body, two declarations and
   all75 strict extents/all211 emitted sections. Historical literal external
   inventory/gap files are absent; fresh actual full owner gates remain.
   R76/R89 reader extras and object-action misses are excluded.
4. C3 R60 reports196 strict items; obtain/freeze its exact latest cumulative
   packet and post-R34 increments before composition. R34's1,685 bytes are
   now canonical. The AI99.55 diagnostic remains a miss until an exact full
   delivery proves otherwise. Preserve approved private Cell-view scope.
5. C2 R725 replaces R698/R690 in full and must land ALONE: radial4519D0 adds
   517+11 beyond R698 and migrates existing callback451BE0 into its naturally
   emitted class context. The old callback's1+15 extent/path/optional absence
   and empty operands stay fixed; its selector/source/seed quality transition
   requires explicit independent review, zero new callback credit, and proof
   for all25 remaining seed-population130 members. Frozen raw packet is under
   LaterIntakes-deeb4e8a-v1/codex2-r725. No automatic migration/alias/exception.

**Previous checkpoints.** deeb4e8a landed R449 alone,20 strict/three new422+26,
12,884/920,111/104,416; proof Owner/Collection-5a4e2a2f-r449. Its Swizzle void
return remains provisional (original leaves Count in EAX; caller-result use
unreviewed), Find association/name remain hypotheses, and Add4A6940 retains
its aligned unreferenced-entry hypothesis/full193+15 extent. External House's
44-byte view/binding stays unchanged. Preserve failed R404 missing-template
proof and R448 diagnostic; R449 repaired include order without policy changes.
5a4e2a2f landed FactoryR388/BuildingTypeR636/UnitR14, six/1,094+58,12,881;
ea4ad3c0 Fogged/Wave seven/1,795,12,875. Older bounds/ABI/output/failure records
remain under existing Owner/OwnerNext proofs; manifests and git are the ledger.

**Worker controls.** Commit/sync/all-four direct-notice receipts live beside
the current VERIFIED.json. Clean fast-forward only after a verified sync
notice. Direct lanes: C1 unowned480000-4BFFFF; C2 BuildingClass generation1;
C3 AircraftClass generation1; C4 UnitClass. Wave, BuildingType, Infantry,
Surface, Particle and WOL remain parked incomplete. Preserve best-score misses
and evidence; no class/full-goal completion is claimed. Timer704A80's full32
still overlaps accepted RET704A9F: no trim/removal/credit. Anim by-value remains
unproved/out of scope.

Private scopes remain separate from frozen packets. WorkerPrivateScopes3-
5a4e2a2f-v1 allows C3 six exact canonical Cell declarations in its private
partial view, with no Kind/Size inline bodies, construction or global ABI
change. WorkerPrivateScopes4-5a4e2a2f-v1 allows C1's statistics caller plus only
the Convert selector and real Rect point-constructor declarations. Earlier
PostV8/InfantryR530/Scopes2 holds remain; no private scope itself earns credit
or waives complete owner gates. C4's blocked coordination publication is not
needed for intake: read its local frozen files and communicate directly.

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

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

**Current exact checkpoint.** The effective V8 held selection has passed all
**50 plans / 745 strict items**, canonical acceptance and a fresh exact
**12,845-source** executable. It adds **261 regions / 60,088 body bytes**:
**906,375 C/C++ body bytes / 24.04% of .text**. Receipt under `build/class-work/`:
`Owner/V9-f5e00e6c/landing/VERIFIED.json`. The actual fresh-build/reference.exe
is 4,485,392 bytes with the target SHA256. Original scaffold remains explicit;
this is not full source recovery or playability evidence.

Every old path, exact semantic-name presence/value, body and switch extent is
preserved. Only the reviewed O1-to-O2 exceptions at 004B35A0/006010E0/00601180
and original padding refinements at 35A0 (+3), 6010E0 (+9), 601180 (+12) apply.
All three bodies are unchanged and earn no body credit. The latter two were
caught by the postaccept invariant audit and independently reviewed in
`OwnerNext/DialogPaddingReview-f5e00e6c-v1/` before the canonical full build;
`Owner/V9-f5e00e6c/dialog-padding-owner-decision.json` pins the exact receipts.
Current Unit is one 70-member cohort; its 232-byte AnimationStage compatibility
edit also earns zero body credit. RGB's specific constructor 63CC80 + Adjust 63CF20
pair is separate from the other old population 1002 units. Ego8 and Palette20
include their accepted statics. FoggedR210 remains excluded.

The immutable raw selection is `OwnerNext/frozen-1aa9a637-v8/`. Actual-Facing
composition and independent review are in
`OwnerNext/V9Prep-v1/actual-f5e00e6c-normal-v1/` and
`actual-f5e00e6c-review-v1/`. Current TREE/BASE/WORKER and both landed bool maps
were used. Facing's real extraction conflict was resolved only by extracting
the current bool declaration block; bool214, Techno8 and all other TREE bytes
were preserved. The FrameRateControl receiver was extracted verbatim, the bad
global Infantry Building include removed, and the genuine first-unit Building
include retained. Five Coop drafts use the current evidenced field identifiers.
R382's 80 added semantic fields were removed only where canonical keys were
absent, distinct from 30 historical R43/R115 normalizations. Factory bindings
remain scoped to their independently evidenced original targets.

Earlier failed gates are preserved in `Owner/V8-1d952a23/` (48/50 strict plus
header/initializer failures) and `Owner/V8Repair2-1d952a23/` (50/745 strict,
stale Facing return mangling). They were not acceptance. The isolated Facing
batch fixed that declaration before the successful actual-HEAD composition.
`Owner/V9-f5e00e6c-order-review/` independently verifies the private landing
wrapper's sole ordering repair for 13 complete diagnostic annotation records;
stock tools and every substantive frozen comparison are unchanged.

**Next effective queue.** Inputs are frozen in `OwnerNext/PostV8QueueSurvey-v1/`
and its separate `PostV8QueueSurvey-WaveR45Addendum-v1/unified-queue-inputs.json`.
The six packets now have 12 raw plans / 370 items, projecting **23 new regions /
10,425 body bytes** after V8. WaveR55 supersedes the survey's R45 slot in full;
The old 12/369/22-new survey remains immutable; capture the R55 delta separately.
This is an input inventory, not a prepared plan or acceptance. Re-read the actual committed catalog/current cohorts before merging.

1. C1 R305 DirectDraw: raw9, seven new /1,198 body after V8. Replaces
   R233/R222/R218/R204 in full. Retain current Clipper slots/SetHWnd; raw header
   omits them. Only the used caps/Enum/GetCaps/Restore+4C/VerticalBlank+58 are
   selected; broader R299 interface experiments are separate. The existing
   callback adds real vector destructor/accessor macros, requiring fresh complete
   output accounting without new helper bindings.
2. C1 R339 EMPulse: raw25, one new 981-byte Apply plus all 24 old members. Merge
   only Rules AnimTypeClass pointer1438, retaining current bool1498 and all other
   fields. All24 old sources/metadata are unchanged.
3. C3 R144 particles/math: seven raw plans / 135, five new 297 body after V8.
   Supersedes old particle packets in full, including R116. Use the complete
   Matrix34 unit with ordinary by-value181-byte inverse and real copy constructor.
   Three Vector3 members total91 and Coord setter25 complete the increment.
   Retain current INI CRC/List/Index constructor macros and RGB guard/Difference;
   raw overlays would remove them. Rediscover the current RGB2 cohort.
4. C2 R532/R535 BuildingType: raw66, four new 4,978 body. Replaces
   R525/R516/R500 in full. Carry Point2D animation Offset (same0x44 layout) plus
   pointer fields DoorAnimData11C0/SpecialZOverlayData11C4. Preserve the five actual
   canonical selectors. The 1,943-byte image loader preserves roof fallback
   flag11A4 and the existing external default-string identity.
5. C4 R476 Infantry: raw98, one new763-byte placement. Replaces R382 in full.
   Preserve current Facing/FrameRate extractions, bool214/1498, Techno8 and the
   first-unit Building include. R476 already preserves 83 old semantic absences
   and four values; do not apply R382's obsolete 80-field normalization. Its
   existing 00509860 specialization extraction has one consumer at the same unit
   position. Unit compatibility should already be current; rediscover any actual
   affected cohort instead of reusing an old companion.
6. C3 WaveR55: raw37, five new 2,208 body, superseding R45/R36. Adds the new
   392-byte Damage_Cell after the four reviewed R45 members. Includes complete
   810- and 548-byte constructors, not the truncated 190/176 inventory fragments or
   stale 807 note. Own wave.hpp proposes real embedded geometry objects,
   TargetObject98/OwnerTechno19C and PixelOffsets13. R55 also carries the four
   privately allowed damage dependencies; actual shared declaration/delta review
   remains required. The carried R45 independent review is sealed
   in `OwnerNext/WaveR45Review-Final-v1/`; fresh actual current-unit and all owner gates remain.
   Its optional physical-storage diagnostic refused the BSS raw-pointer model;
   that refusal is preserved separately from passed semantic/output accounting.
   No new output allowance or production tool change is approved.

Independent new originals/declarations: `FollowonOriginalReview-f5e00e6c-v1/`
(R305 two new bodies, EMPulse and image loader; Rules1438 and BuildingType fields),
`DirectDrawR305DeclarationReview-v1/` (two new COM slots). Existing bounded reviews:
`ParticlesR144Review-v1/`, `ParticlesR144RetainedAddendum-v1/`,
`BuildingTypeR525Review-v1/`, `InfantryR476Review-v1/` and its ContextAddendum.
Keep object identities explicit: R144 strict Matrix object is absent; distinct
R142 retained object has the same aggregate and independently replayed34 outputs
under reconstructed refs. R525 has a distinct R523 retained object; its unbound
48-byte iterator is stock-kept-elsewhere, with separate40AED0 equality and no new
binding/credit. R476 has no published COFF. Fresh owner strict/full and actual
canonical exact builds are mandatory for all selected proposals.

**Fogged is separate later work.** `FoggedUnitReview-v1/`, `FoggedCtorProof-v1/`,
`FoggedFutureReview-v1/`, `FoggedOwnerDecision-v1.json` and
`FoggedDeclarationOwnerReview-v1.json` preserve reviewed original evidence.
Prospective25-member unit has19 old plus6 new793body. Only FF60 may change
O1-to-O2/padding0-to9/full39-to48; its39-byte body earns no new credit. Keep all19
old receipts. Genuine future Load/const Compute_CRC overrides need their own
manglings; keep true purecall4B8960/baseCRC4101B0 and existing Save. The old
50-output diagnostic model lacked these overrides and must not be reused.
Default construction zeroes real members; memberwise copy construction does not
copy padding, while implicit assignment copies four DWORDs including padding.
Fresh truthful header/consumers/selectors/all-output and all owner gates remain.

**Worker controls and evidence.** All four workers received the committed Facing
checkpoint f5e00e6c and may fast-forward only after a new committed sync notice.
Current lanes: C1 unowned480000-4BFFFF; C2 BuildingTypeClass; C3 WaveClass g3;
C4 InfantryClass. Surface, Particle and WOL are parked incomplete, with misses
resumable. C1 may privately explore only previously evidenced DirectDraw slots
and caps fields, Wol slot7, Cell475840 and HWND-first fastcall video hypothesis.
R305 excludes broader experiments. C2's R479 assembly-span comparison is provenance
research only; 775980/4861C0/487080 remain unclassified, with no exclusion or C/C++
credit. R416 is Windows population/config transport proof only; its later full
check failed for missing assembler. Do not install or retry Windows full builds;
the Mac supplies the whole-file gate. Reverse direct-chat retry is not requested.

C1 R329 private timer experiment is allowed after independent original453EB0 and
caller review in `TimerR329OwnerReview-v1/`: existing real
CDTimerClass<FrameTimerClass>::Value() const, caller-scoped declaration only,
generic algorithm/layout unchanged, whole Factory output required before any
proposal. No canonical shared API or credit. C3's four R37 private damage
hypotheses are allowed after `WaveDamageR37OwnerReview-v1/`: real CellClass475FE0,
MapClass562F50, Rules int140C and coordinate Cell47E2B0 only. Return/const/source
identities remain explicit hypotheses; existing bodies/layouts stay fixed and
future full/light Map declarations must agree. Keep these experiments separate
from frozen R45. Older Particle Cell/Coord/Tactical receiver permissions remain
in their reviewed packets; no global body renames or fabricated owners.

The first Facing checker passed 33 strict plans then failed copying reports with
Errno28; no whole-build result was retained or claimed. Successful retry:
`Owner/FacingBool-1d952a23-r2/`, canonical receipt in the original FacingBool
landing directory. Five inactive old checks were losslessly archived under
`build/archived-checks/`, restore/hash receipts `Owner/StorageArchive-1d952a23/`.
Two inactive auto full builds were similarly archived under
`build/archived-builds/`, receipts `Owner/StorageArchive-f5e00e6c/`. Every file hash
was verified before removing only redundant uncompressed generated copies.
Current proofs/candidates and original inputs remain. Unused orphan population 80
was removed from active configs only after proving no catalog membership;
`Owner/ConfigOrphan80-1d952a23/` retains backups and exact splice review.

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
7. Effective V8 held packets: complete at50/745 and fresh exact12,845-source
   executable,261 new/60,088body; current checkpoint above. Do not reaccept them.
8. Latest six cumulative follow-ons (R55 replaces R45), then separate Fogged: actual committed
   TREE preparation and all owner gates; no follow-on credit yet.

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

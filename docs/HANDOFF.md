# Handoff — patched-baseline preparation; milestone 19 retained

October 14, 2026. Ivalice / Apple Silicon macOS.
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Milestone 19 is committed as **2d50586 — Recover ordinary Terrain lifecycle and layer registration**;
milestone 18 as **aa0b5a3 — Recover ordinary Terrain occupation and cell membership**.
This checkpoint prepares the user's preferred patched baseline. The full native-game goal remains active
and incomplete; continue with bounded verified milestones, base RA2 before YR.

Read [LIFECYCLE.md](LIFECYCLE.md), [OCCUPATION.md](OCCUPATION.md),
[PROPS.md](PROPS.md), [TREE_TYPES.md](TREE_TYPES.md), [SCENERY.md](SCENERY.md),
[REFERENCES.md](REFERENCES.md) and the earlier recovery notes listed in AGENTS.md.

## Current baseline transition

The user supplied `private/patches/RA21006EN.EXE` and
`YURI-1001-ENGLISH.EXE` and prefers RA2 1.006, then YR 1.001 as future recovery
baselines. [PATCH_BASELINE.md](PATCH_BASELINE.md) records full package/engine/
payload hashes and acceptance. Both packages passed read-only inspection; they
are RTPatch 5.20 delta wrappers, not standalone game executables. No patch has
been applied by this Mac task, and no pristine resulting game executable/profile
has been established. Existing runtime/data and all milestone evidence retain
the exact disc hash below. Do not extend disc-address recovery while this transition
is unresolved or silently transfer addresses/results to a patched label.

`tools/inspect_patch.py` uses existing research pefile; `tests/test_patch_inspection.py`
passes three synthetic identity/output guard tests. `./test.command` also passes
the existing synthetic/import/preparation suites. Private reports are
`private/patch-inspection/{ra2-1006,yr-1001}.json`. No gameplay or dependency changed.

The user started **Red Alert 2 Windows** on mike-gaming and explicitly authorized
diagnostics and isolated-copy experiments. [WINDOWS_TESTING.md](WINDOWS_TESTING.md)
records task/host identifiers and reported hashes. The user believes official and
no-CD modifications are present, so installed/backup stock identities are unknown.
Its first user-initiated turn wrote an executable CSV inside `D:\Games\RA2`;
preserve it. Our follow-ups keep further source access read-only and all research
outside the installation. Read task results rather than requiring cross-task replies.
The Windows task verified a 354-file copy and successfully launched copied
`RA2MD.exe` / `gamemd.exe`; the user confirmed it worked. Final checks reported
zero source hash changes and zero new source files. No compatibility/official
patch was applied; startup success does not establish the prior failure's cause.
Base RA2 startup and clean patched identity remain unresolved. Allied media is
confirmed at F:; engine/launcher/cabinet and both expanded archives match the Mac
imports. A fresh copy using the exact original backup launcher with installed
engine e6418111... reached "Access Denied"; no engine was in its recorded process
snapshot. The user supplied "Please login with admin privileges and try again"
and authorized an admin retry. That retry exited 1 with matching Secdrv
driver-block events; final checks reported zero changed hashes/new files across
354 source files and preserved the working YR copy. This is a pre-render startup
blocker, not a renderer failure.
Clean inputs were separately prepared from F: in private Windows research storage.
WINDOWS_TESTING.md records full identities/provenance; local summary is
`private/patch-inspection/windows-base-ra2.json`. Safe copy-only patch destination
and registry effects still need verification before applying the official delta.
The user now explicitly directs existing supplied no-CD versions for Windows
research. That direction supersedes protected-launcher/media/admin experiments;
the Windows task has been instructed to establish a base-RA2 launch in fresh
research storage using existing local files. Its earlier direct engine exit-0
probe remains unresolved. Retrieve results without requiring a return message.
No new bypass/download or driver/security change is part of this work. Record
modified executable hashes and relevant differences separately from pristine
patch output and routine evidence. The native runtime already uses local supplied
files without mounted-media authentication, SafeDisc or the Windows launcher;
those distribution mechanisms are outside reconstruction scope.
The missing base launcher and divergent registry install paths are findings,
not a diagnosis of the user's earlier YR failure.
Our `tools/windows_diagnostics.ps1` passed syntax, all three requested output
guards and six independent core hash checks under PowerShell 7.6.5 on mike-gaming.
The Windows canonical source matches the Mac SHA-256 exactly; no source fix was
needed. Its 167-file inventory had no unstable files and made no game launches.
Windows evidence paths/hashes and the successful YR launch command are in
WINDOWS_TESTING.md; local summary is `private/patch-inspection/windows-validation.json`.
This tests research tooling and user-observed YR startup, not the native Windows game.

## What works and what is supplied

All **565 supported scenery actors / 30 types** now pass through the recovered
ground Unlimbo/Mark/layer-registration sequence. Their occupation, **4,520 neighbor
contributions**, projected screen coordinates and stable sorted registrations are
prepared. The renderer reads registration order and projected coordinates. Native
checks remove and restore every actor, occupation, neighbor and layer state.

Preserve the second type-ground query, Limbo counter/bit-0x40 changes before rejection,
six projection stores, signed wrapped X+Y ties, getter/write order, capacity-tail
copying, growth gates/failure and known-versus-stale removal. Complete lifecycle
and layer routines execute in the exact-original suite; LIFECYCLE.md lists services.

Native construction/IDs/map storage, active/healthy/empty-resource fields and initial
vector storage remain supplied. `prepareStaticScenery` supplies recovered projection
through a callback to SDL-free simulation. Existing map placements use an explicit
loading=1 host policy, then return to loading=0. Complete Cell placement permission,
logic/redraw/global-cleanup effects, original heap ownership and map loading are
unrecovered. Veinhole metadata branches are tested in isolation; runtime retains
ordinary nonanimated/non-water/1x1/no-veinhole and ground-only guards.

The renderer still rebuilds an immutable terrain/scenery layer; tank drawing follows
it through the previous host composition policy. Original global draw/update traversal,
mixed actor ordering, visibility and dynamic invalidation remain open. No removal UI
was added. All original locations retain **conservative route exclusions**; occupation
and lifecycle do not establish original locomotor clearance/pathfinding. The eight
alternate TIBTRE01/02 placements remain omitted. SHP formats 0/2 fail; presentation
remains temperate only. Full-frame parity and Windows/Linux support remain unclaimed.
Windows diagnostics and user-observed YR startup are recorded above. Native
Windows builds and gameplay/frame integration measurements remain unverified.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./run.command --light-demo
./test.command --data-dir "$PWD/private/game"
build/native/ra2-inspect private/game
build/tools-env/bin/python tests/compare_lifecycle.py --exe private/disc-allied/game.exe
# After README's headless sanitizer build:
build/tools-env/bin/python tests/compare_lifecycle.py \
  --exe private/disc-allied/game.exe --native build/sanitize/lifecycle-vectors \
  --expectations private/placement/expected.json --report private/lifecycle-sanitize-report.json
python3 tools/audit_source.py
```

README retains the earlier owned-data/oracle/sanitizer commands. Original instructions
execute only in research-only Unicorn tests using the authorized Mac JIT context;
SDL tests use the Mac window server. Supplied files and hash-checked prepared data
exist locally. Fresh checkouts require legitimate files and README import/preparation.
No dependency or executable table was added. Development binaries still link Homebrew
libraries and are not self-contained app bundles.

P cycles props; T all scenery; H returns to the Rhino. Left-click selects;
right-click routes; Ctrl-right-click appends; Shift-right-click or A/D aims; Q/E
turns; S finishes the committed track at capped speed; R resets; arrows/wheel pan
and zoom; [ / ] changes speed; C cycles colors; L toggles the source; Space pauses;
Escape quits. Controls and direct routing remain host policies.

## Verification completed

- **3,868 new original/native results**: 1,860 layer vectors, 559 complete type-ground
  adjustments and 1,449 lifecycle vectors. The latter execute **4,580 root calls**,
  including every stock type/placement and a **1,695-call** all-565-actor sequence
  over all 13,515 map cells. Final actors/cells/layers, complete capacity tails and
  ordered writes/services match. Actor/type/cell/table/scenario/tactical/input/
  buffer arenas, freed-buffer canaries, caller stack/ESP and callee-saved registers
  are audited. Actual Mark/Map/Cell/type/ground-layer/relative-height/projection/
  resize/search routines execute unchanged. Explicit height, permission, visibility,
  redraw/logic/cleanup, CRT and allocator services bound the claim. No instruction
  bytes are patched. LIFECYCLE.md distinguishes trace scope from internal services.
- **228 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  **19 owned light/cache CLI** and **81 owned scenery/profile/export checks** pass.
  New native integration checks every occupation/neighbor/layer/projection state and
  remove/restore. Existing clipping, raw props, reversible lighting, voxel cache and
  conservative clearance pass. Cliff fixture remains **678/1,033** tank pixels at
  (51,72), elevation 4.
- Retained **13,472 occupation**, **808 prop**, **420 scenery** and **1,128 tree-type**
  exact-original expectations replay on current native and ASan/UBSan runners.
  These are identity-checked cached expectations, not fresh original-game runs.
- **ASan/UBSan** synthetic/owned rendering and all 3,868 new lifecycle results pass
  without diagnostics. Both **170-frame SDL regressions**, with/without demo light,
  pass. These demonstrate native integration, not original input/timing/frame parity.
- Source audit, Python syntax, local Markdown links, arm64 identity, report/current
  source/input/native hashes and diff checks pass. Research and proprietary data
  remain ignored. This milestone suite claims no original-game FPS or Windows
  gameplay/frame measurement; the later startup-only observation is separate.

Earlier unchanged subsystem evidence remains in its notes: 125,073 movement/
facing/timing/curve cases; 8,568 presentation cases / 312,208 values; 128 poses,
192 indexed raster buffers, 424 composition, 9,812 shadow/color, 2,600 staging,
17,510 map-light, 2,574 static-light, 3,257 unit-light, 4,730 lit-cache and 2,203
shadow-key behavior cases. Those unrelated suites were not rerun for this change.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
Reports: `private/lifecycle-report.json`, `private/lifecycle-sanitize-report.json`,
and current occupation/props/scenery/terrain-types `*-native-m19-report.json` /
`*-sanitize-m19-report.json`. Expectations, exports and disassembly stay under
`private/placement/`, `private/occupation/`, `private/props/`, `private/terrain/`
and `private/terrain-types/`. User-owned inputs remain read-only.

## Next work

**Next bounded slice: ordinary ground-layer sorting/draw traversal and Terrain draw
eligibility, after patched-baseline materialization and verification.** Consult pinned Object/Display declarations as naming leads, locate
actual base traversal and guards, then verify ordered actor visits, redraw/visibility
state transitions, ties and skipped actors. Recover this boundary before mixing the
moving Rhino into scenery scheduling or claiming dynamic invalidation. LIFECYCLE.md
specifies future Windows measurements for map loading, lifecycle and traversal;
none exists yet.

Alternate/animated terrain, damage/burning, overlays, general SHP flags, construction,
full actor/update scheduling, house creation/fog, animated/nonflat poses, original
pathfinding/clearance, combat, economy, AI, campaigns, multiplayer, audio, original
saves and Yuri's Revenge remain later work. This checkpoint does not complete the
game. Existing OpenRA SHP format attribution is retained. No unlicensed headers,
generated/lifted/copied original code, private research or proprietary assets are
tracked or shipped. Source discs/install and outpost2-native are untouched. No
Xcode/global tool changes, publication or public release occurred. The new Windows
research task does not change the tested native-platform claim.

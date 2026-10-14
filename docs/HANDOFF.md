# Handoff — milestone 18: ordinary Terrain occupation and membership

October 14, 2026. Ivalice / Apple Silicon macOS.
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Milestone 17 is committed as **2158db0 — Recover ordinary static props and raw SHP drawing**.
This checkpoint verifies milestone 18. The full native-game goal remains active
and incomplete; continue in bounded verified milestones, base RA2 before YR.

Read [OCCUPATION.md](OCCUPATION.md), [PROPS.md](PROPS.md),
[TREE_TYPES.md](TREE_TYPES.md), [SCENERY.md](SCENERY.md),
[SHADOW_KEYS.md](SHADOW_KEYS.md), [VOXEL_CACHE.md](VOXEL_CACHE.md),
[UNIT_LIGHTING.md](UNIT_LIGHTING.md), [STATIC_LIGHT.md](STATIC_LIGHT.md),
[MAP_LIGHTING.md](MAP_LIGHTING.md), [STAGING.md](STAGING.md),
[SHADOW_COLOR.md](SHADOW_COLOR.md), [COMPOSITION.md](COMPOSITION.md),
[RASTER.md](RASTER.md), [PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The arm64 prototype loads original mp03t4.map terrain, **565 ordinary scenery
placements across 30 map types**, and one Rhino. Scenery includes 531 trees and
34 props. Selection, independent body/turret turning, straight/curved movement,
queued waypoints, changed orders, skirmish pacing, remapping, voxel staging/shadows,
original lit/shadow keys and successful cache reuse, cell/house lighting and one
INGALITE remain working. Simulation is SDL-free. Runtime executes no original
instructions; hash-checked GAME.EXE reads remain **track data only**.

All 565 supported scenery placements now have prepared SDL-free member and cell
states. Recovered ordinary Terrain/Object Mark mode 1 installs membership and
occupation. Removal/restoration, duplicate Mark rejection and conservative route
clearance are checked in owned-data integration. `ra2-inspect` reports 565 members
and 565 marked cells. Original masks differ by stock type and theater; insertion
and removal preserve ordered stores and high flag bytes. Removal has no reference
counts. The unusual head-next insertion guard and absent-member unmark remain
intentional. OCCUPATION.md documents the exact original decisions and services.

Healthy ground 1x1 placement, native IDs/storage, INI/foundation assignment,
visibility/redraw service effects and construction/Unlimbo remain host boundaries.
Rendering still uses immutable scenery and static-layer rebuild/order adapters.
All original object locations retain **conservative route exclusions**; verified
occupation does not establish original locomotor clearance or pathfinding.
The eight alternate/animated TIBTRE01/02 placements remain omitted. Ordinary scenery
keeps its healthy/nonanimated/two-frame/Theater=yes/Foundation=1x1 guards; unsupported
profiles and SHP formats 0/2 fail. Presentation remains temperate only.
Full lifecycle/scheduling, fog/house ownership, shared compressed pool/failure/
eviction and whole-frame parity remain open. Windows mike-gaming setup/testing
remains deferred. Only Apple Silicon macOS tested.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./run.command --light-demo
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_occupation.py --exe private/disc-allied/game.exe
# After README's headless sanitizer build:
build/tools-env/bin/python tests/compare_occupation.py \
  --exe private/disc-allied/game.exe --native build/sanitize/occupation-vectors \
  --expectations private/occupation/expected.json --report private/occupation-sanitize-report.json
python3 tools/audit_source.py
```

README retains every earlier oracle, owned-data and sanitizer command. Original
instructions execute only in research-only Unicorn tests, requiring the authorized
Mac host/JIT context. SDL tests require the Mac window server. Supplied files and
prepared hash-checked data exist locally. Fresh checkouts require legitimate files
and README import/preparation. No dependency or executable table was added.
Development binaries link Homebrew libraries and are not self-contained bundles.

**P** cycles map props; **T** all ordinary scenery; **H** returns to the Rhino.
Left-click selects; right-click routes; Ctrl-right-click appends; Shift-right-click
or A/D aims; Q/E turns; S finishes the committed track at capped speed; R resets;
arrows/wheel pan/zoom; [ / ] changes speed; C cycles colors; L toggles the source;
Space pauses; Escape quits. These controls and direct routing remain host policies.
Occupation is inspectable/testable state; no scenery removal UI was added.

## Verification completed

- **13,472 new original/native results**: 8,192 exhaustive low masks/flag bytes;
  722 signed coordinate/word-wrap cases; 512 seeded high masks/theaters; 1,536
  complete raw Cell list operations; 576 complete Mark modes/state-byte cases;
  192 complete multi-member Map/Mark operations; 612 supplied stock type-mask
  inputs; insertion and removal for all 565 map placements. Complete ordinary
  Terrain/Object/Map/Cell routines, coordinates, type/foundation/height predicates
  and startup foundation initialization execute unchanged. Final states and ordered
  events/writes match; write sizes/addresses, arena canaries, caller stack/ESP and
  callee-saved registers are audited. Foundation pointer, map lookup, flat/world
  height, no attached animation, visibility, redraw queue/cell effects and successful
  atexit registration are fixtures. No instruction bytes are patched.
- **223 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  **19 owned light/cache CLI** and **81 owned scenery/profile/export checks** pass.
  Owned rendering checks all ordinary types/raw signs and retains the cliff fixture
  at **678/1,033** tank pixels at (51,72), elevation 4. New integration checks
  remove/restore all 565 member states and retain conservative exclusions.
- Retained **808 prop**, **420 scenery** and **1,128 tree-type** original expectations
  replay through current native and ASan/UBSan runners. These are cached exact-original
  expectations, not fresh original-game observations.
- **ASan/UBSan** synthetic/owned rendering and all 13,472 new occupation results
  pass without diagnostics. Both **170-frame SDL regressions**, with/without demo
  light, pass. These demonstrate native integration, not original input/timing parity.
- Source audit, Python syntax, local Markdown links, arm64 identity and diff checks
  pass. Original instruction/data/research material remains ignored.

Earlier unchanged milestone evidence is retained in subsystem notes: 125,073
movement/facing/timing/curve cases; 8,568 presentation cases / 312,208 values;
128 poses, 192 indexed raster buffers, 424 composition cases; 9,812 shadow/color,
2,600 staging behavior cases, 17,510 map-light, 2,574 static-light, 3,257 unit-light,
4,730 lit-cache and 2,203 shadow-key behavior cases. Those unrelated suites were
not rerun for this occupation-only change. No fresh original FPS or Windows
observation is claimed. Screenshots do not establish original parity.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
Reports: private/occupation-report.json and private/occupation-sanitize-report.json,
plus current native/sanitizer prop/scenery/tree-type reports. Expectations, owned
exports and disassembly stay under private/occupation/, private/props/,
private/terrain/ and private/terrain-types/. User-owned inputs remain read-only.

## Next work

**Next bounded slice: ordinary Terrain placement/Unlimbo and static-layer registration
and removal.** Consult pinned Object/Terrain/Layer declarations as hypotheses,
locate actual base routines and verify field transitions, registration order and
failure/duplicate decisions. Connect recovered membership to placement/lifecycle
before replacing static-layer scheduling or conservative clearance. OCCUPATION.md
specifies a future Windows debugger measurement for overlapping member lists/bits
and separate Drive clearance; no such observation exists yet.

Alternate/animated terrain, damage/burning, overlays, general SHP flags, actor
ordering/prechecks/lifecycle, house creation, fog, lighting, animated/nonflat poses,
pathfinding, combat, economy, AI, campaigns, multiplayer, audio, original saves
and Yuri's Revenge remain later work. This checkpoint does not complete the game.
The SHP reader remains the attributed OpenRA GPL adaptation. No header/generated/
copied original code, proprietary content or private research is tracked or shipped.
Source discs/install and outpost2-native are untouched. No Xcode/global tool changes,
Windows setup, publication or public release occurred.

# Handoff — milestone 17: ordinary props and raw SHP drawing

October 14, 2026. Ivalice / Apple Silicon macOS.
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Milestone 16 is committed as **8310640 — Recover stock static tree types and image reload decisions**.
This checkpoint verifies milestone 17. The full native-game goal remains active
and incomplete; continue in bounded verified milestones, base RA2 before YR.

Read [PROPS.md](PROPS.md), [TREE_TYPES.md](TREE_TYPES.md), [SCENERY.md](SCENERY.md),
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
34 props (headstones, signs, traffic lights and a pole). Selection, independent
body/turret turning, straight/curved movement, queued waypoints, changed orders
and recovered skirmish pacing remain active. Player ramps, voxel staging/shadows,
original lit/shadow keys and successful wrapper reuse, ordinary cell/house lighting
and one INGALITE remain working. Simulation is SDL-free. Runtime executes no
original instructions; hash-checked GAME.EXE reads remain **track data only**.

All **23 supplied ordinary prop images** are verified through original healthy
Terrain and SHP draws. SIGN03..06 use raw format-1 bodies and RLE format-3 shadows;
the remaining props use format 3. Native retains the source frame format because
raw body gradient phase uses clipped height, while compressed drawing retains
original crop height under bottom clipping. Both use nonzero-source transparency,
strict signed depth less-than and depth writes; shadows decrement depth per row
and halve RGB565 with mask 0x7BEF. PROPS.md records formulas, raw blitter identities,
original addresses and complete fixture boundaries. Traffic lights are static in
these owned rules; do not invent animation from frame count.

The eight TIBTRE01/02 map placements remain alternate/animated terrain and omitted.
Other actors/overlays are not presented. Missing BOXES, temperate ICE, VEINTREE
and SPKR01 images were not replaced. Guarded ordinary scenery requires healthy,
nonanimated, two-frame stock profiles, Theater=yes and Foundation=1x1; unsupported
flags, map type overrides, images, frames and formats fail. Formats 0/2 remain
refused. Presentation is temperate only; verified Snow/Urban filename selection
from milestone 16 is not a tested rendering claim.

Static-layer scheduling/order/storage/rebuilds, map elevation placement, fully
visible alpha 127, native registry/healthy actor state and camera controls remain
host adapters. All original object locations retain conservative route exclusions;
original occupation and pathfinding are unrecovered. House/source lifecycle,
shared/compressed pool/failure/eviction and whole-frame parity remain open.
Windows mike-gaming setup/testing remains deferred. Only Apple Silicon macOS tested.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./run.command --light-demo
./test.command --data-dir "$PWD/private/game"
build/native/presentation-check private/game build/props
build/tools-env/bin/python tests/compare_props.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_scenery.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_terrain_types.py --exe private/disc-allied/game.exe
# After README's headless sanitizer build:
build/tools-env/bin/python tests/compare_props.py \
  --exe private/disc-allied/game.exe --native build/sanitize/scenery-vectors \
  --expectations private/props/expected.json --report private/props-sanitize-report.json
build/tools-env/bin/python tests/compare_scenery.py \
  --exe private/disc-allied/game.exe --native build/sanitize/scenery-vectors \
  --expectations private/terrain/expected.json --report private/scenery-sanitize-report.json
build/tools-env/bin/python tests/compare_terrain_types.py \
  --exe private/disc-allied/game.exe --native build/sanitize/scenery-vectors \
  --expectations private/terrain-types/expected.json --report private/terrain-types-sanitize-report.json
python3 tools/audit_source.py
```

README contains retained oracle and sanitizer commands. Original instruction
execution is research-only; Unicorn requires an authorized Mac host/JIT context.
Owned files and the three prepared hash-checked data files exist locally; no new
dependency or executable table was added. Fresh checkouts require legitimate
supplied files and README import/preparation. Development binaries dynamically
link Homebrew libraries and are not self-contained bundles.

**P** cycles map props; **T** all ordinary scenery; **H** returns to the Rhino.
Left-click selects; right-click routes; Ctrl-right-click appends; Shift-right-click
or A/D aims; Q/E turns; S finishes the committed track at capped speed; R resets;
arrows/wheel pan/zoom; [ / ] changes speed; C cycles colors; L toggles the source;
Space pauses; Escape quits. Controls, zoom and direct routing are host policies.

## Verification completed

- **808 new original/native results**: 184 complete healthy Terrain calls through
  both actual body/shadow draws for all 23 props; 368 owned frame draws with actual
  original 27/53-row converters; 256 synthetic raw body/shadow complete surfaces.
  Full little-endian RGB565/depth hashes match. Raw selection identities are asserted.
  Original coordinate/height getters, Terrain, SHP, BSurface clipping/traversal,
  raw/RLE spans and converter construction execute unchanged. Primitive planes,
  healthy map/image/actor fields, successful heap and warm alpha registry are
  fixtures. Full actor arena/caller-stack/ordered-write audits, original file
  loader/resource ownership, actor order/occupation/lifecycle and whole-frame
  parity are excluded. No instruction bytes are patched.
- **420 retained scenery** and **1,128 retained tree-type** original expectations
  replay through current native and ASan/UBSan runners. Tree reload tests retain
  ordered free/load events, pointer/ownership writes and arena-canary assertions.
  Reports pin all relevant identities; expectations themselves are pinned on replay.
- Current native replay also passes retained **9,812 shadow/color**, **2,600 staging
  behavior cases plus three resets**, **17,510 map-light**, **2,574 static-light**,
  **3,257 unit-light**, **4,730 lit-cache behavior cases plus 13 resets** and
  **2,203 shadow-key behavior cases plus one reset**. These are cached exact-original
  expectations, not fresh original-game observations.
- **204 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  **19 owned light/cache CLI checks** and **81 owned scenery/profile/export checks**
  pass. Temporary maps load every supplied prop and reject unsupported profiles,
  including raw signs absent from the default map. Owned rendering isolates all
  23 props and checks every map type, body/shadows, repeat layers, reversible light,
  player separation and diagnostic tank/scenery overlap. Existing cliff fixture
  remains **678/1,033** tank pixels at (51,72), elevation 4.
- Both **170-frame SDL input regressions**, with/without light-demo, pass, including
  T/P/H camera inspection, curved waypoints and mid-curve retargeting. These are
  native integration tests, not original input/timing evidence.
- **ASan/UBSan** synthetic/owned rendering plus all 808 new prop, 420 scenery and
  1,128 tree-type results pass with no diagnostic. Source audit, Python syntax,
  local Markdown links and diff checks pass; the app remains Mach-O arm64.
  Prop/raw-sign previews were inspected as visual QA only.

Earlier unchanged milestone evidence: 125,073 movement/facing/timing/curve cases;
8,568 presentation cases / 312,208 values; 128 poses, 192 full indexed raster
buffers and 424 composition cases. Those suites were not freshly rerun for this
asset/scenery-only change. Historical real-clock smoke results are in prior
handoffs; no fresh original FPS or Windows observation is claimed.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
Reports: private/props-report.json, private/props-sanitize-report.json,
private/scenery-report.json, private/scenery-sanitize-report.json,
private/terrain-types-report.json, private/terrain-types-sanitize-report.json.
Expectations/owned exports/synthetic inputs: private/props/, private/terrain/ and
private/terrain-types/. Inspected raw evidence: private/terrain/raw-*.txt and
private/terrain/props-inventory.cpp. QA previews: build/props-props.ppm and
build/props-sign03.ppm. All remain ignored and user-owned inputs remain read-only.

## Next work

**Next bounded slice: ordinary Terrain foundation/occupation and actor scheduling.**
Consult pinned type/Object/Cell declarations as hypotheses, locate actual base
routines and compare original cell visits, field transitions and ordered writes.
Do not replace conservative exclusions until that boundary is verified. Keep
alternate/animated Tiberium terrain, damage/burning, overlays and general SHP flags
separate. PROPS.md specifies future Windows measurements for raw versus compressed
bottom clipping, actor ordering and occupied cells; screenshots cannot validate them.

Shared pool/failure/eviction, complete actor ordering/prechecks/lifecycle, house
creation, fog, general lighting, animated/nonflat poses, pathfinding, combat,
economy, AI, campaigns, multiplayer, audio, original saves and Yuri's Revenge remain
later work. This checkpoint does not complete the full-game goal.

The SHP reader remains an attributed GPL adaptation of pinned OpenRA format
references; THIRD_PARTY.md records notices. No generated/copied original code,
proprietary content or private research is tracked or shipped. Source discs/install
and outpost2-native are untouched. No Xcode/global tool changes, Windows setup,
publication or public release occurred.

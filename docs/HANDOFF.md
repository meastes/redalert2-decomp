# Handoff — milestone 16: stock static trees and image/type decisions

October 14, 2026. Ivalice / Apple Silicon macOS. Project:
`/Volumes/Lesalia/Code/redalert2-native`.
Milestone 15 is committed as **8b90481 — Recover static TREE01 and compressed SHP drawing**.
Milestone 16 is the verified tree-type checkpoint recorded by this commit.
The full native-game goal remains incomplete; continue in bounded verified milestones.

Read [TREE_TYPES.md](TREE_TYPES.md), [SCENERY.md](SCENERY.md), [SHADOW_KEYS.md](SHADOW_KEYS.md),
[VOXEL_CACHE.md](VOXEL_CACHE.md), [UNIT_LIGHTING.md](UNIT_LIGHTING.md),
[STATIC_LIGHT.md](STATIC_LIGHT.md), [MAP_LIGHTING.md](MAP_LIGHTING.md),
[STAGING.md](STAGING.md), [SHADOW_COLOR.md](SHADOW_COLOR.md),
[COMPOSITION.md](COMPOSITION.md), [RASTER.md](RASTER.md),
[PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The arm64 prototype loads original terrain, all **531 ordinary tree placements across
22 types** in mp03t4.map and one Rhino. Selection, independent body/turret turns, ordinary curved
movement, waypoints, changed orders and recovered skirmish pacing remain working.
Player ramps, voxel staging/shadows, lit/shadow wrapper reuse, ordinary cell/house
lighting and one INGALITE remain active. Simulation stays SDL-free. Runtime executes
no original instructions; hash-checked GAME.EXE reads remain **track data only**.

Milestone 15 added a bounded TS/RA2 format-3 SHP reader and ordinary healthy Terrain
body/shadow drawing. The original tree01.tem canvas is 155×155; body crop
(61,1,33,78), shadow crop (79,43,74,36). Keep exact crop sizes and canvas half 77.
The row prefix includes its own two bytes; transparent runs can have one bounded
terminal padding pixel. Malformed-data guards are native engineering.

Healthy drawing selects frame 0 / flags 0x4E00 / gradient 2 / ZAdjust
-heightPixels(Z)-12 / signed cell terrain brightness +0x10C. The shadow selects
frames/2 / flags 0x4E01 / gradient 0 / ZAdjust -heightPixels(Z)-3 / brightness 1000.
Both use the cell converter +0x34, ordinary ISOTEM.PAL and strict depth less-than;
both write depth. The body retains original crop height when bottom clipped and
advances its gradient phase under top clipping. The shadow decrements depth each
row and halves RGB565 with 0x7BEF. Do not reuse the unit's uncompressed clipped-height
phase or its depth-read-only final blit. SCENERY.md gives formulas and addresses.

Milestone 16 verifies all 28 supplied TREE01..28 images and recovers the strength
sentinel and complete theater-image reload decisions. Strength -1 alone selects
TreeStrength. Reload skips equal theater unless forced and skips nontheater types;
frees only owned nonnull images, clears pointer/ownership, loads by type ID plus
TEM/SNO/URB extension and stores even a null result. Preserve ordered events/writes.
The current-theater global belongs to the caller. Runtime uses fresh immutable
images per type; global registry/resource ownership remains a host adapter.
TREE29/30 temperate images are absent here and remain refused.

The runtime refuses unsupported static tree flags, map type overrides, image/theater/
foundation profiles, unhealthy strength and unsupported frames/formats. Runtime
presentation is temperate only; Snow/Urban filename selection is verified separately.
Static layer sorting/storage/rebuilds, map elevation placement and healthy actor state
are host adapters. Other scenery/overlays remain omitted. All object locations,
including drawn trees, retain conservative route exclusions; original occupation
and pathfinding are unrecovered.

Press **T** to cycle all recorded tree camera locations; **H** returns to the Rhino. Controls,
zoom, fully visible alpha 127 and direct routing remain host policies. House/source
lifecycle, shared/compressed cache pool, failure/eviction and whole-frame parity
remain open. Windows mike-gaming setup/testing is deferred.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./run.command --light-demo
./test.command --data-dir "$PWD/private/game"
build/native/presentation-check private/game build/trees
build/tools-env/bin/python tests/compare_scenery.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_terrain_types.py --exe private/disc-allied/game.exe
# After README's headless sanitizer build:
build/tools-env/bin/python tests/compare_scenery.py \
  --exe private/disc-allied/game.exe --native build/sanitize/scenery-vectors \
  --expectations private/terrain/expected.json --report private/scenery-sanitize-report.json
build/tools-env/bin/python tests/compare_terrain_types.py \
  --exe private/disc-allied/game.exe --native build/sanitize/scenery-vectors \
  --expectations private/terrain-types/expected.json --report private/terrain-types-sanitize-report.json
./run.command --light-demo --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

README contains retained oracle and sanitizer commands. Original instruction
execution is research-only; Unicorn needs the authorized Mac host/JIT context.
Owned files and three prepared hash-checked data files exist here; no new dependency
or executable table is added. Fresh checkouts need legitimate supplied files and
README import/preparation. Development binaries link Homebrew libraries and are
not self-contained bundles. Only Apple Silicon macOS is tested.

Left-click selects; right-click routes; Ctrl-right-click appends; Shift-right-click
or A/D aims; Q/E turns; S finishes the committed track at capped speed; H centers
on the tank; T cycles trees; R resets; arrows/wheel pan/zoom; [ / ] changes speed;
C cycles colors; L toggles the source; Space pauses; Escape quits.

## Verification completed

- **1,128 new original/native results**: 72 strength-default prefix cases, 384
  complete theater reloads, 224 complete Terrain calls for all 28 owned images and
  448 owned frame draws with original converters. All pass. Reload tests compare
  ordered frees/loads, pointer/ownership writes, final states and unchanged type
  arena bytes. Base ObjectType INI, image loading and successful free are fixtures;
  original _makepath, guards, iteration and stores execute unchanged. The strength
  prefix executes with successful base-loader inputs. Full INI/type construction,
  global registry/ownership/lifecycle and caller-stack audit are excluded.
- **420 retained original/native results**: 80 complete healthy Terrain caller/forwarding
  cases, 240 complete compressed SHP color/depth surfaces, 48 complete Terrain calls
  through both actual shape draws, four complete ordinary LightConvert tables and
  48 owned sprite draws with actual original converters. All were regenerated after generalizing the original canvas fixture and pass.
- Original Object coordinate/height getters, Terrain, SHP wrapper, BSurface methods,
  linked clipping, compressed traversal, selected RLE spans and LightConvert execute
  unchanged. Map lookup/image getters, supplied healthy actor fields, successful
  heap/free, warm alpha registry and RGB565 masks isolate the boundary. Recording
  cases assert forwarded arguments unchanged; combined cases execute both final
  draws without substituting them. Raw SHP files bypass the original file/archive
  loader. Full actor arena/ordered writes, ownership/lifetime and whole-frame parity
  are excluded. SCENERY.md records inspected type/image/default evidence separately.
- Retained milestone 15 checkpoint evidence: **125,073 movement/facing/timing/curve** comparisons;
  **8,568 presentation / 312,208 values**; 128 poses and 192 full indexed raster
  buffers; **424 composition**, **9,812 shadow/color**, **2,600 staging behavior
  cases plus three resets**, **17,510 map-light**, **2,574 static-light**,
  **3,257 unit-light**, **4,730 lit-cache behavior cases plus 13 resets** and
  **2,203 shadow-key behavior cases plus one reset**. The final seven suites used
  identity-checked original expectations replayed through the current native runners.
- **201 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  **19 owned light/cache CLI checks** and **22 owned scenery/profile/export
  checks** pass. Owned rendering inspects every map tree type and covers body/shadow visibility, repeat layers,
  player-color separation, reversible local light and diagnostic tank/tree overlap.
  Existing cliff fixture remains **678/1,033** tank pixels at (51,72), elevation 4.
- Both **170-frame SDL input regressions**, with/without light-demo, pass, including
  T/H inspection, curved waypoints and mid-curve retargeting. These are native
  integration checks, not original-game input or timing measurements.
  Milestone 15's normal speed-3 light-demo loop measured **21 updates in 1,001 ms**;
  no fresh original FPS observation is claimed.
- **ASan/UBSan** synthetic/owned renderer checks and all 1,128 new type/tree results and
  420 retained scenery results pass. No sanitizer diagnostic. Source audit, Python syntax, local Markdown links
  and diff checks pass; app remains Mach-O arm64. Native previews were inspected
  as visual QA only. No Windows/original-game capture is claimed.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256:
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
Owned tree01.tem SHA-256:
`619cb6cba054eaf7c00cb6331eb70a686be25e60fd86573b352df22e22b1956e`.

Reports: private/terrain-types-report.json, private/terrain-types-sanitize-report.json,
private/scenery-report.json and private/scenery-sanitize-report.json.
Expectations/owned exports: private/terrain-types/ and private/terrain/.
Synthetic files/disassembly remain private/terrain/.
Previews: build/trees-trees.ppm, build/trees-trees-lit.ppm and
build/trees-tree-occlusion.ppm. All remain ignored. Reports pin original/native,
render data, oracle source and owned/synthetic inputs; replay also pins expectations.
Original instructions are never patched.

## Next work

**Next bounded slice: the remaining ordinary static terrain props.** Verify
healthy frame/type selection before enabling signs, traffic lights, headstones
and poles; do not infer actor animation from SHP frame count. Keep alternate
converters, animation, damage/burning and general SHP flags separate. Preserve
movement, voxel, lighting/cache and scenery regressions. Recover original
foundation/occupation and actor ordering before expanding routing. TREE_TYPES.md
and SCENERY.md specify future Windows measurements for clipping, depth, ordering,
reload/ownership and light invalidation; screenshots alone cannot validate them.

Shared caches/pool storage/eviction, full actor ordering/prechecks/lifecycle, house
creation, fog, general lighting, animated/nonflat poses, general scenery/pathfinding,
combat, economy, AI, campaigns, multiplayer, audio, original saves and Yuri's Revenge
remain later work. This checkpoint does not complete the full-game goal.

The SHP format reader is an attributed GPL adaptation of the pinned OpenRA format
references; THIRD_PARTY.md records exact paths/notices. No generated or copied
original game code was incorporated, no proprietary content tracked or shipped,
and source discs/install and outpost2-native remain untouched. No Xcode/global
tool changes, Windows setup, public release or publication occurred.

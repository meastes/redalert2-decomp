# Handoff — milestone 10: ordinary map-light inputs

October 12, 2026. Ivalice / Apple Silicon macOS. Project:
`/Volumes/Lesalia/Code/redalert2-native`.
Milestone 9 is committed as **45ba7e3 — Recover indexed unit staging and shadow cache decisions**.
Milestone 10 is the subsequent verified implementation and remains uncommitted.
Read [MAP_LIGHTING.md](MAP_LIGHTING.md), [STAGING.md](STAGING.md),
[SHADOW_COLOR.md](SHADOW_COLOR.md), [COMPOSITION.md](COMPOSITION.md),
[RASTER.md](RASTER.md), [PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The native arm64 prototype loads the original map and Rhino, selects it, turns
body/turret independently, follows ordinary original drive curves, accepts
waypoints/changed orders and uses recovered skirmish pacing. Indexed part staging,
player ColorScheme ramps, projected column shadows and bounded shadow-cache
wrapper/index decisions remain active. Simulation is unchanged and SDL-free.

Map lighting now uses recovered integer inputs. Ambient/tints quantize by 100;
Ground/Level by 1000. Cell elevation and Ground subtraction, ordered explicit
source falloff, original table sqrt and asymmetric dominant-tint normalization
have readable portable C++ and original-routine comparisons. The renderer applies
those inputs to terrain and the bounded tank presentation.

The alpha plane starts at the original **127** and stays fully visible as a host
policy. Map brightness enters each blit separately; the old direct light-to-alpha
formula is removed. The supplied map's spawn (33,86), elevation 4, gives original
brightness **1112**, normalized tint **(1000,1000,860)** and bridge brightness 1224.
The chosen map has no placed emitting types. Other maps with placed emitters are
refused until source creation/placement/activation is recovered.

Unit current-cell sampling and applying tint to the named player converter remain
actor/house association adapters. Native palette-cache ownership and fully visible
alpha remain adapters too. Tested source records are explicit oracle inputs, not
instantiated source actors. Ordinary lighting only; no time-of-day/weather system,
original fog, dynamic light lifecycle or whole-screen fidelity claim is added.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command --player-color DarkBlue
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_map_light.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/lighting
./run.command --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

The owned installation and three hash-checked derived data files are already
prepared here. No new dependency or data-preparation file was needed. A fresh
checkout requires the importer/preparation steps in README and legitimate supplied
files. Runtime GAME.EXE access remains track data only and never executes original
instructions. The development app links installed Homebrew libraries. Only Apple
Silicon macOS is tested; Windows setup remains deferred at the user's request.

Controls remain temporary: left-click selects; right-click routes; Ctrl-right-click
appends; Shift-right-click/A/D aims; Q/E requests a body turn; S finishes the active
track at capped stop speed; H centers, R resets, arrows/wheel pan/zoom, [ / ] changes
speed, C cycles player colors, Space pauses and Escape quits. Direct routing and
sampled clearance are adapters. Original UI/pathfinding is absent.

## Verification completed

- **17,510 new original/native cases** pass: eight complete alpha-buffer constructor
  outputs, 1,544 actual loader numeric-conversion blocks, 1,509 complete tint
  normalizations, 838 complete ordinary cell-light calculations, all **13,515**
  supplied map cells and 96 complete combined lighting/palette/unit RGB565/depth
  surfaces. Source inputs include signed contributions, overlaps, radial boundaries,
  different Z, inactive/future threshold gates and all cell elevations.
- Normalization/cell routines execute unchanged original instructions. Conversion
  inputs are explicit doubles; original INI parsing is not executed. A flat world
  coordinate/height getter is a listed fixture; XY distance, sqrt, FTOL and tint
  math execute originally. Complete alpha construction uses successful allocation
  and original BSurface methods. Combined surfaces retain explicit visibility,
  source image, placement/palette inputs and existing surface fixtures.
- The conversion fixture invalidates Unicorn's translated input-load block and
  checks its stop address. This prevents previous sqrt calls from crossing the
  isolated original FP-load boundary. Instruction bytes are never patched.
- All earlier differential suites were rerun and pass: **125,073 movement/facing/
  timing/curve comparisons**, **8,568 presentation cases / 312,208 values**, 128
  poses, 192 matrix products, 192 lighting setups, 192 full indexed section buffers,
  **424 composition**, **9,812 shadow/color** and **2,600 staging/cache behavior
  cases** (2,603 results including three resets).
- **133 synthetic C++ checks**, two disc-reader tests and eight preparation/export
  tests pass. New checks cover decimal truncation, separate visibility/height
  brightness, sentinel/dark normalization, bounded rejection and FP restoration.
- Owned-data checks verify spawn light values, changed illumination without changed
  vehicle coverage/simulation, unsupported-emitter rejection, headings, colors,
  shadows, movement, curves and cache reuse. Cliff fixture remains **678/1,033**
  visible tank pixels at (51,72), elevation 4.
- Final **170-frame SDL regression** passes. Real-clock speed 3 produced **21
  updates in 1,000 ms** on this Mac.
- **ASan/UBSan** headless/owned-data checks and all 17,510 cached original lighting
  expectations pass. Retained shadow/color and staging expectation replays also pass.
- Python syntax, source audit, Markdown links and diff checks pass; native executable
  is Mach-O arm64. Ignored native previews were visually inspected for integration.

The exact base oracle remains Allied-disc GAME.EXE, embedded 1.08, SHA-256:
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
No original-game recording or whole-frame comparison has been made.

Reports: private/map-light-report.json and private/map-light-sanitize-report.json.
Owned inputs, original expectations and probes/disassembly: private/lighting/.
Native previews: build/lighting-{tank,dim,blue,cliff}.ppm/.png (PNG only where converted).
Reports identify source, native runner, render data and owned inputs; cached replay
also identifies its expectations file. Commands for all retained oracles and the
sanitizer build/replay are in README. Unicorn JIT is research-only; SDL needs the
Mac window server. Neither provides an original-code runtime inside the application.

## Boundaries and next work

The pinned public-reference workflow remains in force. Milestone 10 consulted
redalert2-recomp's final-lighting/test material, found no verified map formula,
and independently recovered corresponding base routines. No upstream/generated
code was incorporated, no fork/runtime adopted and no publication created.
Source discs/installations and outpost2-native remain untouched. No Xcode license
was accepted, global tool selection changed or Windows host configured.

**Recommended next bounded milestone: one static light-source actor and its
association.** Recover one stock emitter's rules conversion, creation/position,
activation threshold, affected cells, converter/house choice and redraw/invalidation.
The source arithmetic kernel already has differential coverage. Keep scope to one
emitter; preserve all existing numeric and pixel oracles. Original visibility alpha
is a separate future slice, not a prerequisite for claiming only source inputs.
MAP_LIGHTING.md specifies the exact future Windows fields/frames to measure.

Full shadow keys/invalidation/sharing, compressed pool eviction/allocation failure,
actor staging lifetime, lit-part caches, player-house ownership, fog, source actors,
alternate map lighting, status/ramp depth, scenery, animated poses and full match
ordering remain open. The visible profile remains one flat, single-frame Rhino.
General pathfinding, combat, economy, AI, campaigns, multiplayer, audio, original
save compatibility and Yuri's Revenge remain deferred.

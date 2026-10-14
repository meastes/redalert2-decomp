# Handoff — milestone 12: ordinary unit and house lighting

October 14, 2026. Ivalice / Apple Silicon macOS. Project:
`/Volumes/Lesalia/Code/redalert2-native`.
Milestone 11 is committed as **219a3e2 — Recover one static light source and terrain converter decisions**.
Milestone 12 is the verified unit/house-lighting checkpoint recorded by this commit.
The active full-game goal remains incomplete; continue in bounded, verified milestones.

Read [UNIT_LIGHTING.md](UNIT_LIGHTING.md), [STATIC_LIGHT.md](STATIC_LIGHT.md),
[MAP_LIGHTING.md](MAP_LIGHTING.md), [STAGING.md](STAGING.md),
[SHADOW_COLOR.md](SHADOW_COLOR.md), [COMPOSITION.md](COMPOSITION.md),
[RASTER.md](RASTER.md), [PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The arm64 prototype loads the original map and Rhino, supports selection,
independent body/turret turns, ordinary curved movement, waypoints and changed
orders, and uses recovered skirmish pacing. Indexed staging, player ramps,
column shadows, bounded shadow-cache decisions and one stock invisible INGALITE
remain active. Simulation is unchanged and SDL-free. Runtime never executes
original instructions; hash-checked GAME.EXE reads remain track data only.

The ordinary unit now samples signed cell ambient, adds rules ExtraUnitLight and
selects the house ColorScheme converter separately. The old normalized terrain
brightness / local tint / all-entry unit palette adapter is removed. Stock
ExtraUnitLight=.2 quantizes to 200 without the static-type +0.1 bias. Spawn unit
brightness is **1312**, or **1491** near the active demo light. Ordinary house
converters use neutral RGB, 53 rows and exclude palette indices 240–254 from tint
scaling. Brightness above 2000 saturates its alpha lookup bin at 254.

UnitLighting.cpp models location-to-cell division, brightness/wrapping, the
unnamed cell flag/predicate branch, effects threshold, portable registry selection
and complete unit palette construction. Runtime uses a healthy zero-flag profile;
it does not instantiate those tested status branches. The single logical house
uses the named color selected by CLI/C. Original house IDs, creation, paired
one-row/53-row scheme registry and converter lifetime remain outside the claim.

One healthy stock invisible INGALITE remains supported from Structures or
`--light-demo`. L toggles it immediately, with detail threshold 2 and idempotent
transitions. Stock radius/intensity/RGB are 5000/200/(50,50,10); zero integer
intensity skips creation. Demo source at (35,86), Z=416, visits 1,201 cells.
Terrain uses recovered detail tint quantization and 27/53-row decisions.

Demo placement/initial activation, actor Z, conservative route exclusions,
whole-terrain invalidation, converter storage, fixed visibility alpha 127,
zoom/control/UI and full actor/cache integration remain adapters. Deferred source
updates, health/power/destruction, weather, bridges/status depth and fog are open.
Multiple/other emitters and emitter-type map overrides remain refused.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command --light-demo
./run.command --light-demo --detail 1
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_unit_light.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/unit-light
./run.command --light-demo --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

Left-click selects; right-click routes; Ctrl-right-click appends; Shift-right-click
or A/D aims; Q/E turns; S finishes the active track at capped stop speed; H centers;
R resets the tank; arrows/wheel pan/zoom; [ / ] changes speed; C cycles colors;
L toggles the source; Space pauses; Escape quits. Routing/clearance and controls
remain temporary host policies. README contains all retained oracle/sanitizer commands.

Owned data and three prepared hash-checked data files already exist here. No new
dependency or preparation file is added. A fresh checkout requires legitimate
supplied files and README import/preparation steps. Development binaries link
Homebrew libraries and are not self-contained bundles. Only Apple Silicon macOS
is tested; Windows host setup remains deferred.

## Verification completed

- **3,257 new original/native cases** match: 1,545 rules numeric conversions,
  256 actor cell-coordinate getters, 630 ordinary brightness/effects, 512 house
  converter/blitter selections, one stock extra value, 19 complete ColorScheme
  converter tables, 109 all-alpha brightness cases, 182 complete color/depth
  surfaces (54 positions across the source radius), and three numeric repeats.
- Actual loader block, complete coordinate getter, ordinary Unit brightness block,
  actual map lookup, complete effects helper, final house lookup and actual
  blitter selection execute unchanged original instructions. Explicit actor/type/
  house/map-pointer records and the unnamed virtual predicate are fixtures.
- Palette tests execute complete scheme recreation, copy/ramp, LightConvert,
  blitter construction and scalar update, with successful heap/free/registry
  fixtures and a warm alpha map generated by original code. Combined cases run
  original cell lighting and complete final surface copy with supplied placement,
  visibility/source/depth inputs. Full Unit draw, initial house/ColorScheme creation,
  failure/destruction/lifetime and full actor-arena/ordered-write audits are excluded.
- Every retained original suite was rerun and passes: **125,073 movement/facing/
  timing/curve comparisons**, **8,568 presentation cases / 312,208 values**, 128
  poses, 192 matrix products, 192 lighting setups, 192 indexed buffers,
  **424 composition**, **9,812 shadow/color**, **2,600 staging/cache behavior cases**
  (2,603 protocol results), **17,510 map-light**, and **2,574 static-light** cases.
- **156 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  13 owned map/CLI checks and owned renderer checks pass. Palette identity stays
  stable through source toggles/radius crossings and map-tint changes. Complete
  light-off frames restore; coverage/simulation/shadow reuse remain stable.
  Cliff fixture remains **678/1,033** visible tank pixels at (51,72), elevation 4.
- Both **170-frame SDL input regressions**, with and without light-demo, pass.
  Real-clock speed 3 with the light produced **19 updates in 1,003 ms** during
  concurrent regression work. This measures this Mac prototype, not original FPS.
- **ASan/UBSan** synthetic/owned renderer checks and all 3,257 unit-light cached
  expectations pass; retained staging, map-light and static-light expectations
  also pass in the instrumented runners. No new sanitizer diagnostic was emitted.
- Source audit, Python syntax, local Markdown links and diff checks pass.
  Application is Mach-O arm64. Updated light-on/off previews were inspected as
  native integration QA. No original-game capture or whole-frame parity is claimed.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256:
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.

Reports: private/unit-light-report.json and private/unit-light-sanitize-report.json.
Original expectations, input exports, probes/disassembly and retained regression
logs: private/unit-light/. Native previews: build/unit-light-light-{on,off}.png
and build/unit-light-{tank,dim,blue,cliff}.ppm. All are ignored. Reports pin
original/native/table/owned-input/oracle-source identities; replay also pins the
expectations file. No original instruction bytes are patched.

## Next work

**Next bounded slice: actor voxel cache-key construction and invalidation.**
Consult the pinned voxel/cache references, locate corresponding exact-base callers,
then compare actor/type/locomotor key and dispatch decisions with isolated fixtures.
Trace body/turret heading, animation and type contributions before replacing the
native per-part matrix/frame cache or expanding shared shadow identity/lifetime.
Preserve the movement, unit/house, source/cell, raster, staging and shadow oracles.
UNIT_LIGHTING.md records exact future Windows fields/frames to measure.

Public references supplied hypotheses only; no upstream/generated code or runtime
was incorporated. No proprietary content is tracked/shipped. Source discs/install
and outpost2-native remain untouched. No Xcode license/global tool change, Windows
setup, public release or publication occurred.

Full shared cache/pool allocation/eviction, actor ordering, house creation, fog,
general lighting, scenery, animated poses, pathfinding, combat, economy, AI,
campaigns, multiplayer, audio, original saves and Yuri's Revenge remain subsequent
work. This milestone is a verified checkpoint, not completion of the full game.

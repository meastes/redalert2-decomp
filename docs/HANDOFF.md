# Handoff — milestone 13: ordinary lit voxel cache keys and reuse

October 14, 2026. Ivalice / Apple Silicon macOS. Project:
`/Volumes/Lesalia/Code/redalert2-native`.
Milestone 12 is committed as **311d65e — Recover ordinary unit brightness and house light converters**.
Milestone 13 is the verified lit-cache checkpoint recorded by this commit.
The active full-game goal remains incomplete; continue in bounded verified milestones.

Read [VOXEL_CACHE.md](VOXEL_CACHE.md), [UNIT_LIGHTING.md](UNIT_LIGHTING.md),
[STATIC_LIGHT.md](STATIC_LIGHT.md), [MAP_LIGHTING.md](MAP_LIGHTING.md),
[STAGING.md](STAGING.md), [SHADOW_COLOR.md](SHADOW_COLOR.md),
[COMPOSITION.md](COMPOSITION.md), [RASTER.md](RASTER.md),
[PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The arm64 prototype loads original terrain and one Rhino; selection, independent
body/turret turns, ordinary curved movement, waypoints, changed orders and recovered
skirmish pacing remain working. Indexed staging, player ramps, column shadows,
bounded shadow-wrapper reuse, ordinary cell/house lighting and one INGALITE remain
active. Simulation stays SDL-free. Runtime executes no original instructions;
hash-checked GAME.EXE reads remain **track data only**.

The matrix-based lit-part last-result cache is replaced by recovered body/turret
keys and successful lit-wrapper/index decisions. For stock flat HTNK, frame zero:
body key = body render bin << 5; turret/barrel key = turret render bin. Zero-offset
turret/barrel images intentionally reuse across body turns. Warm keys retain their
first indexed pixels/crop. Source intensity and house color are final-blit inputs;
they leave indexed caches intact. DisableVoxelCache forces direct rendering.
Animated HTNK is explicitly refused until actor animation/key timing is recovered.

The lit wrapper checks warm lookup before model validity. Misses draw, snapshot
and append without the shadow wrapper's recursive hit; preserve unsorted/hot state
and clear hot on successful capacity growth. C++ uses unsigned wrapping and signed
key ordering. Three per-renderer logical caches replace compressed storage; full
shared type ownership, pool failures/eviction, actor lifecycle and shadow key creation
remain open. Do not apply these lit keys to the shadow adapter by assumption.

Unit brightness remains 1312 at spawn, 1491 near demo INGALITE; ordinary house
converters use neutral tint, 53 rows and exclude 240–254. Stock source radius /
intensity / RGB = 5000 / 200 / (50,50,10), graphics-detail threshold 2. Demo cell
(35,86), Z=416, visits 1,201 cells. Host placement, source/house lifecycle, visibility
127, terrain invalidation, zoom/controls and direct-route clearance remain adapters.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command --light-demo
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_voxel_cache.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/voxel-cache
./run.command --light-demo --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

README contains retained oracle and headless sanitizer commands. Original instruction
execution is research-only; Unicorn needs the authorized Mac host/JIT context.
Original assets and the three prepared hash-checked data files already exist here;
no new dependency/data preparation is added. Fresh checkouts need legitimate user
files and README import/preparation. Development binaries link Homebrew libraries;
they are not self-contained bundles. Only Apple Silicon macOS is tested.

Left-click selects; right-click routes; Ctrl-right-click appends; Shift-right-click
or A/D aims; Q/E turns; S finishes the committed track at capped stop speed; H centers;
R resets the tank; arrows/wheel pan/zoom; [ / ] changes speed; C cycles colors;
L toggles the source; Space pauses; Escape quits. Controls and routing remain host
policies. Windows setup remains deferred.

## Verification completed

- **4,730 new original/native behavior cases**, plus 13 independent protocol resets:
  1,934 actor-key blocks, 2,484 complete healthy lit-wrapper/index state/dispatch
  cases, 300 selected owned cached buffers/crops and 12 disabled-cache buffers/crops.
- Actual key blocks, full lit wrapper, signed comparator, original qsort/search and
  successful index growth execute unchanged instructions. Healthy virtual/type/house
  services, rendered rectangle, snapshot identity and cached-draw recording are
  explicit fixtures. Owned cases separately execute original pose/lighting/raster,
  selecting logical snapshots by actual wrapper decisions; complete pixels and six
  crop fields match. Full actor-arena/ordered-write, compressed encoding, failures,
  eviction, status systems and full-frame parity are excluded.
- Every retained original suite was rerun: **125,073 movement/facing/timing/curve**
  comparisons; **8,568 presentation cases / 312,208 values**; 128 poses, 192 products,
  192 lighting setups and 192 indexed buffers; **424 composition**, **9,812 shadow/color**,
  **2,600 staging/cache behavior cases** (2,603 results), **17,510 map-light**,
  **2,574 static-light** and **3,257 unit-light** cases. All pass.
- **173 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  **15 owned map/CLI checks**, and owned renderer checks pass. New integration covers
  three cold builds / three warm hits, fixed-turret reuse across body turns, return
  to prior keys, bypass/type disabling, animated-HVA refusal and source/color cache
  isolation. The cliff fixture remains **678/1,033** visible tank pixels at (51,72).
- Both **170-frame SDL input regressions**, with/without light-demo, pass. Normal
  speed-3 light-demo loop measured **21 updates in 1,004 ms** on this Mac. This is
  native-host timing, not an original FPS observation.
- **ASan/UBSan** synthetic/owned renderer checks, all new voxel-cache expectations,
  and retained staging/map/static/unit-light expectation replays pass. No new
  sanitizer diagnostic. Source audit, Python syntax, local Markdown links and diff
  checks pass; app is Mach-O arm64. Native previews are integration QA only.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256:
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.

Reports: private/voxel-cache-report.json and private/voxel-cache-sanitize-report.json.
Original expectations, disassembly/probes and retained regression logs stay under
private/voxel-cache/. Protected exports reuse private/staging/assets/. Native
previews are build/voxel-cache-*.ppm. All are ignored. Reports pin executable,
native, tables, owned inputs and oracle source; replay also pins expectations.
Original instructions are never patched. No original-game capture is claimed.

## Next work

**Next bounded slice: flat actor shadow-key construction and dispatch.** Consult
pinned voxel/cache and relevant YRpp naming leads; locate the Foot shadow caller,
locomotor key and type ShadowIndex in our exact base executable. Verify the key
transformation and draw arguments before replacing the runtime's heading-only
shadow identity. Preserve lit/raster/staging/light/color oracles. VOXEL_CACHE.md
records future Windows instrumentation and measurements for cache integration.

Shared cache/pool storage/eviction, actor ordering/invalidation/lifecycle, full house
creation, fog, general lighting, scenery, animated poses, pathfinding, combat,
economy, AI, campaigns, multiplayer, audio, original saves and Yuri's Revenge remain
subsequent work. The active full-game goal is incomplete.

Public references supplied hypotheses only. No upstream/generated code or runtime
was incorporated, no proprietary content tracked/shipped, and source discs/install
and outpost2-native remain untouched. No Xcode license/global tool changes,
Windows setup, public release or publication occurred.

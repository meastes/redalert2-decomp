# Handoff — milestone 14: flat Unit shadow keys and Foot dispatch

October 14, 2026. Ivalice / Apple Silicon macOS. Project:
`/Volumes/Lesalia/Code/redalert2-native`.
Milestone 13 is committed as **fa6a773 — Recover ordinary lit voxel keys and successful cache reuse**.
Milestone 14 is the verified shadow-key checkpoint recorded by this commit.
The active full-game goal remains incomplete; continue in bounded verified milestones.

Read [SHADOW_KEYS.md](SHADOW_KEYS.md), [VOXEL_CACHE.md](VOXEL_CACHE.md),
[UNIT_LIGHTING.md](UNIT_LIGHTING.md), [STATIC_LIGHT.md](STATIC_LIGHT.md),
[MAP_LIGHTING.md](MAP_LIGHTING.md), [STAGING.md](STAGING.md),
[SHADOW_COLOR.md](SHADOW_COLOR.md), [COMPOSITION.md](COMPOSITION.md),
[RASTER.md](RASTER.md), [PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The arm64 prototype loads original terrain and one Rhino. Selection, independent
body/turret turns, ordinary curved movement, waypoints, changed orders and recovered
skirmish pacing remain working. Indexed staging, player ramps, column shadows,
verified lit/shadow wrapper reuse, ordinary cell/house lighting and one INGALITE
remain active. Simulation stays SDL-free. Runtime executes no original instructions;
hash-checked GAME.EXE reads remain **track data only**.

Milestone 14 replaces heading-only shadow identity with actual Unit seed / flat
Drive packing. Stock HTNK Crusher=yes defaults to SpeedType Track=1, selecting the
direct seed branch; its shadow key is `(bodyBin << 11) | bodyBin`. Turret headings
and low body-frame bits are excluded. General metadata uses a different point-bit
branch; tests distinguish it from Track/Wheel/BalloonHover without claiming those
other runtime profiles. Original type/model/cache/ShadowIndex association is
inspected evidence; full Unit draw is not executed. Runtime refuses non-Track and
BalloonHover profiles. Animated HTNK remains refused.

Complete Foot dispatch checks locomotor/predicate and adds Shadow_Point with
wrapped arithmetic. Real flat Drive predicate is 1; its point is zero for supplied
healthy ground-relative height zero. The runtime uses that profile. Nonflat/height/
bridge/status adjustments, tilt/timer invalidation, shared cache ownership and
compressed pool failures/eviction/lifecycle remain open. Warm masks retain their
first stencil/crop at the verified wrapper boundary.

Milestone 13 lit caches remain three logical per-part caches. Stock body key is
body bin << 5, turret/barrel key is turret bin; zero-offset turret images reuse
across body turns. Lit misses append without recursive hit, preserving hot/unsorted
state except growth. Lighting/player colors leave indexed images intact.

Unit brightness remains 1312 at spawn, 1491 near demo INGALITE. Ordinary house
converters use neutral tint, 53 rows and exclude 240–254. Stock source radius /
intensity / RGB = 5000 / 200 / (50,50,10), detail threshold 2; demo (35,86), Z=416,
visits 1,201 cells. Host placement, source/house lifecycle, visibility 127, terrain
invalidation, zoom/controls and direct-route clearance remain adapters.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command --light-demo
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_shadow_keys.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/shadow-key
./run.command --light-demo --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

README contains all retained oracle/headless sanitizer commands. Original instruction
execution is research-only; Unicorn needs the authorized Mac host/JIT context.
Original files and three prepared hash-checked data files already exist here; no
new dependency/table is added. Fresh checkouts need legitimate supplied files and
README import/preparation. Development binaries link Homebrew libraries and are
not self-contained bundles. Only Apple Silicon macOS is tested; Windows remains deferred.

Left-click selects; right-click routes; Ctrl-right-click appends; Shift-right-click
or A/D aims; Q/E turns; S finishes the committed track at capped speed; H centers;
R resets; arrows/wheel pan/zoom; [ / ] changes speed; C cycles colors; L toggles the
source; Space pauses; Escape quits. Controls/routing remain host policies.

## Verification completed

- **2,203 new original/native behavior cases**, plus one reset: 1,502 Unit seed
  branches / flat Drive keys and matrix-bit cases, 24 actual type-default blocks,
  four full Foot calls through real flat Drive predicate/point, 544 full Foot
  forwarding cases, 129 selected complete cached shadow masks and six crop fields.
- Actual Unit blocks, complete flat Drive/base matrix and Foot routines execute
  unchanged instructions. Zero-ramp cell, virtual point/predicate or actor height
  zero and final-wrapper recording isolate the boundary. Forwarded arguments are
  asserted unchanged. Owned original VXL/mask/crop plus original successful wrapper
  decisions select logical snapshots; compressed encoding/lifetime remains supplied.
  Full actor-arena/ordered-write and whole-frame parity are excluded.
- Every retained original suite was rerun earlier in this checkpoint: **125,073
  movement/facing/timing/curve** comparisons; **8,568 presentation / 312,208 values**;
  128 poses, 192 products/light setups/indexed buffers; **424 composition**,
  **9,812 shadow/color**, **2,600 staging/cache behavior cases**, **17,510 map-light**,
  **2,574 static-light**, **3,257 unit-light** and **4,730 lit-cache** behavior cases.
  All pass. After final shadow-key changes, identity-checked lit-cache, staging and
  shadow/color expectations were replayed through current native runners and pass.
- **183 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  **19 owned map/CLI checks** and owned renderer checks pass. New checks cover type
  defaults/profile refusal, key branches, wrapped Foot offsets/eligibility and
  shadow disabling/suppression. Warm/bypass stock frames remain equal; the cliff
  fixture remains **678/1,033** visible tank pixels at (51,72), elevation 4.
- Both **170-frame SDL input regressions**, with/without light-demo, pass. Final
  normal speed-3 light-demo loop measured **19 updates in 1,000 ms** on this Mac,
  during concurrent checks; this is native timing, not original FPS evidence.
- **ASan/UBSan** synthetic/owned renderer checks and all 2,204 shadow-key results
  pass. Milestone 13's sanitizer lit-cache/staging/map/static/unit-light replays also
  passed in this checkpoint. No new sanitizer diagnostic. Source audit, syntax,
  local Markdown links and diff checks pass; app remains Mach-O arm64. Native
  previews are integration QA only; no original-game capture is claimed.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256:
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.

Reports: private/shadow-key-report.json and private/shadow-key-sanitize-report.json.
Expectations: private/shadow-keys/expected.json. Protected exports reuse
private/staging/assets/. Disassembly/probes remain private/voxel-cache/next-*;
retained reports/logs remain private/voxel-cache/. Previews: build/shadow-key-*.ppm.
All are ignored. Reports pin original/native/tables/owned input/oracle source;
replay also pins expectations. Original instructions are never patched.

## Next work

**Next bounded slice: one original map terrain object and its SHP image.** Inspect
licensed format references and exact-base terrain/SHP loader/draw callers. Choose
one stock tree already recorded in mp03t4.map, recover ordinary placement/palette/
depth and verify it before expanding scenery or animation. Preserve flat movement,
voxel/light/cache oracles and conservative route exclusions. Original occupation
and pathfinding remain separate. SHADOW_KEYS.md records future Windows shadow/type
measurements; screenshots alone cannot validate actor or cache lifetime.

Shared caches/pool storage/eviction, full actor ordering/prechecks/lifecycle, house
creation, fog, general lighting, animated/nonflat poses, general scenery/pathfinding,
combat, economy, AI, campaigns, multiplayer, audio, original saves and Yuri's Revenge
remain later work. This is a verified checkpoint, not completion of the full-game goal.

No upstream/generated game code was incorporated, no proprietary content tracked
or shipped, and source discs/install and outpost2-native remain untouched. No Xcode
license/global tool changes, Windows setup, public release or publication occurred.

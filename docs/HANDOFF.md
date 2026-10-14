# Handoff — milestone 11: one static light source

October 12, 2026. Ivalice / Apple Silicon macOS. Project:
`/Volumes/Lesalia/Code/redalert2-native`.
Milestone 10 is committed as **8fd8981 — Recover ordinary map-light inputs and separate visibility alpha**.
Milestone 11 is the verified static-source checkpoint recorded by this commit.
Read [STATIC_LIGHT.md](STATIC_LIGHT.md), [MAP_LIGHTING.md](MAP_LIGHTING.md),
[STAGING.md](STAGING.md), [SHADOW_COLOR.md](SHADOW_COLOR.md),
[COMPOSITION.md](COMPOSITION.md), [RASTER.md](RASTER.md),
[PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The arm64 prototype loads the original map and Rhino, supports selection,
independent body/turret turns, ordinary drive curves, waypoints and changed orders,
and uses recovered skirmish pacing. Indexed staging, player-color ramps, column
shadows and bounded shadow-cache decisions remain active. Simulation is unchanged
and SDL-free. The runtime never executes original instructions.

One healthy stock invisible **INGALITE** is now supported, either from Structures
or through `--light-demo`. L toggles it immediately. Type conversion preserves
`value * 1000 + 0.1` followed by truncation; stock radius/intensity/RGB become
**5000 / 200 / (50,50,10)**. The original building block skips zero integer intensity.
The source starts inactive, and activation/deactivation are idempotent.

The source gate is **graphics detail**, resolving milestone 10's unknown counter
semantics. Its constructor threshold and original options default are both **2**.
`--detail 0..2` defaults to 2; lower detail allows an active source but prevents its
contribution. A source at (35,86), Z=416, visits **1,201 cells** in original Y-major
order using table sqrt/truncation, without a squared-radius prefilter. Existing
cell arithmetic retains its separate squared-distance check.

Terrain converters now use recovered neutral lookup, detail tint masks and
27/53-row selection. At detail 2 the map tint (1000,1000,860) quantizes to
(992,992,832). This changes terrain colors even without a source. Unit current-cell
lighting remains applied through an explicit 53-row actor/house adapter.

Demo placement, map health/location parsing, initial activation, elevation-derived
actor Z, conservative structure route exclusions and L control are host adapters.
A placed structure can move the demonstration spawn because it enters those exclusions.
Whole-terrain invalidation and native palette ownership are adapters. Fully visible
alpha stays 127. Deferred source updates, destruction, power/house lifecycle,
complete converter construction/lifetime, original fog and whole-frame parity are open.
Other emitters, multiple emitters and map emitter-type overrides are refused.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command --light-demo
./run.command --light-demo --detail 1
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_static_light.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/static-light
./run.command --light-demo --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

Existing controls remain temporary: left-click selects; right-click routes;
Ctrl-right-click appends; Shift-right-click/A/D aims; Q/E turns; S finishes the
active track at capped stop speed; H centers, R resets only the tank, arrows/wheel
pan/zoom, [ / ] changes speed, C cycles player colors, Space pauses and Escape quits.
L toggles the source if present. Direct routing/clearance and UI remain adapters.

Owned data and three hash-checked prepared data files already exist locally.
No dependency or preparation file was added. Runtime GAME.EXE reads remain track
data only. A fresh checkout needs legitimate supplied files and README import/
preparation steps. Development binaries link Homebrew libraries; they are not
self-contained bundles. Only Apple Silicon macOS is tested; Windows remains deferred.

## Verification completed

- **2,574 new original/native cases** match: 779 type numeric blocks, 1,524 complete
  terrain factory decisions, 128 source constructors, 128 immediate updates,
  one owned type, three stock building blocks, three zero-intensity building skips,
  three complete-map updates and five numeric repeatability regressions.
  Complete-map cases hash every **13,515 cell numeric records** and visit order.
- Complete source construction/activation/deactivation/update, actual map lookup,
  sqrt, cell calculation and numeric installation execute unchanged original
  instructions. Map/cell pointers and a flat-height getter are fixtures. Cell
  converter creation returns null; redraw notification is recorded. Factory tests
  separately use an existing neutral pool, successful allocator and constructor
  recorder. Building tests execute real 1x1 coordinate/foundation helpers with
  explicit actor/type fields. INI parsing and whole actors are excluded.
- Translation-cache invalidation/stop checks protect isolated original numeric
  loads after sqrt/source calls. No original instruction bytes are patched.
- Every retained original suite was rerun and passes: **125,073 movement/facing/
  timing/curve comparisons**, **8,568 presentation cases / 312,208 values**, 128
  poses, 192 matrix products, 192 lighting setups, 192 indexed section buffers,
  **424 composition**, **9,812 shadow/color**, **2,600 staging/cache behavior cases**
  (2,603 protocol results), and **17,510 map-light cases**.
- **145 synthetic checks**, two disc-reader tests, eight preparation/export tests
  and **13 owned map/CLI checks** pass. Temporary maps/rules remain in ignored
  build fixtures outside the supplied installation and are removed after the checks.
- Owned renderer checks verify reversible complete native frames, stable vehicle
  coverage/simulation/shadow cache, low-detail gate, zero intensity and placed/demo
  renderer equivalence. Cliff fixture remains **678/1,033** visible tank pixels.
- Both **170-frame SDL input regressions**, including light toggles, pass.
  An additional 170-frame light/control regression at detail 1 also passes.
  Real-clock speed 3 with a light produced **21 updates in 1,002 ms**.
- **ASan/UBSan** headless/owned-data checks and all 2,574 cached source expectations
  pass; retained 17,510 map-light expectations pass with the renamed native gate.
- Source audit, Python syntax, Markdown links and diff checks pass. The executable
  is Mach-O arm64. Light-on/off PNG previews were visually inspected as integration QA.

Exact original oracle: Allied-disc GAME.EXE, embedded 1.08, SHA-256:
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
No original-game recording, full actor-arena/ordered-write audit or whole-frame
comparison has been made.

Reports: private/static-light-report.json and private/static-light-sanitize-report.json.
Original expectations/owned inputs: private/static-light/; probes/disassembly: private/lights/.
Native previews: build/static-light-light-on.png, build/static-light-light-off.png,
and build/static-light-{tank,dim,blue,cliff}.ppm. All are ignored. Reports pin original,
native, data and input identities; cached replay also pins the expectations file.
The sanitizer build/replay and retained oracle commands are in README.

## Boundaries and next work

Pinned redalert2-recomp material supplied no static-source formula. YRpp headers
supplied naming hypotheses; base source/detail/placement/terrain decisions were
independently verified. No upstream/generated code was incorporated or runtime
adopted. No proprietary content is tracked or shipped. Source discs/installations
and outpost2-native remain untouched. No Xcode license/global tool change, Windows
host setup, public release or publication occurred.

**Recommended next bounded slice: Rhino cell-to-house converter association.**
Recover which converter the original healthy actor selects and how its inputs/cache
invalidate when crossing this light's radius. Use a bounded actor/type/house fixture,
preserve existing source/cell/pixel oracles, and retain fixed visibility. Do not
assume our current-cell-to-player-palette adapter is the original call path.
STATIC_LIGHT.md specifies exact future Windows fields/frames to measure.

Full shadow keys/invalidation/sharing, global compressed-pool lifetime, actor
staging, player-house ownership, fog, general dynamic lighting, status/ramp depth,
scenery, animated poses and full match ordering remain open. General pathfinding,
combat, economy, AI, campaigns, multiplayer, audio, original saves and Yuri's Revenge
remain deferred to subsequent milestones.

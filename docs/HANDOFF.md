# Handoff — milestone 6: original indexed voxel raster

October 10, 2026. Ivalice, Apple Silicon macOS 26.6.2.
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Baseline: `a6b49b9`, milestone 5; earlier milestones remain in Git history.
Read [RASTER.md](RASTER.md) for new evidence and limitations,
[PRESENTATION.md](PRESENTATION.md) for shade/palette primitives, and
[CURVES.md](CURVES.md), [MOVEMENT.md](MOVEMENT.md),
[TIMING_TARGETING.md](TIMING_TARGETING.md) and [RECOVERY.md](RECOVERY.md)
for simulation behavior and the pinned original identity.

## What works now

The visible Rhino is rendered from original compressed voxel spans into indexed
scratch buffers. Cube meshes and triangle coverage have been removed. The body,
turret and barrel use their original VXL/HVA assets, with recovered flat pose,
camera, matrix arithmetic, lighting setup, traversal and crop behavior.

Rendering uses the original **32 heading bins**, while simulation keeps its fine
16-bit facing angles. The camera and pose rotations use the original trig lookup,
not library sin/cos. Packed X/Y carries, float32 stores, signed truncation and
forward/reverse span decoding are preserved. The existing palette and depth
primitives remain in use. Simulation code is unchanged.

The original section buffers match exactly for the tested inputs. Their placement
on the map, zoom, terrain/part depth composition, player color handling, map-light
selection, shadows and full cache lifetime remain adapters. This is a stronger
rasterization boundary, not whole-screen or full-game fidelity.

## Try it

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./test.command --data-dir "$PWD/private/game"
```

Close an older prototype first. All owned data and the new raster-data file are
already prepared here. For a fresh checkout after importing the legitimate disc:

```sh
python3 tools/prepare_direction_data.py --exe private/disc-allied/game.exe
python3 tools/prepare_render_data.py --exe private/disc-allied/game.exe
python3 tools/prepare_raster_data.py --exe private/disc-allied/game.exe
```

--direction-data, --render-data and --raster-data select other private copies.
Preparation rejects unknown source hashes, source-tree writes and different
existing output; repeating it for identical data is safe. Runtime hashes all
prepared files. The game still reads only track data directly from GAME.EXE and
never executes original code. No dependency or global toolchain change was needed.

Controls are unchanged: left-click selects; right-click supplies a direct route;
Ctrl-right-click appends a waypoint. S finishes the committed track at capped
stop speed. Q/E request a body turn; A/D or Shift-right-click manually aim the
turret. New movement restores automatic aiming. Space pauses, R resets, H centers,
arrows pan, wheel zooms, [ / ] changes speed, and Escape quits.

## Verified evidence

- **128 pose cases** compare original flat drive, relative turret and camera matrix
  bits, including heading boundaries and wrap. The original flat heading key is
  checked as well.
- **192 matrix products and 192 full lighting setups** match original outputs.
- **192 complete 256×256 indexed buffers** match the original by full-buffer SHA-256,
  together with exact projected-corner bits, traversal choice and crop fields.
  All 32 headings of all three Rhino parts, reversed views, fractional translations
  and all eight traversal choices are covered.
- Earlier **125,073** facing/movement/timing comparisons and **8,568** presentation
  cases (312,208 values) still pass.
- **82 synthetic C++ checks**, two disc-reader tests and four preparation-safety
  tests pass. New checks cover retained spans, heading ties, raster-data rejection,
  a synthetic voxel footprint/crop, scratch bounds and source-pointing export links.
- Owned-data rendering, independent body/turret headings, movement and cliff
  occlusion pass. The current static cliff fixture at cell (51,76), elevation 4,
  shows 7,938 visible tank pixels versus 9,297 without terrain depth. This is native
  integration evidence, not a navigable route or original-screen comparison.
- The 170-frame SDL control regression and default-speed real-clock smoke pass.
- ASan/UBSan headless and owned-data integration pass; **704 cached original
  pose/product/light/frame expectations** pass through the instrumented runner.
- Source audit, Python syntax and diff checks pass. No original data or binary is
  tracked. Native report hashes match the tested final binaries.

The original VXL loader uses explicit read-only file and allocation fixtures.
No service callbacks occur during the pose/render pipeline. Instruction bytes are
unchanged. The oracle executes full section preparation/flush/raster routines,
but uses listed blocks for turret/camera setup; it does not execute the complete
Unit actor renderer or original cache manager. Details and addresses are in RASTER.md.

```sh
build/tools-env/bin/python tests/compare_raster.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/raster
sips -s format png build/raster-tank.ppm --out build/raster-tank.png
./run.command --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

All earlier oracle and sanitizer build commands remain in README. Unicorn is
research-only and requires JIT access; SDL tests require the Mac window server.
Python and Unicorn are not dependencies of the native application.

## Private data and reports

private/derived/raster-data.bin contains 41,312 bytes of original traversal/trig
metadata and constants; its full hash is documented in RASTER.md. Direction and
render data from previous milestones remain unchanged. All are user-owned derived
content and must never be distributed.

The raster oracle exports the owned VXL/VPL files to private/raster/assets/ without
changing the source. It refuses source-tree destinations, symlinks and different
existing files. Original buffers, traces, disassembly and probes remain ignored
under private/raster/. Reports are private/raster-report.json and
private/raster-sanitize-report.json; earlier reports retain their existing names.
The sanitizer report records the cached expectation and original report hashes.

No third-party implementation was incorporated. YRpp VXL declarations were layout
leads only, independently verified through the base loader. Source media, supplied
installations and outpost2-native were left unchanged. No remote or publication
was created. Only Apple Silicon macOS has been tested; this is still a development
binary linked to installed Homebrew libraries.

## Remaining work and next milestone

The bounded raster is lit, single-section, and uses original dispatch 4/5 with
internal voxel Z disabled. Other dispatch variants, arbitrary oversize geometry,
unlit voxels, multi-section ordering, slopes, rocking, nonzero turret offsets and
barrel pitch remain unrecovered. The runtime's last-result cache is an explicit
native cache, not a reconstructed original cache manager.

The next recommended bounded milestone is **original terrain/world depth and the
final unit blit/composition path**. Trace the world depth baseline and final Unit
blit (including the path from 0x6C7BFA to 0x49EF70), preserve the indexed-buffer
oracle, and replace the auxiliary terrain/part depth adapter with verified inputs.
Then recover original part/cache lifetime and shadows. RASTER.md lists precise
original-game captures needed to constrain final composition.

General pathfinding, blocked-cell occupation, short/special drive tracks, scenery,
animated water, original UI, audio, combat, economy, AI, campaigns, multiplayer,
original save compatibility and Yuri's Revenge remain deferred. No full-game or
whole-screen parity claim follows from this milestone.

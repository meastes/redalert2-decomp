# Handoff — milestone 5: lighting and terrain depth

October 10, 2026. Ivalice, Apple Silicon macOS 26.6.2.
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Baseline: `b2a5617`, milestone 4. Earlier milestones remain in Git history.
Read [PRESENTATION.md](PRESENTATION.md) for the new evidence and boundaries,
[CURVES.md](CURVES.md), [MOVEMENT.md](MOVEMENT.md) and
[TIMING_TARGETING.md](TIMING_TARGETING.md) for simulation recovery, and
[RECOVERY.md](RECOVERY.md) for the exact supplied executable identity.

## What works

The native prototype still loads the original map and one Rhino, supports selection,
independent body/turret turns, ordinary curved movement, waypoint queues, changed
orders and recovered skirmish pacing. Simulation code is unchanged this milestone.

The renderer now uses original normal tables per VXL section, recovered double-light
shading, the original voxels.vpl lookup and recovered RGB565 palette conversion.
A consequential recovery detail is the original table-quantized square root used
for lighting normalization; substituting std::sqrt produced a tested shade error.
Fixed brightness by cube face is gone.

Terrain and vehicle pixels now share a depth buffer using the recovered transparent
comparison/store operation. Foreground terrain can hide part of the tank. The
camera, light/view transforms, map-light integration, world-to-depth mapping,
triangle rasterizer and approximate shadow remain explicitly labeled adapters.
This milestone verifies presentation primitives, not original full-frame output.

## Build, run and controls

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./test.command --data-dir "$PWD/private/game"
```

Close an older prototype first. The new render-data file is already prepared here.
On a fresh checkout with the owned files imported, prepare both private data files:

```sh
python3 tools/prepare_direction_data.py --exe private/disc-allied/game.exe
python3 tools/prepare_render_data.py --exe private/disc-allied/game.exe
```

The tools are idempotent for identical output, reject unknown executable hashes,
refuse writing inside the source installation, and refuse replacing different
existing data. The native reader hashes the prepared files again. Use
--direction-data and --render-data for other private locations. No new game file,
dependency, global toolchain setting or Xcode license acceptance is required here.

Left-click selects; right-click supplies a direct route to the clicked cell;
Ctrl-right-click appends a waypoint. S finishes the committed track at the recovered
capped stop speed. Q/E defer a manual body turn until that track finishes; A/D or
Shift-right-click manually aim the turret. A new movement order restores automatic
destination aiming. Space pauses, R resets, H centers, arrows pan, wheel zooms,
[ / ] changes speed and Escape quits. The stock Rhino still finishes a committed
curve before following a replacement route, as verified in milestone 4.

## Verification completed

- **8,568 presentation cases / 312,208 matching primitive values**: 49,152 normal
  shade bytes, 245,760 RGB565 palette entries, all 8,192 supplied VPL lookups and
  9,104 depth-span outputs. Original instruction bytes are unchanged; no APIs or
  environment services are stubbed in this suite. See PRESENTATION.md for the
  supplied-data boundaries and scalar RGB565 branch selection.
- Existing **125,073 original/native comparisons** pass: 48,240 curves, 30,608
  movement, 29,627 timing/targeting and 16,598 facing comparisons.
- **75 synthetic C++ checks**, two disc-reader tests and three preparation-safety
  tests pass. These cover malformed data, transparency/depth ties and wrapping,
  normal bounds, palette rows, FP restoration and source-tree write prevention.
- Owned-data load/render/movement checks and eight independent body/turret heading
  renders pass. A static cliff fixture at cell (51,76), elevation 4, shows 8,316
  visible tank pixels versus 9,639 without terrain depth. This diagnostic pose
  establishes native integration only, not a navigable route or original parity.
- The 170-frame SDL input regression and default-speed real-clock smoke pass.
- ASan/UBSan headless and owned-data checks pass; all new presentation cases also
  pass against the instrumented native runner and original routines.
- Source audit, Python syntax and diff checks pass. No original assets, tables,
  executables, disassembly, previews or research environments are tracked.

Commands for the new oracle and visual integration:

```sh
build/tools-env/bin/python tests/compare_presentation.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/presentation
sips -s format png build/presentation-tank.ppm --out build/presentation-tank.png
sips -s format png build/presentation-cliff.ppm --out build/presentation-cliff.png
./run.command --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

All earlier oracle and sanitizer build commands remain in README. Unicorn is
research-only and needs a JIT-capable context; SDL tests need the Mac window server.
No Windows executable, Python or Unicorn runs inside the native game.

## Data and evidence boundary

The runtime continues to read only **track data** directly from hash-checked
GAME.EXE. The added normal/square-root data is prepared separately as
private/derived/render-data.bin (69,944 bytes). It is legitimate user-supplied,
derived content and must never be distributed. Original voxels.vpl is read from
the archives without modifying them. Its research export also protects the source
installation and refuses overwriting different data.

Local reports:

- private/presentation-report.json and private/presentation-sanitize-report.json
- private/curves-report.json, private/movement-report.json
- private/timing-targeting-report.json, private/recovery-report.json

Reports record source/native hashes; the presentation report also identifies the
VPL and prepared data. Disassembly/probes/diagnostic vectors remain under
private/presentation/. The earlier private/derived/render-data-initial.bin is
unused; the active complete file is private/derived/render-data.bin. New public
reference inspections are documented in THIRD_PARTY.md; no third-party code or
new dependency was incorporated this milestone. Source media/installations and
outpost2-native were left unchanged. No remote, publication or hosting was created.

## Remaining approximations and next work

The complete original Unit DrawVoxel matrix, cache and rasterizer chain is not
reconstructed. Neither are exact light/view transforms, per-cell LightSources,
player ColorScheme remapping, palette animation, original TMP depth placement,
shadow rendering or full-image composition. The visible improvement and native
cliff test are not evidence of pixel parity. PRESENTATION.md specifies the precise
original-game captures needed to constrain those remaining boundaries.

Routing, sampled clearance, manual controls and target lifetime remain adapters.
General pathfinding, blocked-cell occupation, short/special drive tracks, ramps,
scenery, animated water, audio, combat, economy, AI, campaigns, multiplayer,
original save compatibility and Yuri's Revenge remain deferred. Only Apple Silicon
macOS has been tested; the current binary requires installed Homebrew libraries.

The recommended next bounded milestone is **the original voxel transform and
rasterizer path**, starting from Unit setup at 0x6C7900 and the base drawing chain.
Preserve the new kernel oracle and existing movement suites. Recover cache keys,
model-to-screen transforms and exact coverage before claiming original tank pixels;
then connect the original terrain depth baseline to replace its current adapter.

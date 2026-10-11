# Handoff — milestone 7: ordinary world composition

October 11, 2026. Ivalice, Apple Silicon macOS 26.6.2 (25G83).
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Baseline: `4f8a099`, milestone 6; prior milestones remain in Git history.
Read [COMPOSITION.md](COMPOSITION.md), [RASTER.md](RASTER.md),
[PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md)
and [RECOVERY.md](RECOVERY.md) before continuing.

## What works

The native prototype loads the original map and Rhino, selects it, turns body/turret,
follows original ordinary drive curves, accepts waypoints and changed orders, and
uses recovered skirmish pacing. Simulation is unchanged this milestone.

The renderer now uses recovered ordinary world projection, TMP depth and final
unit composition. It composes unzoomed RGB565/depth/alpha planes before host zoom.
The auxiliary voxel depth plane and quarter-pixel depth adapter are removed.
Terrain writes depth and accepts ties; units read depth, reject ties and leave it
unchanged. Barrel/turret painting order switches with the original turret direction
branch. Indexed voxel coverage, pose matrices and prior shade/palette recovery
remain intact.

This is a bounded ordinary composition path. Lighting-source integration, special
status/ramp depth overrides, shadows, UI/input inversion, zoom and full actor/cache
lifetime remain adapters. Whole-game and whole-screen parity are not established.

## Build, run and controls

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./test.command --data-dir "$PWD/private/game"
```

Close an older running prototype first. No new data preparation or dependency is
needed; the existing owned files and hash-checked direction/render/raster data
are prepared here. A fresh checkout still uses the three preparation commands in
README after importing a legitimate installation. --data-dir and RA2_DATA_DIR
select original files; --direction-data, --render-data and --raster-data select
private derived files. Runtime GAME.EXE access stays track-data only.

Left-click selects; right-click supplies a direct route; Ctrl-right-click appends
waypoints. S finishes the committed track using original capped stop speed.
Q/E request a body turn, A/D or Shift-right-click manually aim the turret, and a
new move restores automatic aiming. Space pauses, R resets, H centers, arrows pan,
wheel zooms, [ / ] changes speed, and Escape quits. These controls remain adapters.

## Verification completed

- **424 new original/native cases** pass: 256 world projections, 40 part-order
  boundaries, 8 healthy flat depth adjustments, 96 complete clipped unit surfaces,
  and 24 complete TMP surfaces across all six present subtiles in three owned
  clear/cliff/slope templates. RGB565 and depth-plane hashes match.
- Existing **125,073** movement/facing/timing comparisons pass.
- Existing **8,568 presentation cases / 312,208 values** pass.
- **192 complete indexed voxel buffers**, 128 pose cases, 192 matrix products and
  192 lighting setups remain exact against their original routines.
- **92 synthetic C++ checks**, two disc-reader tests and five preparation/export
  safety tests pass. New cases include depth ties, opaque palette zero, unchanged
  unit depth, alpha divisor, height threshold, relative clip origin and source links.
- Owned-data loading/rendering, independent headings, movement, curved waypoints,
  and partial cliff occlusion pass. The new static diagnostic pose at cell (51,72),
  elevation 4 and local fraction 0.1 shows 678 of 1,033 logical tank pixels visible;
  the old auxiliary-depth fixture is superseded. This proves native integration,
  not an original-game screenshot comparison or navigable route.
- The 170-frame SDL input regression and default-speed real-clock smoke pass.
- ASan/UBSan headless and owned-data checks pass; all 424 cached original composition
  and 704 indexed-raster expectations pass through the instrumented runners.
- Source audit, Python syntax and diff checks pass. Report hashes identify the final
  native binaries. No original data, extracted content, previews or research are tracked.

The new oracle executes complete original buffer-surface routines and real original
BSurface lock/stride/bounds methods. Its TMP file getter, alpha-cache data and palette
are explicit supplied inputs; part drawing is recorded at the dispatch boundary.
The healthy depth helper uses isolated flat map/tile-dimension services. Original
instruction bytes are unchanged. See COMPOSITION.md for precise boundaries.

```sh
build/tools-env/bin/python tests/compare_composition.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/composition
sips -s format png build/composition-cliff.ppm --out build/composition-cliff.png
./run.command --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

All earlier differential and sanitizer build commands remain in README. Unicorn
is research-only and needs JIT access; SDL tests need the Mac window server.
Python, Unicorn and Windows code are not runtime dependencies of the native game.

## Data, evidence and limitations

Research templates are exported read-only to private/composition/assets/. Source-tree
writes, symlinks and replacement of differing data are refused. Raw original files,
probes, disassembly, vectors and expected outputs remain ignored. New reports are
private/composition-report.json and private/composition-sanitize-report.json; prior
reports retain their names. The sanitizer report records cached expectation and
original report hashes. Existing prepared lookup-data files are unchanged.

No public reference code was incorporated. Tactical/Surface/BlitterFlags declarations
were naming leads, with behavior independently recovered from the pinned base binary.
Source discs/installations and outpost2-native were left unchanged. No Xcode license
was accepted, no global tool selection changed, and DEVELOPER_DIR remains honored.
No remote, hosting or publication was created. Only Apple Silicon macOS is tested;
the development binary still links installed Homebrew libraries.

The checked profile is a healthy flat Rhino, normal lit indexed buffers, ordinary
RGB565/alpha Z-read unit blits and depth-enabled TMP draws. Ramps/bridges/tall-neighbor
and status depth adjustments, special blits, animated/variant terrain, full match
draw ordering, per-cell LightSources, player ColorScheme remapping, original shadows,
visibility and cache lifetime remain outside the claim.

The recommended next bounded presentation milestone is **original voxel shadows
and player ColorScheme remapping**, preserving all current oracles. Trace their base
paths and verify isolated outputs before extending the visible app. COMPOSITION.md
also lists exact original-game captures needed to constrain actor/light/cache
integration and broader whole-screen composition.

General pathfinding, combat, economy, AI, campaigns, multiplayer, audio, original
save compatibility and Yuri's Revenge remain deferred.

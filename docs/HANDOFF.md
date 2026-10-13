# Handoff — milestone 8: voxel shadows and player colors

October 12, 2026. Ivalice, Apple Silicon macOS 26.6.2 (25G83).
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Baseline: `bc6b772`, milestone 7; prior milestones remain in Git history.
Read [SHADOW_COLOR.md](SHADOW_COLOR.md), [COMPOSITION.md](COMPOSITION.md), [RASTER.md](RASTER.md),
[PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md)
and [RECOVERY.md](RECOVERY.md), plus [REFERENCES.md](REFERENCES.md), before continuing.

## Public reference process

October 11, 2026: redalert2-recomp and pcrecomp are now recorded at their inspected
commits in REFERENCES.md and THIRD_PARTY.md. AGENTS.md requires consulting relevant
entries before subsystem recovery and documenting each lead's verification against
our executable. These projects can accelerate discovery and supply reviewed authored
tooling, but do not replace the original oracle, readable C++ implementation or
native arm64 architecture. No upstream code was incorporated, dependency added,
fork created or upstream build/test run. This process remains in force.
Milestone 8 consulted the pinned voxel/shadow/cache sources and recovered the
corresponding base-disc routines independently; SHADOW_COLOR.md records the
reference hypotheses and exact-binary verification.

## What works

The native prototype loads the original map and Rhino, selects it, turns body/turret,
follows original ordinary drive curves, accepts waypoints and changed orders, and
uses recovered skirmish pacing. Simulation is unchanged this milestone.

The temporary ellipse is replaced by projected original occupied-column shadows.
The original integer HSV conversion and ColorScheme ramp replace palette indices
16–31 before RGB565 conversion. Body/turret/barrel share the chosen color scheme.
`--player-color NAME` selects a rules.ini named color, default DarkRed; C cycles
the supplied entries. Names are case-insensitive and unknown names are rejected.

The renderer now uses recovered ordinary world projection, TMP depth and final
unit composition. It composes unzoomed RGB565/depth/alpha planes before host zoom.
The auxiliary voxel depth plane and quarter-pixel depth adapter are removed.
Terrain writes depth and accepts ties; units read depth, reject ties and leave it
unchanged. Barrel/turret painting order switches with the original turret direction
branch. Indexed voxel coverage, pose matrices and prior shade/palette recovery
remain intact.

This is a bounded ordinary composition path. Lighting-source integration, house
palette assignment, special status/ramp depth overrides, UI/input inversion, zoom
and full actor/cache lifetime remain adapters. The native shadow stencil is assembled
from the three lit part buffers and only the body generates a shadow; that staging
and selection are adapters, not complete actor recovery. Whole-game and whole-screen
parity are not established. Windows host setup/testing is deferred at the user's request.

## Build, run and controls

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
# Or choose a different supplied named scheme:
./run.command --player-color DarkBlue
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
wheel zooms, [ / ] changes speed, C cycles colors, and Escape quits. These controls
and color-selection policies remain adapters; no house-ID association is claimed.

## Verification completed

- **9,812 new original/native cases** pass: 6,912 HSV conversions, 2,323 complete
  palette ramps, 64 shadow offsets, 128 flat shadow poses, 288 complete 256×256
  shadow masks and 97 complete clipped RGB565/depth shadow surfaces. This includes
  all supplied named colors and every possible RGB565 half-mask input. Shadow blits
  preserve depth. The instrumented runner passes all 9,812 cached expectations too.
- Existing **424 original/native composition cases** pass: 256 world projections, 40 part-order
  boundaries, 8 healthy flat depth adjustments, 96 complete clipped unit surfaces,
  and 24 complete TMP surfaces across all six present subtiles in three owned
  clear/cliff/slope templates. RGB565 and depth-plane hashes match.
- Existing **125,073** movement/facing/timing comparisons pass.
- Existing **8,568 presentation cases / 312,208 values** pass.
- **192 complete indexed voxel buffers**, 128 pose cases, 192 matrix products and
  192 lighting setups remain exact against their original routines.
- **105 synthetic C++ checks**, two disc-reader tests and six preparation/export
  safety tests pass. New cases cover integer HSV endpoints, remap boundaries, FP
  restoration, two-pixel shadow columns, stencil suppression, safe bounds, shadow
  depth ties and RGB565 halving, plus protected research exports.
- Owned-data loading/rendering, independent headings, movement, curved waypoints,
  and partial cliff occlusion pass. The retained static diagnostic pose at cell (51,72),
  elevation 4 and local fraction 0.1 shows 678 of 1,033 logical tank pixels visible;
  the old auxiliary-depth fixture is superseded. This proves native integration,
  not an original-game screenshot comparison or navigable route.
- Owned-data diagnostics pass for visible shadows, three distinct color frames,
  invalid-color preservation and unchanged simulation. Private previews inspected
  for integration only; no original-game observations or screenshot parity claimed.
- The 170-frame SDL input regression now includes color cycling and still passes.
  The speed-3 real-clock smoke passes: 21 updates in 1,002 ms on this Mac.
- ASan/UBSan headless and owned-data checks pass. Original presentation, raster and
  composition suites were also rerun with instrumented native runners and pass.
- Source audit, Python syntax and diff checks pass. Report hashes identify the final
  native binaries. No original data, extracted content, previews or research are tracked.

The new oracle runs the original HSV function, ColorScheme copy/ramp prefix,
light offset, flat Drive shadow pose, shadow projection/plot/crop and complete
shadow blit. It uses the existing VXL file/allocation fixtures, a flat map getter
and real BSurface methods, with explicit stencil/pixel/depth inputs. The ColorScheme
prefix stops before allocating LightConvert. Original instruction bytes are unchanged.
See SHADOW_COLOR.md for the domains and fixture/cache details; COMPOSITION.md retains
the ordinary unit/TMP oracle boundaries.

```sh
build/tools-env/bin/python tests/compare_shadow_color.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/shadow-color
sips -s format png build/shadow-color-blue.ppm --out build/shadow-color-blue.png
./run.command --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

All earlier differential and sanitizer build commands remain in README. Unicorn
is research-only and needs JIT access; SDL tests need the Mac window server.
Python, Unicorn and Windows code are not runtime dependencies of the native game.

## Data, evidence and limitations

New research inputs are exported read-only to private/shadow-color/assets/. Source-tree
writes, symlinks and replacement of differing data are refused. Raw original files,
probes, disassembly, vectors and expected outputs remain ignored. New reports are
private/shadow-color-report.json and private/shadow-color-sanitize-report.json;
prior reports retain their names and were refreshed by the passing suites.
The new sanitizer report pins the cached expectations and source/input hashes.
Existing prepared lookup-data files are unchanged.

No public reference code was incorporated. The pinned recompilation project and
YRpp declarations supplied leads; behavior was independently recovered and tested
against the pinned base binary. See REFERENCES.md and THIRD_PARTY.md.
Source discs/installations and outpost2-native were left unchanged. No Xcode license
was accepted, no global tool selection changed, and DEVELOPER_DIR remains honored.
No remote, hosting or publication was created. Only Apple Silicon macOS is tested;
the development binary still links installed Homebrew libraries.

The checked profile is a healthy flat Rhino, normal lit indexed buffers, ordinary
RGB565/alpha Z-read unit blits, depth-enabled TMP draws, explicit player ramps and
single-section occupied-column shadows. Ramps/bridges/tall-neighbor
and status depth adjustments, special blits, animated/variant terrain, full match
draw ordering, per-cell LightSources, house palette association, type/shadow selection,
full indexed staging, visibility and cache lifetime remain outside the claim.

The recommended next bounded presentation milestone is **actor staging and shadow
cache/selection decisions**, preserving all current buffer oracles. Trace the
original callers and isolate their dispatch/state boundary before extending runtime
behavior. House palette association and map LightSources can follow as separate
bounded questions. SHADOW_COLOR.md lists exact future original-game captures for
shadow extent, suppression, terrain masking, remap, stop/turn and camera changes.
No Windows setup or original-game run is needed to reproduce current routine tests.

General pathfinding, combat, economy, AI, campaigns, multiplayer, audio, original
save compatibility and Yuri's Revenge remain deferred.

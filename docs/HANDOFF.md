# Handoff — milestone 9: indexed staging and shadow cache decisions

October 12, 2026. Ivalice / Apple Silicon macOS. Project:
`/Volumes/Lesalia/Code/redalert2-native`.
Milestone 8 was committed as **78333ac — Recover voxel shadows and player color remapping**.
Milestone 9 is the subsequent, verified implementation in this commit. Read [STAGING.md](STAGING.md),
[SHADOW_COLOR.md](SHADOW_COLOR.md), [COMPOSITION.md](COMPOSITION.md),
[RASTER.md](RASTER.md), [PRESENTATION.md](PRESENTATION.md), [CURVES.md](CURVES.md),
[MOVEMENT.md](MOVEMENT.md), [TIMING_TARGETING.md](TIMING_TARGETING.md),
[RECOVERY.md](RECOVERY.md) and [REFERENCES.md](REFERENCES.md) before continuing.

## What works

The native prototype loads the original map and Rhino, selects it, turns body and
turret independently, follows ordinary original drive curves, accepts waypoints and
changed orders, and uses recovered skirmish pacing. Simulation is unchanged.

Body/turret/barrel now assemble on a 256×256 indexed staging plane through the
original one-shade theater converter. TEMPERAT.PAL is separate from ISOTEM.PAL
terrain lighting and UNITTEM.PAL player colors. Directional part order, the center
anchor, transparent source-zero behavior, nonzero-to-zero erasure and the unusual
dirty union are preserved. A single final RGB565 world blit applies player remap,
alpha and read-only terrain depth; projected body shadows follow that unit blit.

The original shadow wrapper's successful cache decisions now have readable native
code: suppression, signed keys, -1/absent/disabled bypass, hot lookup, sorting,
miss/build guard, insertion and cached draw. Native logical vectors and a per-renderer
flat-heading identity are explicit adapters for original pool storage/actor lifetime.
NoShadow/DisableShadowCache overrides are respected in the bounded HTNK profile;
alternate shadow selection is refused. `--player-color NAME` and C still select/cycle
supplied schemes as host controls. No dependency or data-preparation file was added.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command --player-color DarkBlue
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_staging.py --exe private/disc-allied/game.exe
build/native/presentation-check private/game build/staging
./run.command --speed 3 --timing-smoke-test
python3 tools/audit_source.py
```

The owned installation and three hash-checked derived table files are prepared on
this Mac. A fresh checkout requires the importer/preparation steps in README and
legitimate user-supplied files. Runtime GAME.EXE access stays track-data only and
never executes original instructions. --data-dir/RA2_DATA_DIR and the three derived
data overrides remain available. The development executable links installed
Homebrew libraries. Only Apple Silicon macOS is tested.

Left-click selects; right-click routes; Ctrl-right-click appends a waypoint; S
finishes the active original track at capped stop speed. Q/E turns the body;
A/D or Shift-right-click aims the turret; a new move restores automatic aiming.
Space pauses, R resets, H centers, arrows pan, wheel zooms, [ / ] changes speed,
C cycles player colors, and Escape quits. These controls, conservative sampled
clearance and direct routing remain adapters. Original UI/pathfinding is absent.

## Verification completed

- **2,600 new original/native behavior cases** pass (2,603 protocol results with
  three cache resets): 12 complete indexed converters, 518 dirty unions, 128
  complete indexed blits, 128 complete final RGB565/depth surface copies, 128
  complete assembled unit/staged-shadow/world buffers, and 1,686 full successful
  shadow wrapper/index decision/state comparisons. See STAGING.md for domains.
- The converter, actual byte blitter and complete surface-copy routines execute
  unchanged original instructions. Assembled cases run actual owned parts and
  original pose/lighting/raster/shadow kernels on supplied palettes/alpha/depth.
  The full shadow wrapper uses explicit type/render/snapshot/cached-draw services;
  comparator/qsort/search/index writes and recursive lookup are original execution.
  Snapshot encoding/pool/failure recovery are not falsely counted as verified.
- Earlier **125,073 movement/facing/timing/curve comparisons** pass: 16,598 facing,
  30,608 movement, 29,627 timing/targeting and 48,240 curves.
- Earlier **8,568 presentation cases / 312,208 values**, 128 poses, 192 matrix
  products, 192 lighting setups, **192 full indexed buffers**, **424 composition
  cases** and **9,812 shadow/color cases** pass.
- **123 synthetic C++ checks**, two disc-reader tests and seven preparation/export
  tests pass. New checks cover staging erasure/anchor/clear/union/bounds and cache
  suppression, build guards, signed keys, hot lookup, bypass and growth.
- Owned-data tests pass for independent headings, player colors, visible shadows,
  movement and curves. Warm-cache repeated frames do not rebuild; fresh miss and
  forced bypass produce equal frames from identical staged input. The diagnostic
  cliff fixture retains 678/1,033 visible tank pixels at (51,72), elevation 4.
- The final **170-frame SDL input regression** and real-clock speed-3 smoke pass.
- **ASan/UBSan** headless/owned-data checks pass; instrumented staging and retained
  shadow/color runners pass all identity-checked original expectations.
- Source audit, Python syntax, Markdown links and diff checks pass. The native
  executable is Mach-O arm64; no original data, derived tables, binaries or raw
  research are tracked. Private native previews were inspected for integration.

Original identity remains base Allied-disc GAME.EXE, embedded version 1.08, SHA-256
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
No retail patch/YR equivalence is inferred. Original-game observations remain
unperformed; isolated differential evidence does not establish whole-screen parity.

Research reports: private/staging-report.json and private/staging-sanitize-report.json.
Inputs/expectations/buffers: private/staging/; disassembly/probes: private/presentation9/.
Final report hashes identify native runners and input/derived files. Prior reports
were refreshed by passing regression suites. Cached instrumented replay pins its
expectations file; commands are in README/STAGING.md. Unicorn requires research JIT
access; SDL requires the Mac window server. Neither is an original-code runtime.

## Boundaries and next work

The public reference workflow remains in force. Milestone 9 consulted pinned
redalert2-recomp voxel/staging/shadow/cache and testing documentation, rechecked the
license/generated-code exclusion, and verified the corresponding base routines.
No public code was incorporated; no fork or upstream build/runtime was adopted.
Source discs/installations and outpost2-native were not modified. No Xcode license
was accepted, global tool selection changed, remote host configured or publication
created. Windows setup remains deferred at the user's request.

Map-light-to-alpha/tint/elevation inputs and LightSources, house-ID palette choice,
actor shadow/type selection, full cache key seeds/invalidation/sharing, original
compressed pool eviction/allocation recovery, lit-part host-cache lifetime,
visibility, status/ramp depth branches, scenery, animated poses, zoom/input/UI and
full match draw ordering remain open. Clearing all staging each frame is a native
lifetime adapter; original actors clear their saved dirty region after shadows.
The normal single-section/single-frame flat Rhino is the supported visible profile.

**Recommended next bounded milestone: map lighting inputs.** Trace and compare
original ambient/tint/elevation-to-alpha and LightSources at chosen flat cells,
then replace the present host lighting adapter only where verified. Preserve all
existing complete buffer/routine oracles. House palette association and full actor
cache keys can be independent later slices. STAGING.md records exact future Windows
measurements for turret changes/cold cache/panning and shadow invalidation.

General pathfinding, combat, economy, AI, campaigns, multiplayer, audio, original
save compatibility and Yuri's Revenge remain deferred.

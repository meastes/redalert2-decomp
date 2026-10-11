# Handoff — milestone 4: original curved tracks

October 10, 2026. Ivalice, arm64, macOS 26.6.2.
Project: `/Volumes/Lesalia/Code/redalert2-native`.

Earlier milestones are preserved in `d5bdc66`, `cd17eb8` and `0e6eb78`.
Read [CURVES.md](CURVES.md) for this milestone's evidence and boundaries,
[TIMING_TARGETING.md](TIMING_TARGETING.md) for pacing and bearings,
[MOVEMENT.md](MOVEMENT.md) for drive arithmetic, and [RECOVERY.md](RECOVERY.md)
for the exact executable identity and facing oracle.

## What works now

The native prototype loads the original map and Rhino, supports selection,
independent body/turret turns, recovered ordinary curved movement, waypoint queues
and changed orders while moving. The existing skirmish clock and quantized turret
bearings remain intact. Simulation, assets, rendering and SDL stay separate.

The core reads six ordinary point streams and 64 transition descriptors from the
hash-checked supplied GAME.EXE. It applies original track selection, one/two-cell
queue consumption, point facings, interpolation, arrival credit and stopping.
The application never executes original code.

A key recovery finding: **a stock Rhino completes its committed curve before
following a replacement route**. The original mid-curve switch is guarded by the
UnitType `Passive` field. The normal Rhino is non-passive; controlled tests also
exercise the enabled switch branch without claiming complete passive-unit behavior.

## Try it

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
```

Close an older running prototype first. The owned game files and separate direction
data are already prepared locally. The prototype remains an arm64 development
build linked to the installed Homebrew libraries, not a packaged app bundle.

- Left-click selects the tank. Right-click targets the clicked cell center along
  a direct route; Ctrl-right-click appends a waypoint. The yellow marker shows
  the final endpoint. The queue is limited to 23 pending cells.
- To see a compact curve, pause with Space, select the Rhino, right-click one cell
  north, then Ctrl-right-click one cell east of that destination. Resume with
  Space. A waypoint supplies a bend rather than requiring an intermediate stop.
- S finishes the active track at the original capped stop speed. A curved track
  can span two cells. Q/E defer a manual body turn until that track finishes.
- A/D or Shift-right-click manually aim the turret; a new move restores automatic
  destination aiming. R resets, H centers, arrows pan and the wheel zooms.
- [ / ] change game speed from 0 (slowest) to 6 (uncapped); default is 3.
  `./run.command --speed 5` selects an initial setting. Space pauses, Escape quits.

Direct routes take diagonal cells first, then the remaining axis. There is no
detour search. Clearance previews the actual curve with a sampled footprint,
including any committed active track. Rejected orders preserve the current move.
The controls and clearance policy are labeled adapters in the prototype.

## Verification completed

| Original-routine suite | Matched comparisons |
| --- | ---: |
| New ordinary curves, 304 traces | 48,240 |
| Existing movement, 144 traces | 30,608 |
| Timing and targeting | 29,627 |
| Facing | 16,598 |
| **Total** | **125,073** |

The curve suite covers every direction pair, stops, route replacement around
jump points, mixed routes, interpolation and the Passive guard. It compares exact
integer coordinates, track/index/accumulator state, headings, flags, endpoints
and queue prefixes against isolated original routines. Branch instrumentation
confirms fallback, one/two-cell consumption and actual enabled switch commits.
All address-based runs use the exact base executable hash in RECOVERY.md.

Original instruction bytes are unchanged. Flat-world map/admission/occupation,
neighbor-cell and mission services are explicit fixtures; supplied queues bypass
original pathfinding. Timing uses deterministic clock/Sleep services. These are
routine-boundary checks, not whole-game parity or original-performance recordings.

Additional regression checks pass:

- 59 synthetic C++ checks, two disc-reader tests and two preparation-safety tests.
- Owned-data map/terrain/tank load, rendering, straight movement and curved waypoint
  integration. Minimal runtime inputs also remain sufficient.
- A 170-frame SDL smoke through actual input/host code: selection, body/turret,
  movement, speed, pause, curved waypoints and a mid-curve replacement order.
- Real-clock smoke of the normal SDL loop at default speed; this verifies native
  liveness/pacing bounds, not original-machine throughput.
- ASan/UBSan headless tests and owned-data rendering/movement integration, plus
  all 48,240 cached curve states replayed through the instrumented native runner.
- Source audit and diff checks. Original data, binaries, disassembly and previews
  remain ignored. No new third-party source or dependency was incorporated.

```sh
./test.command
./test.command --data-dir "$PWD/private/game"
./run.command --speed 3 --timing-smoke-test
build/tools-env/bin/python tests/compare_original.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_movement.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_timing_targeting.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_curves.py --exe private/disc-allied/game.exe
python3 tools/audit_source.py
```

Unicorn needs a JIT-capable research context; SDL window tests need the Mac window
server. Neither Python nor Unicorn enters the game runtime. Sanitizer build
commands are in README. The inspect tool can save a mid-curve visual QA frame:

```sh
build/native/ra2-inspect private/game mp03t4.map build/preview.ppm
sips -s format png build/preview.ppm.curve.ppm --out build/curve.png
```

The image checks presentation integration only; it establishes no original pixel
fidelity. Reports live at `private/curves-report.json`,
`private/curves-sanitize-report.json`, `private/movement-report.json`,
`private/timing-targeting-report.json` and `private/recovery-report.json`.
They record native binary hashes. New local probes/disassembly/vectors are under
`private/curves/`; no extracted point streams or original instructions enter Git.

## Remaining approximations and next milestone

Mouse routing, sampled footprint clearance, queue replacement, coordinate-target
lifetime, manual input, native pause and display scheduling remain adapters.
The recovered core covers flat ordinary tracks for a healthy, unpromoted Rhino.
It does not cover short/special tracks, blocked-cell reactions, original occupation,
ramps, general route finding or full actor/mission behavior. Runtime support for a
Passive key does not establish arbitrary mod/unit support.

The timer is the foreground skirmish branch, not campaign/network timing or a
reconstructed match update order. Lighting, voxel normals, shadows, terrain/unit
occlusion and exact rasterization remain presentation approximations. Scenery,
audio, combat, economy, AI, campaigns, multiplayer, original saves and Yuri's
Revenge remain absent. Only Apple Silicon macOS is tested.

The recommended next bounded milestone is **original voxel lighting/palette
treatment and terrain/unit occlusion**. Preserve the movement oracles and pin
rendering evidence to this executable. If advancing navigation first, recover
blocked-cell admission/occupation and short-track selection before adding obstacle
navigation. CURVES.md and TIMING_TARGETING.md specify original-game observations
needed to validate the remaining command and target-lifetime boundaries.

Source discs/installations and the sibling Outpost 2 project were left unchanged.
No remote, public release or hosting was created. Do not accept Xcode licenses or
change global tool selection; `build.command` continues to honor DEVELOPER_DIR.

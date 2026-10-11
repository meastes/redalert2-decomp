# Handoff — milestone 3: skirmish timing and destination aiming

October 10, 2026. Ivalice, arm64, macOS 26.6.2.
Project: `/Volumes/Lesalia/Code/redalert2-native`.

Milestone 1 is preserved in `d5bdc66`; milestone 2 is preserved in `cd17eb8`.
Read [TIMING_TARGETING.md](TIMING_TARGETING.md) for the new evidence and limits,
[MOVEMENT.md](MOVEMENT.md) for drive recovery, and [RECOVERY.md](RECOVERY.md) for
the exact executable identity and facing oracle.

## What works now

The native prototype loads the original map and Rhino, supports selection and
bounded straight movement, and now applies the recovered foreground-skirmish
pacing policy. The original 16 ms coarse clock and speed-slider conversion replace
the fixed 15 Hz catch-up accumulator. Speed changes apply to the next frame timer;
late work does not produce a burst of missed simulation updates.

The turret uses the original quantized destination bearing while a movement target
is active, and body following after that coordinate target clears. Busy turrets
finish their current turns. Manual Shift-right-click aim uses the same recovered
bearing calculation, while remaining a temporary control override.

Every simulation update is rendered, including uncapped mode. The camera/UI can
also refresh during timer waits. That display scheduling is a native-host choice,
not a claim of original DirectDraw behavior or original-machine throughput.

## Try it

```sh
./build.command
./run.command
# Optional initial slider position:
./run.command --speed 5
```

Close an older running prototype first. Defaults are already prepared locally.
Use **[ / ]** to slow down / speed up. Positions run from 0 (slowest) through 6
(uncapped); the prototype defaults to 3. The current setting appears in the footer.

Left-click selects; right-click chooses the nearest eight-way clear movement ray,
1–23 cells. The yellow marker shows its actual endpoint. S finishes the active cell
at the recovered capped stop speed. Q/E request a body turn after that cell. A/D
or Shift-right-click manually aim the turret; a new move restores automatic aiming.
Space pauses, R resets, H centers, arrows pan and the wheel zooms.

## Data boundary

The runtime still reads only track data from the hash-checked original GAME.EXE.
It never executes it. Angle data is prepared separately into ignored private data:

```sh
python3 tools/prepare_direction_data.py --exe private/disc-allied/game.exe
```

This has already been done here. The command is idempotent for identical data,
refuses unknown source hashes, refuses output inside the source installation tree,
and never overwrites different existing output. Its generated file is
`private/derived/direction-data.bin`, validated again by the native reader's hash.
It must not enter Git or a distribution. No original lookup arrays are compiled
into the application. Python is needed for preparation/testing, not the game.

`run.command` selects the prepared local game folder even when options are supplied;
explicit `--data-dir` and `RA2_DATA_DIR` still take precedence. To launch from another
working directory, pass `--direction-data /absolute/path/to/direction-data.bin`.

## Verification

- **29,627 new original/native comparisons passed**: 756 timer cases, 616 complete
  skirmish waits, 6,361 bearings, 12,294 table-boundary inputs and 9,600 turret updates.
- **30,608 movement** and **16,598 facing** comparisons still pass: **76,833 total**.
- Timing comparisons use deterministic timeGetTime/Sleep test doubles and a
  presentation-service boundary. Targeting uses coordinate/weapon service fixtures.
  Original instruction bytes remain unchanged. See the recovery note for the exact
  boundaries; these are not whole-game or original-performance recordings.
- **51 synthetic C++ checks**, two disc-reader tests and two preparation-safety
  tests pass. They include pacing boundaries, pause/resume, FP-mode restoration,
  target clearing, derived-data hash rejection and source-tree protection.
- Mac SDL tests pass selection, destination movement, turret controls, speed keys,
  pause/resume and 90 rendered frames through the actual input/host code.
- Real-clock SDL smoke checks exercise the normal loop at slow, default, faster
  and uncapped settings. These check this prototype's pacing bound and liveness;
  measured throughput is not a fidelity claim about the original executable.
- AddressSanitizer/UndefinedBehaviorSanitizer headless tests and owned-data
  load/render/movement integration pass. These establish native safety/regression
  coverage, independently of the original-routine oracle.

Commands:

```sh
./test.command --data-dir "$PWD/private/game"
./run.command --speed 3 --timing-smoke-test
build/tools-env/bin/python tests/compare_original.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_movement.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_timing_targeting.py --exe private/disc-allied/game.exe
python3 tools/audit_source.py
```

Unicorn requires an authorized JIT-capable research context; SDL window tests need
the Mac window server. Neither Windows code nor Unicorn is a runtime dependency.

Local evidence is kept in `private/timing-targeting-report.json`,
`private/movement-report.json`, `private/recovery-report.json`, and the source
identity/import manifests. Reports contain hashes of the actual native test
executables. New disassembly/probes remain under `private/timing/`.

## Remaining approximations and next milestone

The timer is the **foreground skirmish branch**, not campaign/network scheduling,
background-focus behavior, Windows sleep accuracy, imported RA2.INI preferences,
or a reconstructed match update order. Native pause resumes with a fresh timer.
The simulation owns an optional target coordinate and clears it on stop/arrival;
original mission/actor lifetime and combat targeting are not implemented.

The existing flat-plane Rhino profile remains: healthy/unpromoted, neutral speed
multipliers, fixed terrain elevation and a supplied straight queue. Mouse ray
selection, conservative clearance and cell-boundary redirects are adapters.
Original curved tracks, route finding, ramps and collisions remain deferred.
Lighting, shadows, normals, occlusion and full scenery are still incomplete; audio,
combat, economy, AI, campaigns, multiplayer, saves and Yuri's Revenge remain absent.
Only Apple Silicon macOS has been tested.

The next recommended bounded milestone is **original curved-track transitions and
changed orders while moving**, preserving these oracles. Start from the track-jump
branch near `0x4A1730`, the owned additional track data and an explicit supplied-route
fixture. Keep general pathfinding separate. Alternatively, voxel lighting/occlusion
can be a separate presentation milestone. TIMING_TARGETING.md includes precise
original-game observation requests for broader timing and target-lifetime parity.

All original media, derived content, binaries, environments and reference clones
remain ignored. No remote or publication was created. Source images/installations
and the sibling Outpost 2 project were left unchanged.

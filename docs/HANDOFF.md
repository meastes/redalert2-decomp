# Handoff — milestone 2: original straight-track movement

October 10, 2026. Ivalice, arm64, macOS 26.6.2.
Project: `/Volumes/Lesalia/Code/redalert2-native`.

The tested milestone 1 was committed as **`d5bdc66`** before this work. Its source,
recovery notes and handoff remain available in that commit. Current movement
recovery is documented in [MOVEMENT.md](MOVEMENT.md); original executable identity
and the unchanged facing oracle remain in [RECOVERY.md](RECOVERY.md).

## What changed

The native Rhino now uses original integer-coordinate straight tracks, the original
Speed=6 → 15 conversion, speed-accumulator and interpolation rules, turn-to-move
transitions, cell-center arrival, capped-speed stopping and no-target turret follow.
The rounding-mode and diagonal-corner behavior were recovered after real oracle
mismatches; ordinary nearest rounding and normalized movement did not match.

The original straight track data is read from the hash-checked supplied GAME.EXE.
The runtime reads it as data only, with no executable mapping, x86 execution,
Unicorn, Wine or Rosetta. The owned file has been copied into ignored private/game.
No extracted table arrays are embedded in source. Unknown executable hashes fail
closed and require separate recovery.

## How to try it

Restart the prototype to load the new build:

```sh
./build.command
./run.command
```

Left-click selects. Right-click chooses the nearest of eight level movement rays,
1–23 cells, and displays the actual snapped endpoint. The ray selector is a
**temporary command adapter**. S now finishes the active cell at the recovered stop
speed rather than freezing position immediately. Q/E request a body turn after
that active cell. A/D and Shift-right-click manually control the turret; the next
move restores automatic following. R resets, H centers, Space pauses, arrows pan,
and the wheel zooms.

Orders changed during a body turn follow the tested original process. Retargeting
while already translating uses a cell-boundary adapter; original curved tracks,
pathfinding, obstacles, slopes and general destination actors are not recovered.

## Verification and evidence

- **30,608 original/native comparisons across 144 movement traces passed.** Every
  grid direction; several starting headings; one-, three- and 23-cell routes;
  stopping before/during travel and turning; changed orders while turning;
  fractional terrain factors; alternate ROT; initial x87 precision modes.
- **16,598 existing facing comparisons passed unchanged.**
- The movement oracle executes the full original Drive Process and Unit turret
  routine with explicitly substituted flat-world services. Original speed, track,
  facing, interpolation and preparation instructions remain unchanged. No Windows
  API stubs are used. Callback scope is listed in MOVEMENT.md and the local report.
- **37 synthetic C++ checks**, two synthetic disc tests, original-asset
  load/render/arrival integration, and the Mac SDL input/render smoke test passed.
- Sanitizer build and original-asset headless integration verify memory/UB concerns;
  they are not an original-behavior oracle.

Reproduce:

```sh
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_original.py --exe private/disc-allied/game.exe
build/tools-env/bin/python tests/compare_movement.py --exe private/disc-allied/game.exe
python3 tools/audit_source.py
```

Unicorn needs an authorized JIT-capable execution context; SDL tests need the Mac
window server. The runtime does not depend on either Python or Unicorn.

Local-only evidence:

- `private/movement-report.json`: trace count, executable/native hashes, substituted
  service inventory and callback counts.
- `private/movement/vectors.txt`, `private/movement/expected.json`: diagnostic traces.
- `private/movement/`: disassembly and exploratory probes, never tracked.
- `private/recovery-report.json`: unchanged facing oracle result.
- `private/disc-allied/import-manifest.json`, `private/executable-identity.json`:
  owned source member hashes and PE identity.
- `private/runtime-check`: only original ra2.mix, multi.mix and game.exe, no loose
  extracted asset overrides.
- `build/movement-preview.ppm` / `.png`: visual QA only, never distribute.

## Boundaries that remain

- Healthy, unpromoted Rhino, neutral house/instance speed multipliers, flat plane.
  Authoritative X/Y are integer leptons; Z is relative to a fixed plane, with map
  elevation supplied separately to presentation. Ramps and vertical motion are absent.
- Supplied straight direction queues, conservative clearance and eight-way mouse
  snapping. No original pathfinder, curved-track selection, collision or route repair.
- No combat/destination actor targeting. The recovered turret-follow branch assumes
  no such actor; manual aim is an explicit override.
- The host still uses **15 updates/second** as an unverified wall-clock adapter.
  Per-update agreement does not establish original game-speed timing or match-wide
  update order. The original-game observation protocol remains in RECOVERY.md.
- Original voxel lighting/normals, shadows, terrain occlusion and full map scenery
  remain incomplete. Audio, combat, AI, economy, campaigns, multiplayer, saves and
  Yuri's Revenge remain deferred. Windows and Linux are untested.

## Next recommended work

Recover original game-speed/update scheduling and destination-actor turret aiming,
then either original curved track transitions or voxel lighting/occlusion as a
separately bounded milestone. Keep the current fixed-profile oracle intact.
For locomotion expansion, start with changed orders while translating and the
track-jump decisions around `0x4A1730`, using the owned additional tables and an
explicit path-service fixture. Do not describe the existing ray adapter as RA2
pathfinding. See RECOVERY.md for controlled original-game measurement requests.

All owned media, binaries, reference clones, research output and environments
remain ignored. No external publication or remote was created. Source images,
source installations and the read-only Outpost 2 project were left unchanged.

# Handoff — first native movement prototype

Date: October 10, 2026. Host: Ivalice, arm64, macOS 26.6.2.
Project: `/Volumes/Lesalia/Code/redalert2-native`.

## Current result

Build and run:

```sh
./build.command
./run.command
```

The default original map (`mp03t4.map`) renders terrain from the user's archives.
A native voxel Rhino appears at cell (33,86), elevation 4. Select it with the left
mouse button; right-click a nearby clear level destination. Q/E turn the body,
A/D turn the turret, Shift-right-click aims the turret. Body and turret headings
are independent; the original separate barrel model follows the turret. The UI
labels temporary controls, lighting and movement speed. S stops, R resets,
H centers, Space pauses, arrows pan and the wheel zooms.

This reaches the bounded asset/selection/turn/straight-movement milestone.
It does **not** establish original locomotion speed, full vehicle behavior or
pixel-perfect presentation. There are no operating match systems or sound.

## What was verified

| Check | Result and limit |
| --- | --- |
| Native host | Mach-O arm64 executable. Apple clang 21.0.0 and SDL 3.4.2; no x86 game process or compatibility layer. |
| Synthetic C++ regression | 34 explicit checks passed: facing edge semantics, movement adapter, parsers and malformed/truncated input rejection. CTest also checks CLI help. |
| Disc importer | Two synthetic tests passed for ISO and MODE1/2352 extraction, unchanged source bytes, and unknown-format rejection. |
| Owned-data integration | All 13,515 map cells / 266 terrain templates; body 4,816, turret 1,501, barrel 155 voxels; three one-frame HVA assets. Nearby route accepted and reached exact adapter endpoint. |
| Archive-only loading | Passed with a directory containing only original `ra2.mix` and `multi.mix`; no extracted asset overrides, original executable or Python at runtime. |
| Native SDL event integration | Hidden native Mac SDL window: selection, independent body/turret commands, right-click move, exact arrival and 90 rendered frames passed. |
| Original-routine oracle | 16,598 comparisons passed for base RA2 facing state/arithmetic, including interrupted sequences; executable SHA-256 enforced. No patched original instructions or Windows API stubs. |
| Sanitizers | AddressSanitizer and UndefinedBehaviorSanitizer headless build, synthetic tests, complete original-map/tank rasterization and movement integration passed. |
| Visual inspection | Native-rendered scene inspected. Body/turret/barrel and terrain are present. This is visual QA, not evidence of original pixel fidelity. |
| Source boundary | Source-candidate audit passes; data, media, binaries, virtual environments and reference clones ignored. No external publication. |

The SDL program was also opened as a live native Mac window. The computer-use
inventory does not expose this unbundled development executable, so manual clicks
through that tool were not claimed. The separate SDL event test used the actual
application input handler and renderer.

The first restricted runs of Unicorn and SDL failed at JIT memory / window-server
access. Both passed in authorized execution outside that sandbox. These were host
access limitations, not native simulation failures. No system settings changed.

## Evidence locations

- `docs/RECOVERY.md`: original identity, exact VAs, recovered numeric order,
  format evidence, presentation limits, and original observation protocol.
- `docs/ARCHITECTURE.md`: boundaries, milestone scope and platform status.
- `THIRD_PARTY.md` / `LICENSE`: inspected licenses and source attribution.
- `private/disc-allied/import-manifest.json`: source member paths and hashes.
- `private/executable-identity.json`: full PE identity/version fields.
- `private/recovery-report.json`: oracle counts, addresses and native-vector hash.
- `private/facing-disassembly.txt`: local research only, never tracked.
- `build/preview.png` / `build/preview.ppm`: local original-asset preview, never ship.
- `private/runtime-check`: symlinks to just the two original runtime archives,
  used to prove extracted research files are unnecessary.

The Git repository was initialized with `.gitignore` before considering source
candidates. No commit, remote, or publication was created. The initial source tree
is uncommitted; preserve `private/` and `build/` exclusions when making a baseline.
Run `python3 tools/audit_source.py` before staging or distribution.

## What remains approximate

1. **Locomotion:** 0.08 cell/tick double-precision straight-line movement, wait for
   body turn, 15 Hz cadence, footprint sampling and terrain whitelist. Original
   Speed=6 conversion, position representation, x87 operations, locomotor update,
   acceleration, terrain factors and turn/move coupling remain to be recovered.
2. **Turret integration:** the recovered Facing helper is used, but choosing the
   body's ROT=5 for turret motion and exposing manual aim are adapter decisions.
3. **Graphics:** source geometry/palette/HVA data are real; normal lookup shading,
   rasterization, scale/camera, remaps, shadows, terrain Z-buffer occlusion and
   exact map lighting are unverified. Clear variants are deterministic; no water
   animation or original scenery/overlay art is drawn.
4. **Map initialization/UI:** the demo tank spawn, selection markers, text,
   camera, command rules and LocalSize restriction are temporary. Map houses,
   units, props, triggers and match behavior are not instantiated.
5. **Distribution/platforms:** dynamic Homebrew-linked development executable;
   no portable bundle, Windows/Linux execution, original-save support or YR build.

## Recommended next recovery

Start with the base executable's tracked-vehicle locomotor call path and coordinate
conversion. Keep the existing facing helper and its oracle unchanged. Identify the
original coordinate storage and instruction-level arithmetic before replacing the
translation adapter. Build a small isolated routine harness for Speed=6, flat
clear/road terrain, cardinal/diagonal headings, stopping and mid-turn orders. Use
original-game observations described in RECOVERY.md to check integrated cadence
and movement coupling. Do not import OpenRA locomotion as a shortcut.

Then recover the Rhino's original turret update/rate and VXL normal/rasterization
pipeline. Terrain depth planes are already loaded for later occlusion work.
Maintain the base-game/YR version boundary: import and fingerprint YR separately
only after base behavior and data variants are understood.

Deferred: general pathfinding, combat, AI, economy, campaigns, multiplayer and
original saves. There is no need to build a general-purpose engine for these steps.

## Reproduce the evidence

```sh
./test.command --data-dir "$PWD/private/game"
build/tools-env/bin/python tests/compare_original.py \
  --exe private/disc-allied/game.exe
python3 tools/audit_source.py
```

The source installation and Downloads images were opened only for reading. The
Outpost 2 project was inspected for design patterns only and was not changed or
built. Its running application was not interacted with.

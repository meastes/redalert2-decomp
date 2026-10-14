# Handoff — supplied 1.006 identity and Facing verified; milestone 19 retained

October 14, 2026. Ivalice / Apple Silicon macOS.
Project: `/Volumes/Lesalia/Code/redalert2-native`.
Milestone 19 is committed as **2d50586 — Recover ordinary Terrain lifecycle and layer registration**;
milestone 18 as **aa0b5a3 — Recover ordinary Terrain occupation and cell membership**.
This checkpoint prepares the user's preferred patched baseline. The full native-game goal remains active
and incomplete; continue with bounded verified milestones, base RA2 before YR.

Read [LIFECYCLE.md](LIFECYCLE.md), [OCCUPATION.md](OCCUPATION.md),
[PROPS.md](PROPS.md), [TREE_TYPES.md](TREE_TYPES.md), [SCENERY.md](SCENERY.md),
[REFERENCES.md](REFERENCES.md) and the earlier recovery notes listed in AGENTS.md.

## Current baseline transition

**Completed checkpoint: supplied RA2 1.006 materialization and Facing migration.**
[BASELINE_1006.md](BASELINE_1006.md) is the current recovery/provenance record.
The private virtual patch engine returned 0 after 13 patches (four modified files,
nine added, zero missing/invalid/skipped). All 16 final root files were saved and
fingerprinted; retained source inputs remain unchanged. No host registry or source
installation was exposed. The experimental probe stays private and is not a
supported installer or native dependency.

Patched base `game.exe`, 4,485,392 bytes, embedded 1.08, SHA-256:
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
It is byte-identical to the explicitly approved Windows copy at
`private/windows-baseline-20261014/game.exe`. Eleven output archive/map hashes
match Windows metadata. This establishes supplied-patch lineage; it does not
certify publisher authenticity, the entire no-CD installation or Yuri's Revenge.

Eight complete Facing/helper ranges (358 instructions) have independently checked
operands/control flow. **16,598 fresh original/native comparisons pass on patched
and disc engines**, with caller/ESP/register/write-range/arena audits. Patched
ASan/UBSan comparison also passes. `compare_original.py` accepts these two hashes
for Facing only; its original EXPECTED import remains disc-only for every other
oracle. Three synthetic profile/evidence guard tests pass. No runtime gate changed.
Reports remain profile-specific; do not overwrite/relabel disc evidence.

All selected presentation candidates except rules.ini retain hashes (63/64).
The 15 changed rules keys leave all HTNK/INGALITE fields, TreeStrength and
ExtraUnitLight unchanged (68 checks). Numeric tables have byte-identical leads,
but transition/track data has duplicate copies; identify callers and pointers
before accepting either. Effective original archive/loose-file precedence remains
unverified. Existing prepared files and native runtime remain disc-only.

Next migrate Drive/targeting and presentation/lifecycle profiles, re-run retained
original suites, establish effective asset precedence, then run native patched
integration before promotion. Milestone 20's ground traversal/eligibility follows.
No new disc-address subsystem should substitute for that migration. YR 1.001
materialization remains later work.

The authorized **Red Alert 2 Windows** task now has working base and YR research
copies. Base uses the unchanged supplied generic launcher renamed in private
storage, with cnc-ddraw v7.1.0.0; the user confirmed menu and minimize/restore
success. [WINDOWS_TESTING.md](WINDOWS_TESTING.md) records full launcher/wrapper/
configuration/download/license provenance, source integrity and the approved
one-engine transfer. No new bypass, host patch, driver/security change or native
Windows build occurred. Read task results; no cross-task reply is required.

Current evidence: `private/official-1006-probe/manifest.json`,
`private/patch-inspection/materialization-verification.json`,
`facing-official-mapping.json`, `facing-{1006,disc}*-report.json`,
`archive-member-comparison.json`, `rules-comparison.json` and `table-candidates.json`.
The private source-input/Windows metadata summaries accompany them. Public source
contains only authored inspection/test code, metadata mappings and concise notes.

## What works and what is supplied

All **565 supported scenery actors / 30 types** now pass through the recovered
ground Unlimbo/Mark/layer-registration sequence. Their occupation, **4,520 neighbor
contributions**, projected screen coordinates and stable sorted registrations are
prepared. The renderer reads registration order and projected coordinates. Native
checks remove and restore every actor, occupation, neighbor and layer state.

Preserve the second type-ground query, Limbo counter/bit-0x40 changes before rejection,
six projection stores, signed wrapped X+Y ties, getter/write order, capacity-tail
copying, growth gates/failure and known-versus-stale removal. Complete lifecycle
and layer routines execute in the exact-original suite; LIFECYCLE.md lists services.

Native construction/IDs/map storage, active/healthy/empty-resource fields and initial
vector storage remain supplied. `prepareStaticScenery` supplies recovered projection
through a callback to SDL-free simulation. Existing map placements use an explicit
loading=1 host policy, then return to loading=0. Complete Cell placement permission,
logic/redraw/global-cleanup effects, original heap ownership and map loading are
unrecovered. Veinhole metadata branches are tested in isolation; runtime retains
ordinary nonanimated/non-water/1x1/no-veinhole and ground-only guards.

The renderer still rebuilds an immutable terrain/scenery layer; tank drawing follows
it through the previous host composition policy. Original global draw/update traversal,
mixed actor ordering, visibility and dynamic invalidation remain open. No removal UI
was added. All original locations retain **conservative route exclusions**; occupation
and lifecycle do not establish original locomotor clearance/pathfinding. The eight
alternate TIBTRE01/02 placements remain omitted. SHP formats 0/2 fail; presentation
remains temperate only. Full-frame parity and Windows/Linux support remain unclaimed.
Windows diagnostics and user-observed YR startup are recorded above. Native
Windows builds and gameplay/frame integration measurements remain unverified.

## Build, run and test

```sh
cd /Volumes/Lesalia/Code/redalert2-native
./build.command
./run.command
./run.command --light-demo
./test.command --data-dir "$PWD/private/game"
build/native/ra2-inspect private/game
build/tools-env/bin/python tests/compare_lifecycle.py --exe private/disc-allied/game.exe
# After README's headless sanitizer build:
build/tools-env/bin/python tests/compare_lifecycle.py \
  --exe private/disc-allied/game.exe --native build/sanitize/lifecycle-vectors \
  --expectations private/placement/expected.json --report private/lifecycle-sanitize-report.json
python3 tools/audit_source.py
build/tools-env/bin/python tests/test_facing_profiles.py
build/tools-env/bin/python tools/verify_facing_mapping.py \
  --disc private/disc-allied/game.exe --patched private/official-1006-probe/game.exe
build/tools-env/bin/python tests/compare_original.py \
  --exe private/official-1006-probe/game.exe --report private/facing-1006-report.json
```

README retains the earlier owned-data/oracle/sanitizer commands. Original instructions
execute only in research-only Unicorn tests using the authorized Mac JIT context;
SDL tests use the Mac window server. Supplied files and hash-checked prepared data
exist locally. Fresh checkouts require legitimate files and README import/preparation.
No dependency or executable table was added. Development binaries still link Homebrew
libraries and are not self-contained app bundles.

P cycles props; T all scenery; H returns to the Rhino. Left-click selects;
right-click routes; Ctrl-right-click appends; Shift-right-click or A/D aims; Q/E
turns; S finishes the committed track at capped speed; R resets; arrows/wheel pan
and zoom; [ / ] changes speed; C cycles colors; L toggles the source; Space pauses;
Escape quits. Controls and direct routing remain host policies.

## Verification completed

Current baseline checkpoint: build, 228 native synthetic checks, disc/preparation
tests, owned light/scenery checks and both 170-frame SDL regressions pass on the
retained disc inputs. The scoped patched/disc Facing runs and patched ASan/UBSan
run above are fresh; other original suites were not rerun for this checkpoint.
The milestone 19 evidence below remains specific to its disc hash.

- **3,868 new original/native results**: 1,860 layer vectors, 559 complete type-ground
  adjustments and 1,449 lifecycle vectors. The latter execute **4,580 root calls**,
  including every stock type/placement and a **1,695-call** all-565-actor sequence
  over all 13,515 map cells. Final actors/cells/layers, complete capacity tails and
  ordered writes/services match. Actor/type/cell/table/scenario/tactical/input/
  buffer arenas, freed-buffer canaries, caller stack/ESP and callee-saved registers
  are audited. Actual Mark/Map/Cell/type/ground-layer/relative-height/projection/
  resize/search routines execute unchanged. Explicit height, permission, visibility,
  redraw/logic/cleanup, CRT and allocator services bound the claim. No instruction
  bytes are patched. LIFECYCLE.md distinguishes trace scope from internal services.
- **228 synthetic checks**, two disc-reader tests, eight preparation/export tests,
  **19 owned light/cache CLI** and **81 owned scenery/profile/export checks** pass.
  New native integration checks every occupation/neighbor/layer/projection state and
  remove/restore. Existing clipping, raw props, reversible lighting, voxel cache and
  conservative clearance pass. Cliff fixture remains **678/1,033** tank pixels at
  (51,72), elevation 4.
- Retained **13,472 occupation**, **808 prop**, **420 scenery** and **1,128 tree-type**
  exact-original expectations replay on current native and ASan/UBSan runners.
  These are identity-checked cached expectations, not fresh original-game runs.
- **ASan/UBSan** synthetic/owned rendering and all 3,868 new lifecycle results pass
  without diagnostics. Both **170-frame SDL regressions**, with/without demo light,
  pass. These demonstrate native integration, not original input/timing/frame parity.
- Source audit, Python syntax, local Markdown links, arm64 identity, report/current
  source/input/native hashes and diff checks pass. Research and proprietary data
  remain ignored. This milestone suite claims no original-game FPS or Windows
  gameplay/frame measurement; the later startup-only observation is separate.

Earlier unchanged subsystem evidence remains in its notes: 125,073 movement/
facing/timing/curve cases; 8,568 presentation cases / 312,208 values; 128 poses,
192 indexed raster buffers, 424 composition, 9,812 shadow/color, 2,600 staging,
17,510 map-light, 2,574 static-light, 3,257 unit-light, 4,730 lit-cache and 2,203
shadow-key behavior cases. Those unrelated suites were not rerun for this change.

Exact original: Allied-disc GAME.EXE, embedded 1.08, SHA-256
`135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743`.
Reports: `private/lifecycle-report.json`, `private/lifecycle-sanitize-report.json`,
and current occupation/props/scenery/terrain-types `*-native-m19-report.json` /
`*-sanitize-m19-report.json`. Expectations, exports and disassembly stay under
`private/placement/`, `private/occupation/`, `private/props/`, `private/terrain/`
and `private/terrain-types/`. User-owned inputs remain read-only.

## Next work

**Next bounded slice: finish patched profile/data migration**, beginning with Drive/
targeting, then presentation/lifecycle and original archive precedence. Ground-layer
sorting/draw traversal and Terrain draw eligibility follows promotion/regressions. Consult pinned Object/Display declarations as naming leads, locate
actual base traversal and guards, then verify ordered actor visits, redraw/visibility
state transitions, ties and skipped actors. Recover this boundary before mixing the
moving Rhino into scenery scheduling or claiming dynamic invalidation. LIFECYCLE.md
specifies future Windows measurements for map loading, lifecycle and traversal;
none exists yet.

Alternate/animated terrain, damage/burning, overlays, general SHP flags, construction,
full actor/update scheduling, house creation/fog, animated/nonflat poses, original
pathfinding/clearance, combat, economy, AI, campaigns, multiplayer, audio, original
saves and Yuri's Revenge remain later work. This checkpoint does not complete the
game. Existing OpenRA SHP format attribution is retained. No unlicensed headers,
generated/lifted/copied original code, private research or proprietary assets are
tracked or shipped. Source discs/install and outpost2-native are untouched. No
Xcode/global tool changes, publication or public release occurred. The new Windows
research task does not change the tested native-platform claim.

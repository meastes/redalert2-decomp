# Two-Process ownership research — private pilot

This is an exploratory integration checkpoint, **not a canonical proof, runtime
adoption or a playable two-mover milestone**. The accepted app and evidence drivers
remain at `6eac1dc`; the method assessment at `9f2f4df` is complete. The opt-in
resident demo still has one commandable mover and one inspection-only Unit.

## What the pilot executes

The existing graphics guest retains actor0 at `0x1100000` and actor1 at
`0x4100000`, their distinct Drives, one supplied Unit type, and the same finalized
mutable Cells, House, Next lists, occupation, discovery, attribute buffers,
fallback and lazy floor state. A private attached fixture calls genuine
Process0 -> Process1 -> complete draws0/1/0 -> later Process. Neither actor is
copied onto the other actor's address, and no second original guest substitutes
for shared state. Only Python fixture bookkeeping and hooks are rebound.

The private C++ adapter builds moving admission from both live Process records.
It uses explicit mover IDs and per-actor queue/Facing/retry/wait records while
borrowing the existing membership owner. It binds the already prepared direction
data as well as Drive tracks; track data alone cannot supply relative bearings.
Ordinary short-track byte0 remains supplied. Rendering retains separate actor
resources/staging/registry identities and shared type/global caches and planes.

The initial noninteracting case moves both actors from X2944 to X3968 on distinct
rows. **128 original Process ticks /18 interleaved complete draws** match147
native outputs, in normal and ASan/UBSan builds. Following and curve cases then
match **320 original Process ticks /36 draws /358 compared outputs** in both
builds. Actual first-preparation admission2 occurs twice in following; its six
wait dword stores and separate actor0 wait record are observed. The curve case
actually reaches second-preparation admission0 and Advance admission0. These
caller results must not be relabeled as Advance2 coverage.

A turning-resident curve matches **192 original Process ticks /18 draws /211
outputs** in both builds. It actually reaches Advance admission2 for actor0 at
return address `4A1C9F`. A reversed-role batch matches **320 ticks /36 draws /358
outputs** and actually reaches the same Advance2 caller for actor1. Actor1 also
has13 first-preparation2 returns, six exact wait dword stores and failed-route
options1 and2 (nine and four calls). Neither role's coverage is inferred from a
scenario name. Across the four batches, **960 original ticks /108 complete draws /
1,074 compared outputs** match normal and sanitizer builds. These remain private
exploratory comparisons, not canonical proofs.

## Evidence boundaries

Each Process call retains the existing original caller-stack/register and
write/input checks, with explicit actor identity checks. Only the selected actor
may change its Process/Drive records; the other actor may change only shared
membership Next. Both complete actor/Drive arenas are checked against the allowed
fields. Code, type, dispatch, map associations and selected numeric inputs stay
immutable. Extra wait writes are checked at their three exact dword instructions.
Original shared membership effects and queries are logged in their actual order.

The native comparison covers both actor snapshots, all24 queue words, separate
retry/wait records, shared map/list/occupation/discovery/buffer/floor state, and
the complete existing drawing streams: matrices, keys, caches, staging/pool,
query hashes and world/shadow pixels. A separate private projection checks
**832 ticks /13,832 selected ordered stores /5,038 coordinate-or-floor queries /
429 gate, admission or supplied failed-route results** in both builds. It covers
selected actor location/Mark/eligibility/next/queue/retry/wait stores, shared
membership/Cell/buffer/House/fallback effects and six ramp words. It retains their
relative order; it does not compare every machine store or word-coordinate query.

**Complete ordinary Drive-store ordering remains open.** The first ordering
attempt exposed absent native Advance index observers at tick100; the second
exposed absent terminal head/track observers at tick125. Those failed diagnostics
and their sources are preserved. The narrower successful projection explicitly
excludes ordinary head/track/index stores entirely, while snapshots still compare
their values. A later parser omission of the already emitted supplied no-route
event was corrected separately. No original result, production algorithm or
canonical guard was changed. Limited scenarios, private source/runner provenance,
full Drive ordering and missing refusal/clone/runtime acceptance prevent canonical
promotion. Whole-frame or original gameplay observations are not claimed.

The private scripts use invocation-local immutable-argument inspection reuse
with defensive result copies, following the earlier assessment experiment. This
is explicitly exploratory; no cache enters a canonical evidence driver. Original
instructions and results are not cached or substituted. The first two fixture
audit failures are preserved: omitted already-inspected flag getters, then an
incorrect assumption that the gate Map method received the Unit in ECX. Its
actual ECX is Map and its first argument is the Unit. The first interacting native
attempt also preserves its missing prepared-bearing-data refusal.

Initial actor/Drive/type/House/visibility/route/speed/turret/rule/padding records,
failed pathfinder/accessibility/mission/status/notification services, the chosen
schedule, camera, planes and heap remain supplied. No general pathfinding,
construction, audio playback, combat, startup or complete scheduling is recovered
by this join. Unsupported Advance6/7, scatter and nonzero preparation-byte sound
behavior remain refused by the native kernel. The private pilot does not weaken
accepted fixtures or change resident-demo input isolation.

## REA on the unresolved sound dependency

The next-Process boundary still excludes the nonzero `+57A` preparation-byte
sound branch. The working Outpost 2 REA setup was inspected read-only, then its
existing REA6.5.0/Ghidra12.1.4 installation was used in an independent ephemeral,
read-only session against this project's hash-checked executable. No Outpost 2
session, settings, tools or files were changed; nothing was installed or downloaded.

REA assembly/pseudocode for unresolved callee `713DB0`, reached at `4A3AC0`,
clarified the sound-registry and voice-service dependencies and a possible null
registry path. Independent PE/Capstone inspection bounds it at171 bytes /65
instructions, SHA256
`3f2816363440664a7507875fedf14ea31d684e2592f9df186310a82b953454b2`.
This is **static analysis, not original/native behavioral proof**. Ghidra's
untyped signature is not an ABI specification. No pseudocode was copied into
native code or Git, and the sound refusal remains intact.

The session took86.817s including analysis startup: pseudocode85.055s, the later
assembly query0.007s, close0.619s. It helped identify dependencies; no comparative
speedup or token-saving measurement exists. REA's installed MIT license and
Ghidra's Apache2.0 license were checked; neither tool is a shipped dependency.
See [REFERENCES.md](REFERENCES.md).

## Local artifacts and next acceptance

Ignored artifacts live under `private/map-depth-1006/two-process-pilot/`:
`attached_processes.py`, `moving_binding.hpp`, the authored native runners,
`latest.json`, `interaction-original.json`, normal/sanitizer comparison JSON,
failed-attempt logs and `rea/`. `empty-inputs/` preserves the first successful
pilot's private sources. `turning-original.json`, `reverse-original.json` and
their comparison files retain the later identities. `ordered_binding.hpp`,
`ordered-native.cpp`, `compare_ordered.py` and six `*-ordered-*.json` files retain
the narrower ordering experiment. `closing.json` pins sources, runners, inputs,
results and unchanged accepted artifacts. These are local exploratory artifacts,
not repository regression entry points. Accepted standard commands remain:

```sh
./build.command
./test.command
./run.command --resident-demo
```

Local replay of the completed private reversed-role batch:

```sh
build/tools-env/bin/python -B private/map-depth-1006/two-process-pilot/compare_reverse.py \
  --exe private/official-1006-probe/game.exe
# Sanitizer: add --native private/map-depth-1006/two-process-pilot/interaction-sanitize
build/tools-env/bin/python -B private/map-depth-1006/two-process-pilot/compare_ordered.py \
  --fixture private/map-depth-1006/two-process-pilot/reverse-original.json
# Sanitizer ordering replay: add --sanitize
```

The four successful original batches took164.161s /297.322s /202.506s /317.695s,
including inspection/setup; their sum is981.685s, not gameplay performance.
The six narrower ordering replays took0.033–0.680s each. Full inherited research,
failed-attempt and compile costs are unavailable. Original-generation scripts
write fixed exploratory destinations; preserve them before any new experiment.

Do not rerun the closed moving-resident finalizer. Before two-Unit promotion,
turn the private adapter into a reviewable explicit owned binding and a canonical
driver; add truthful ordinary Advance store observers and compare full selected
Process writes/queries as well as snapshots. Preserve exact source/runner/input
identities, retain actual Advance2 in both roles and prove Advance6/7/scatter
refusals in the joined owner. Exercise independent wait/retry/turret state,
clone/rebind/preview isolation and both actors on nonflat prepared terrain.
Only then join runtime commands and actual SDL selection/movement/stop/turn/reset
acceptance. Do not repeat the already closed method assessment or make a separate
REA demonstration on a recovered routine.

Both private engine copies remain4,485,392 bytes, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Embedded1.08, supplied1.006 lineage and reported no-CD provenance remain distinct;
pristine authenticity is unverified. No runtime executable-read expansion,
Windows action/transfer, source-install/disc/outpost2 write, worker, publication
or system/Xcode/DRM change occurs. Only Apple Silicon macOS is tested. Base RA2
and then Yuri's Revenge remain incomplete; the full-game goal stays active.

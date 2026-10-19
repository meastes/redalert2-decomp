# Shared refresh on native device-backed radar storage

The shared refresh binding now retains the recovered first-surface device copy8
when explicitly requested, and inherited GetPixel/SetPixel use the actual
receiver's device lock/format/unlock callbacks. Software records retain their
existing facade. This joins existing recovered kernels; it recovers no new
original routine and makes no new original whole-composition fidelity claim.

This removes a software-only assumption before production House/coverage refresh
can be joined into the Boot Camp sight path. Ordinary SDL sight scheduling,
arrival and Objective1 remain unchanged and incomplete.

## Owners and behavior

`RadarStorage` exposes stable borrowed CopySurface adapters for its actual first
and second geometry, formats, lock fields and pixel allocations. Existing device
copy uses these same adapters. Startup invalidates them before destroying or
replacing the corresponding surface. The bitmap view borrows the actual startup
allocation, including during the finish callback. No allocation or geometry is
mirrored. Surface references and scale references bind the actual storage fields.
Adapters returned by the resolver must not be retained across startup replacement.

`RadarRefreshSurfacePolicy::retainCopy` is an explicit pure table-metadata choice.
A missing retained copy refuses before installing refresh callbacks. Default
software callers remain unchanged. Pixel services resolve from the actual
receiver, independently of the saved pixel entry-table identity. Both original
stock tables use inherited774220/7741D0; those routines call the receiver's lock,
format and unlock virtuals. Alternate records require all three callbacks.
Format and unlock remain late reads of that stable receiver's callbacks.

Binding construction performs no gameplay, surface, lock, format or floor query.
Resolvers must be pure and stable during entered calls. Scoped bindings restore
callbacks on exit/fault; prior pixel/bitmap effects are not rolled back. Startup
must not destroy a receiver while a call is executing. Device loss, OS allocation,
initialization and zero alpha/depth policy retain their supplied boundaries.

## Verification scope

The actual mutable Day1 map test now enters both complete634030 branches on
RadarStorage. It checks full terrain/display equality after zero-mode copy, then
one controlled marker on an actual GI identity with the shared bitmap. Nonzero
refresh checks every device pixel for ordinary, hidden and dim terrain branches.
Device-lock entry counts distinguish these paths from a software facade.
Repeated zero-mode refresh, callback restoration, source/world isolation, foreign
geometry refusal and startup after entered refresh cover ownership/lifetime.
These checks pass with normal and ASan/UBSan builds.

**House identity, floor/discovery answers, actor-mark placement, palettes and
schedule in this new storage test are controlled diagnostic inputs.** They do not
prove the production House/Cell/actor association, coverage invocation, original
marker placement, original startup or live sight. Mission, Walk, visibility and
terrain state are checked for unintended mutation. No SDL radar was added, and
no unchanged SDL acceptance was repeated.

Existing identity-checked original-only expectations are replayed against rebuilt
native runners: coverage/refresh940, copy/mark950, device copy390, device locks477,
inherited device pixels335 and startup8 sequences, in each profile. These provide
separate original evidence scopes; their union is not a fresh original execution
of the new Day1 storage composition. No original answer or native pass/fail was
regenerated/cached. No new executable/file read, public code or dependency added.
Exact supplied executable remains4,485,392 bytes, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Embedded1.08, supplied1.006 lineage, reported no-CD provenance and unverified
pristine authenticity remain distinct. Only Apple Silicon macOS is tested.

## Commands

```sh
./build.command
./test.command
./run.command --boot-camp-walk
build/native/boot-camp-walk-check private/official-1006-probe - private/boot-camp-20261020/radar-shape-dimensions-a1.bin
build/sanitize/boot-camp-walk-check private/official-1006-probe - private/boot-camp-20261020/radar-shape-dimensions-a1.bin
PYTHONHASHSEED=0 PYTHONPATH=tools:tests build/tools-env/bin/python -B tools/run_evidence.py \
  --audit private/NEW-DEVICE-REFRESH.audit.json tests/compare_coverage_radar_refresh.py \
  --exe private/official-1006-probe/game.exe --native build/native/coverage-radar-refresh-vectors \
  --expectations private/boot-camp-20261019/coverage-radar-refresh-fresh-a1/expected.json \
  --report private/NEW-DEVICE-REFRESH.json
```

Use new report/audit destinations. The comparison explicitly reports reuse hits
and misses and runs current native output/guards. Substitute the sanitizer runner
for its separate replay. Other exact family commands, costs, hashes and failures
are retained in `private/boot-camp-20261020/device-refresh-a1/` and its receipt.
No new original JIT/Windows action or runtime executable read is needed.

Next bind actual mutable House/coverage/actor and canonical Cell/floor/discovery
owners to this same storage and recovered refresh, then verify that composition
before scheduling effects. Do not replace missing producers with synthetic
objective success or arrival-distance checks. Base RA2 and YR remain incomplete.

# Infantry update-position and position-effects composition

The bounded ordinary-E1 argument-2 path now executes complete base
`500AA0..501CA8`, enters complete base `4C7220..4C7AB1`, and then enters complete
base `6C2B40..6C2C3E` when the actor is on-map. The readable native composition
uses the existing `postUpdate(2)` seam and requires the parent and child views to
share the same coordinates, alternate target and on-map byte.

This is an explicit SDL-free composition fixture. The initialized resident
search now has an actual Boot Camp owner, but the complete chain is not yet
composed over that owner or scheduled in `BootCampWalkWorld`.

## Joined behavior

The supplied executable is 4,485,392 bytes with SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
The joined verifier reuses the exact complete-range, helper and vtable pins from
the separate parent and child proofs. The new original oracle executes all three
parent/child/tail ranges unmodified in one call.

`updateInfantryPositionE1WithEffects` retains this structure:

1. require one logical actor identity for the three fields consumed on both
   sides of the seam;
2. run the recovered complete bounded `500AA0` path, including the ordered sight
   suffix and post-sight Cell/locomotor queries;
3. when actor byte `+7D` is zero, retain the parent's no-dispatch return and leave
   the child's `+59A/+59C` bytes unchanged;
4. when actor byte `+7D` is set, dispatch exact argument 2 into the recovered
   child on the shared actor, preserving its `+59C`, `+59A`, scratch, mission,
   Cell, permission and resident order;
5. enter the recovered `6C2B40(2)` tail, including signed `/256` truncation and
   word wrap, before the two map associations and dirty call.

The join does not duplicate actor fields or silently adapt mismatched references.
Its guard refuses separate coordinate, alternate-target or on-map owners before
the parent runs.

## Evidence and limits

Sixty-four fresh complete `500AA0` roots vary signed and extreme source/target
coordinates, range, queued mission, initial child state bytes and on-map 0/1.
All 64 execute the complete bounded parent; 32 enter complete `4C7220` and
complete `6C2B40`. The joined calls contain 576 actual mission queries, 192
supplied parent coordinate-map calls, 96 supplied child map associations, and
32 calls each to the supplied alternate query, position child and dirty effect.
Every entered child has the selected ordered stores `+59C = 0`, `+59A = 0`, then
`A35E24 = 0`. Native output matches every complete original trace. Normal,
sanitizer and uncached replays each retain 64 hits and zero misses.

Canonical accepted original-only receipts are under
`private/boot-camp-20261018/update-position-effects-e1-fresh-a3/`. Refreshed expectation
SHA256 is
`84f7538f92e067126b5fac39d5d2e6bdd89b159436e6babed41b227a43199529`.
Fresh original generation took 0.071 seconds. Normal, sanitizer and uncached
replays each pass 64/64. The superseded `a1` receipt matched native output, but
its replay validator counted numeric argument tokens as markers; failed audits
are retained. Superseded `a2` retains the image-initial-zero resident fixture.

The complete project rebuild, all 109 CTests and all 1,337 project-local Python
tests pass. The composition has no application binding, so no SDL smoke was
rerun; the existing rebuilt walking baseline remains current.

Sight transition/removal/addition/post-refresh, alternate query `508530`, parent
coordinate-map services, child map association `548070`, position child `6C2990`
and dirty effect `47BB30` retain their named supplied boundaries. The refreshed
fixture uses recovered initialized-one resident state with explicit empty heads;
the separate Boot Camp owner proves the actual player-GI head and `kind/Next`.
The synthetic kind-11 target remains fixture state while Boot Camp orders own an
actual mutable Cell target. Production walking and SDL Objective1 remain
unchanged. Compose the chain over the actual actor/Cell/resident owners and prove
refusal isolation before scheduling it.

That owner composition is now present as the discarded preview documented in
`BOOT_CAMP_UPDATE_POSITION_PREVIEW_1006.md`. It reaches the actual Day 1
permission helper, which returns true for the interior Cell and enters a branch
outside this bounded child path. Live owner isolation passes in normal and
sanitizer builds. Recover that permission-success continuation before any
production schedule; the successful isolated permission-false tail does not
justify runtime binding.

## Reproduce

```sh
./build.command
./test.command

env DEVELOPER_DIR=/Library/Developer/CommandLineTools PYTHONHASHSEED=0 \
  PYTHONPATH=tools:tests build/tools-env/bin/python -B tools/run_evidence.py \
  --audit private/update-position-effects-e1-next.audit.json \
  tests/compare_infantry_update_position_effects_e1.py \
  --exe private/official-1006-probe/game.exe \
  --native build/native/infantry-update-position-effects-e1-vectors \
  --expectations private/boot-camp-20261018/update-position-effects-e1-fresh-a3/expected.json \
  --report private/update-position-effects-e1-next.json
# Use build/sanitize/infantry-update-position-effects-e1-vectors for sanitizer replay.
# Add --uncached for an inspection-cache control. Use new private path names.
```

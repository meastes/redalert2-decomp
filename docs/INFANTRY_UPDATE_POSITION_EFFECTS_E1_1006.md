# Infantry update-position and position-effects composition

The bounded ordinary-E1 argument-2 path now executes complete base
`500AA0..501CA8`, enters complete base `4C7220..4C7AB1`, and then enters complete
base `6C2B40..6C2C3E` when the actor is on-map. The readable native composition
uses the existing `postUpdate(2)` seam and requires the parent and child views to
share the same coordinates, alternate target and on-map byte.

This is an explicit SDL-free composition fixture. The initialized resident
search and complete chain now have a discarded actual Boot Camp owner preview,
but remain unscheduled in `BootCampWalkWorld::step`.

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
5. use the first permission result to run the active-placement predicate on
   false or bypass it on true, then enter the recovered `6C2B40(2)` tail;
6. preserve signed `/256` truncation and word wrap, then store `+32D = 1` when
   the tail permission succeeds before the two map associations and dirty call.

The join does not duplicate actor fields or silently adapt mismatched references.
Its guard refuses separate coordinate, alternate-target or on-map owners before
the parent runs.

## Evidence and limits

Eighty fresh complete `500AA0` roots retain the prior 64 signed/extreme cases and
add 16 actual-map permission-success cases around Day 1 Cells
`(57..60,89..92)`. All 80 execute the complete bounded parent; 48 enter complete
`4C7220` and `6C2B40`. Each entered chain also executes complete
`508530 -> 6C1380`, four actual `548070` calls, complete `6C2990` through its
Cell-mask exit and complete `47BB30` through its overlay exit. The joined calls
contain 752 actual mission queries, 48 selectors, 192 actual child map calls and
48 each of the cloak and dirty children. Parent coordinate-map and sight calls
remain explicit supplied boundaries.
Every entered child has the selected ordered stores `+59C = 0`, `+59A = 0`, then
`A35E24 = 0`; the 16 permission-success calls also store `+32D = 1`. Native
output matches every complete original trace. Normal, sanitizer and uncached
replays each retain 80 hits and zero misses.

Canonical accepted original-only receipts are under
`private/boot-camp-20261018/update-position-effects-e1-fresh-a7/`. Refreshed expectation
SHA256 is
`0fe122bb4b8390e6efba61e3f595de845c0022bbc388542d6c9d5efd992f8c0f`.
Normal, sanitizer and uncached replays each pass 80/80. Earlier accepted `a4`
retains its supplied-child identity. Intermediate `a5`/`a6` runs predate the
final identity assertions and are not the canonical replay input.

The complete project rebuild, all 113 normal CTests, all 112 SDL-disabled
sanitizer CTests and 1,340 Python tests pass. Normal/sanitizer focused owner
checks and the fresh 106-tick SDL regression are recorded in the Boot Camp
preview note; production remains unchanged.

Sight transition/removal/addition/post-refresh and parent coordinate-map services
retain named supplied boundaries in this fixture. The alternate selector and
child map/cloak/dirty instructions now execute in this same guest. The refreshed
fixture uses recovered initialized-one resident state with explicit empty heads;
the separate Boot Camp owner proves the actual player-GI head and `kind/Next`.
The synthetic kind-11 target remains fixture state while Boot Camp orders own an
actual mutable Cell target. Production walking and SDL Objective1 remain
unchanged. The discarded actual-owner composition and refusal isolation are
recorded below; parent sight/map ownership and caller scheduling precede
production use.

That owner composition is now present as the discarded preview documented in
`BOOT_CAMP_UPDATE_POSITION_PREVIEW_1006.md`. It reaches both actual Day 1
permission calls, observes the local `+32D` store and completes through the
position/map/dirty boundaries. Live owner isolation passes in normal and
sanitizer builds. Production scheduling still requires ownership or a bounded
policy for those state-changing children and the Cell-crossing call schedule.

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
  --expectations private/boot-camp-20261018/update-position-effects-e1-fresh-a7/expected.json \
  --report private/update-position-effects-e1-next.json
# Use build/sanitize/infantry-update-position-effects-e1-vectors for sanitizer replay.
# Add --uncached for an inspection-cache control. Use new private path names.
```

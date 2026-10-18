# Infantry argument-2 position effects — bounded ordinary E1 path

The complete base `4C7220..4C7AB1` range is pinned, and its bounded ordinary-E1
argument-2 path is recovered together with the entered complete
`6C2B40..6C2C3E` tail. This closes the large child left supplied by the bounded
`500AA0` update-position proof. The initialized resident helper now has an
explicit Boot Camp owner, but this fixture does not establish complete original
Day 1 startup or production scheduling.

## Exact path

The supplied executable is 4,485,392 bytes with SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
The verifier pins both complete parent ranges, the exact Infantry vtable entries
for coordinates, type, mission, Cell point, alternate query, tail child and
active-placement predicate, and every entered direct-call association.

For the bounded fixture, `applyInfantryPositionEffectsE1` preserves this order:

1. clear actor bytes `+59C` and `+59A`;
2. obtain the type and reject nonzero footprint type, footprint transfer and
   mode 2;
3. call the supplied alternate query with actor `+228`, then query the live
   mission four separate times while rejecting 21, 11, 1 and 15;
4. obtain the current Cell point, lookup its Cell, reject object/edge branches,
   store zero to scratch global `A35E24`, and run the actual empty kind-6
   resident search;
5. reject bridge handling and return immediately when actor byte `+7D` is zero;
6. for an on-map actor, query the Cell point again, call actual permission with
   flag 1, run the actual inactive-placement predicate, and reject visible-map
   and animation-offset branches;
7. enter complete `6C2B40(2)`: copy actual coordinates, truncate signed X/Y
   toward zero by 256 and wrap each result to a word, reject actor `+208`, call
   the supplied position child, reject nonnull actor `+34`, call actual
   permission, perform two supplied map associations, then
   call the supplied dirty effect on the second Cell identity.

The original `55A660` permission helper executes unmodified. Its internal
fallback-coordinate store remains inside the existing permission service
boundary. The original oracle independently asserts the selected ordered writes
`actor +59C = 0`, `actor +59A = 0`, then `A35E24 = 0` on every root.

The native function refuses every unentered footprint, mode-2, Cell object/edge,
bridge, permission-success, active-placement, visible-map, animation-offset and
special-map, tail-effect and tail-target branch. It does not replace those
effects with defaults.

## Evidence and limits

Sixty-four fresh complete `4C7220` calls vary signed positive, negative and
extreme coordinates, both initial state bytes and on-map 0/1. They contain 256
actual mission calls, 64 actual empty resident searches, 64 actual permission
calls, 128 supplied map associations, 32 complete entered `6C2B40` tails, 32
supplied position-child calls and 32 supplied dirty calls. The coordinate cases
cover truncation toward zero and signed-word wrapping. Normal, sanitizer and
uncached replays each retain 64 hits and zero misses.

Canonical original-only receipts are under
`private/boot-camp-20261018/position-effects-e1-fresh-a5/`. The refreshed accepted
expectation SHA256 is
`78354a4a45cd9ccce7919c054511c5060eefef85901cc8c1a37aa194c4822019`.
Fresh original generation took 0.032 seconds. Normal, sanitizer and uncached
replays each pass 64/64; their concurrent wall times include contention and are
not a cache comparison. The first broad sweep found and repaired an
unconditional native tail: the original returns before `6C2B40` when `+7D` is
zero. Superseded `a4` retains the image-initial-zero resident fixture.

The complete project rebuild, all 108 CTests and all 1,334 project-local Python
tests pass. This new kernel has no runtime binding, so no SDL smoke was rerun;
the prior rebuilt walking baseline remains the applicable runtime receipt.

This milestone remains unscheduled. The alternate query `508530`, tail child
`6C2990`, map association `548070`, dirty effect `47BB30` and other Day 1
actor/Cell associations remain supplied or uncomposed. The initialized resident
global and actual nonempty Boot Camp owner are proved separately.
`BootCampWalkWorld::step`, arrival and SDL are unchanged. Next compose the
already joined parent/child chain over the actual Boot Camp actor, Cells and
resident adapter before production scheduling.

The discarded owner preview in `BOOT_CAMP_UPDATE_POSITION_PREVIEW_1006.md` now
performs that join through the first actual permission decision. The Day 1
interior Cell is permitted, so original continuation beyond the explicit
permission-success guard must be recovered before this child can be scheduled.

## Reproduce

```sh
./build.command
./test.command

env DEVELOPER_DIR=/Library/Developer/CommandLineTools PYTHONHASHSEED=0 \
  PYTHONPATH=tools:tests build/tools-env/bin/python -B tools/run_evidence.py \
  --audit private/position-effects-e1-next.audit.json \
  tests/compare_infantry_position_effects_e1.py \
  --exe private/official-1006-probe/game.exe \
  --native build/native/infantry-position-effects-e1-vectors \
  --expectations private/boot-camp-20261018/position-effects-e1-fresh-a5/expected.json \
  --report private/position-effects-e1-next.json
# Use build/sanitize/infantry-position-effects-e1-vectors for sanitizer replay.
# Add --uncached for an inspection-cache control. Use new private path names.
```

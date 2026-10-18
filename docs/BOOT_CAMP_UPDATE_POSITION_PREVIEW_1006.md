# Boot Camp update-position ownership preview

The complete bounded `500AA0 -> 4C7220` composition now has an explicit
discarded preview over the actual Boot Camp player GI, current and target Cells,
primary resident lists, mission record and map-permission inputs. The preview
does not schedule the chain during movement and commits none of its mutable
effects.

## Composition and ownership

The preview requires an actual player-GI Cell order. It binds:

- parent and child coordinates to the one actual `ActorGroundState::position`;
- parent target `+494` to the selected mutable-map `MapCellInput`;
- current and target lookups to actual mutable Cell identities;
- all three kind-6 calls to the initialized actual Cell-head/GI `kind/Next`
  adapter;
- all eleven mission calls to the actual GI mission record;
- parent and child on-map fields to the one actual GI byte;
- target-kind 11 only after validating the actual Cell owner; and
- the child permission call to recovered `mapCellPermitted` with the actual
  Day 1 permission shape and Cell table.

The coordinate target, current Cell and target Cell remain distinct identities.
The preview supplies stable local ownership for alternate target, locomotor,
bridge/type/footprint/effect flags and the two cleared state bytes. Kind-2 and
kind-1 searches, Cell `+EC`, alternate query, Cell `+12C`/object fields,
position child, map associations, dirty effect and the state-changing sight
children remain named supplied boundaries. They are observed with counters and
cannot mutate the live world.

## Actual Day 1 result

At the player GI start `(57,89)` with an accepted actual target Cell `(59,89)`,
the preview observes:

- 11 actual mission queries;
- three parent Cell lookups and one supplied Cell-value query;
- three initialized kind-6 searches, two live GI kind queries and two live
  final `Next` reads;
- two supplied kind-2 and two supplied kind-1 queries;
- one actual target-owner/kind validation and one actual target-coordinate
  query;
- one supplied locomotor-owner predicate;
- one call to each discarded sight boundary;
- one supplied alternate query, two actual coordinate-to-Cell-point queries,
  one actual effect Cell binding and one scratch store; and
- one actual permission query.

The actual Day 1 Cell is permitted. The recovered bounded child therefore stops
at its explicit `Infantry E1 permitted-position branch unsupported` guard. The
later position child, two map associations and dirty effect are not entered.
This is new integration evidence that the permission-false tail proved in the
isolated fixture is not the ordinary interior-Cell production branch.

The preview catches only that exact refusal after all service and identity
guards pass. Its mutable state bytes and scratch belong to the discarded local
record. Normal and sanitizer owner checks verify that Walk state, mission state,
visibility state, Cells, target and time are unchanged. A nonplayer request
refuses before any preview work.

The full application rebuild and all 110 CTests pass. The focused owner check
passes under normal and sanitizer builds. A fresh 106-tick host-display SDL
regression passes selection, movement, drawing, pause, refusal, Stop, repeated
order and deselection at
`private/boot-camp-20261018/update-position-preview-sdl-a1/`. Its report retains
`objectives_enabled: false`; it proves unchanged runtime behavior only.

## Limits and next recovery

This is local native integration evidence, not a fresh original execution and
not independent acceptance. It reuses the separately verified complete parent,
child, resident and permission kernels. The supplied service values are
explicit and no result is committed.

Recover the entered permission-success continuation in complete base `4C7220`
before attempting production Cell-crossing or arrival scheduling. That recovery
must preserve the current actual owner associations and determine which later
position, map and dirty effects are reached. Runtime walking, SDL Objective 1
and existing sight scheduling remain unchanged.

## Reproduce

```sh
DEVELOPER_DIR=/Library/Developer/CommandLineTools ./build.command
build/native/boot-camp-walk-check private/official-1006-probe

DEVELOPER_DIR=/Library/Developer/CommandLineTools \
  build/tools-env/bin/cmake --build build/sanitize \
  --target boot-camp-walk-check --parallel 6
build/sanitize/boot-camp-walk-check private/official-1006-probe
```

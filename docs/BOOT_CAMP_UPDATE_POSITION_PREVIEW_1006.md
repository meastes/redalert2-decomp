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
- three direct parent lookups plus three complete current-Cell getter projections
  to actual mutable Cell identities; every getter performs and retains both
  recovered full-coordinate queries;
- all three kind-6 calls to the initialized actual Cell-head/GI `kind/Next`
  adapter;
- all eleven mission calls to the actual GI mission record;
- parent and child on-map fields to the one actual GI byte;
- target-kind 11 only after validating the actual Cell owner; and
- both child permission calls to recovered `mapCellPermitted` with the actual
  Day 1 permission shape and Cell table.

The coordinate target, current Cell and target Cell remain distinct identities.
The preview supplies stable local ownership for alternate target, locomotor,
bridge/type/footprint/effect flags and the two cleared state bytes. Kind-2 and
kind-1 searches, Cell `+EC`, alternate query, Cell `+12C`/object fields,
the state-changing sight children remain named supplied boundaries. The position
child uses the recovered bounded `6C2990` prefix on the actual current Cell; map
associations use actual recovered Cell lookup ownership; dirty dispatch uses the
recovered bounded `47BB30` prefix. They operate only on the discarded local
preview or are observed with counters and cannot mutate the live world.

## Actual Day 1 result

At the player GI start `(57,89)` with an accepted actual target Cell `(59,89)`,
the preview observes:

- 11 actual mission queries;
- three direct parent Cell lookups, three current-Cell getters, six nested
  current full-coordinate lookups and one supplied Cell-value query;
- three initialized kind-6 searches, two live GI kind queries and two live
  final `Next` reads;
- two supplied kind-2 and two supplied kind-1 queries;
- one actual target-owner/kind validation and one actual target-coordinate
  query;
- one supplied locomotor-owner predicate;
- one call to each discarded sight boundary;
- one recovered alternate selector, two actual coordinate-to-Cell-point queries,
  three actual effect Cell bindings and one scratch store;
- two actual permission queries; and
- one recovered position-prefix call, two actual map associations, one recovered
  dirty prefix call on the same actual Cell and the discarded local actor-byte
  `+32D = 1` store.

The actual Day 1 Cell is permitted. Exact binary inspection and fresh original
differential tests establish that the first successful permission result bypasses
the vtable `+468` active-placement predicate and joins `4C792B`. The entered
`6C2B40` tail calls permission again; success stores actor byte `+32D = 1`, then
continues through the position child, two map associations and dirty effect.
The preview reaches that complete bounded continuation on the actual owners.
The position Cell's supplied initialized cloak-generator mask is zero, so
recovered `6C2990` returns before its actor predicate and global traversal.
The dirty Cell has overlay `-1`, so recovered `47BB30` returns at its first gate
before reading the player GI resident.

Its mutable state bytes, active byte and scratch belong to the discarded local
record. Normal and sanitizer owner checks verify that Walk state, mission state,
visibility state, Cells, target and time are unchanged. A nonplayer request
refuses before any preview work.

The full application rebuild, all 113 normal CTests, all 112 SDL-disabled
sanitizer CTests and 1,340 Python tests pass. The focused owner check passes
under normal and sanitizer builds. A fresh 106-tick host-display SDL
regression passes selection, movement, drawing, pause, refusal, Stop, repeated
order and deselection at
`private/boot-camp-20261018/parent-coordinate-children-sdl-a2/`. Its report retains
`objectives_enabled: false`; it proves unchanged runtime behavior only.

## Exact evidence, limits and next recovery

The strengthened child and joined fixtures each execute 80 fresh complete original calls: the
retained 64-case corpus plus 16 actual-map permission-success cases around Day 1
Cells `(57..60,89..92)`. The joined proof now includes the complete parent
coordinate children and target Cell/floor ownership. Canonical receipts are
`private/boot-camp-20261018/position-effects-e1-fresh-a10/` and
`private/boot-camp-20261018/update-position-coordinate-children-e1-fresh-a3/`. Their
expectation SHA256 values are respectively
`c21f49f5f4b472ad01991dbe48f7cdaa4e2debec16075d53cdf3b8733300c60a` and
`fd506fc88c32dd1774d80d45466f2c2c62be2b23638e50c3bff82691084e49c4`.
Normal, sanitizer and uncached replays pass for both. The actual-owner preview is
local native integration evidence; no result is committed and its supplied
service values remain explicit.

Production Cell-crossing or arrival scheduling still requires exact cloak-mask
startup or an explicit bounded policy, the state-changing sight children and
evidence for the calling schedule. The entered cloak effect and resident-bearing
dirty branch remain outside the actual zero-mask/no-overlay Day 1 preview path.
Runtime walking, SDL Objective 1 and existing sight scheduling remain unchanged.

## Reproduce

```sh
DEVELOPER_DIR=/Library/Developer/CommandLineTools ./build.command
build/native/boot-camp-walk-check private/official-1006-probe

DEVELOPER_DIR=/Library/Developer/CommandLineTools \
  build/tools-env/bin/cmake --build build/sanitize \
  --target boot-camp-walk-check --parallel 6
build/sanitize/boot-camp-walk-check private/official-1006-probe
```

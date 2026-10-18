# Infantry update-position — bounded ordinary E1 path

The complete base `500AA0..501CA8` range is pinned, and one complete argument-2
path is now recovered into readable C++ for the existing translated ordinary-E1
Walk fixture. This closes the parent orchestration around the previously recovered
sight suffix. It does not recover every branch in the 4,617-byte parent, its
large `4C7220` effect child, or original Boot Camp startup.

## Exact path

The supplied executable is 4,485,392 bytes with SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
The complete parent range has 1,441 instructions and SHA256
`d9144d32fcf31d627c658ea4bcaf19f109d55ea5a8e8854c6026363b6215fbc2`.
The verifier also pins the exact Infantry vtable and the entered mission,
resident-kind, target-kind and locomotor predicate helpers.

For the bounded fixture, `updateInfantryPositionE1` preserves this order:

1. lookup the actor's current Cell before testing argument 2;
2. query the live mission five separate times while rejecting missions 8, 9,
   8, 11 and 25;
3. read type byte `+C14`, then probe the current Cell for kind 6, kind 2 and
   kind 1 residents, forwarding actor byte `+79` to the latter two probes;
4. require the nonnull target's exact kind 11, obtain its coordinates, lookup
   its Cell, then probe kinds 6, 2 and 1 with elevated-list argument 1 for the
   final two probes;
5. query the mission twice more while rejecting missions 7 and 17, then reject
   the entered actor `+370` branch;
6. preserve the queued-mission/target gate and call the recovered sight suffix;
7. lookup the current Cell again, read its `+EC` value, call the locomotor
   predicate, then call supplied `4C7220(2)` only when actor byte `+7D` is set.

The original helper global used by the three resident searches retains its
image-initial zero in this fixture, so all resident probes return null. That is
an exact result for this isolated proof, not evidence that the initialized Day1
world leaves the global zero. The portable function therefore refuses nonnull
resident results and every alternate branch rather than inventing their effects.

The four sight calls remain the separately recovered Mission Commence, removal,
addition and post-sight kernels. The original oracle supplies their dispatch
boundaries here so this receipt measures parent order without reclassifying the
separate child proofs. Map lookup, current-Cell lookup, target-coordinate and
`4C7220` effects are also supplied boundaries. The locomotor predicate and the
simple mission/resident/type helpers execute original instructions.

## Evidence and limits

Sixty-four fresh complete parent calls vary signed coordinates, signed range,
queued mission, bridge/list byte and on-map byte. They contain 448 actual mission
getter calls, 192 supplied coordinate-map calls, 192 supplied current-Cell calls,
64 target-coordinate calls, one ordered sight suffix per root and 32 supplied
`4C7220(2)` calls. Normal, sanitizer and uncached replays each retain 64 hits and
zero misses. The accepted expectation SHA256 is
`be8f832fe8f015fa747c394e876fa08db57cb51d6f8ec4efc5f46a066dc7e8ef`.

Canonical original-only receipts are under
`private/boot-camp-20261018/update-position-e1-fresh-a5/`. Earlier failed `a1`,
`a2` and `a3` audits are retained: the first corrected a helper boundary, the
second found the exact Walk locomotor predicate, and the third found a native
runner-only trailing token after all effects matched. No original result was
edited or relabeled.

This milestone is intentionally unscheduled. `BootCampWalkWorld::step`, Walk
arrival and SDL still do not call the new parent. The native target is currently
a host coordinate owner rather than a recovered kind-11 Cell target object, and
the production resident-search global/registry association is not established.
The `4C7220` argument-2 child is a separate large mutable effect routine and is
still supplied. Wiring now would silently omit those effects.

Next recover the bounded ordinary-E1 path through `4C7220(2)` with initialized
actor state, establish the Day1 resident-search/global association, and compose
both with actual Walk target identity. Only then bind Cell-crossing notification
and run ordinary SDL Objective1 progression.

## Reproduce

```sh
./build.command
./test.command

env DEVELOPER_DIR=/Library/Developer/CommandLineTools PYTHONHASHSEED=0 \
  PYTHONPATH=tools:tests build/tools-env/bin/python -B tools/run_evidence.py \
  --audit private/update-position-e1-next.audit.json \
  tests/compare_infantry_update_position_e1.py \
  --exe private/official-1006-probe/game.exe \
  --native build/native/infantry-update-position-e1-vectors \
  --expectations private/boot-camp-20261018/update-position-e1-fresh-a5/expected.json \
  --report private/update-position-e1-next.json
# Use build/sanitize/infantry-update-position-e1-vectors for sanitizer replay.
# Add --uncached for an inspection-cache control. Use new private path names.
```

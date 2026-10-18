# Ordinary Cell visibility change

The stock-E1 path through base `0x62FCA0 -> 0x499FC0` now has a readable,
SDL-free implementation. It performs the actual map lookup, reveal counter and
Cell field mutations, decides whether presentation changed, and forwards the
exact old-visibility notification byte to the already recovered `0x568520`
resident-discovery projection. The large mask calculator and effect children
remain explicit boundaries, so this checkpoint does not schedule sight or alter
the running Boot Camp world.

## Exact boundary

The supplied executable is 4,485,392 bytes, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Embedded1.08, supplied1.006 lineage, reported no-CD provenance and pristine
authenticity remain distinct. Original instructions execute only in the private
research fixture; the application never reads or executes the executable.

`tools/verify_cell_visibility_change.py` pins four complete ranges / 145
instructions:

| Base range | Recovered role |
| --- | --- |
| `62FCA0..62FCBC` | three-argument boolean wrapper |
| `499FC0..49A0E9` | complete Cell visibility parent |
| `47C840..47C89A` | stock-E1 counter-decrement child |
| `548070..5480A8` | actual word-Cell map lookup/fallback store |

The verifier pins calls to mask calculator `6A8D40`, redraw `6AADD0`, resident
projection `568520` and local refresh `47BE00`. Those four children remain
supplied. The exact stock E1 call chain supplies final argument zero; the sibling
increment child `47C8A0` is refused rather than inferred.

## Recovered behavior

The wrapper forwards Cell point, House and final argument, then normalizes the
parent's low-byte result. Under the verified zero argument the parent preserves
this order:

1. Look up the signed-word point through the actual 512-wide table. A miss
   immediately writes the shared fallback point.
2. Save whether Cell flag `+140` bit 1 was clear. The notification byte is true
   when that bit was clear or Cell flag `+12C` bit 3 was clear.
3. Clear low-byte flag `+140` bit 6 and set bit 1, preserving all other bits.
4. Run exact `47C840`: an initial counter of one first stores zero, every value
   then decrements with 32-bit wrap, and the resulting flags depend on bits 3/4
   at `+12C`, sign of counter `+130`, and bit 5 at `+140`.
5. Query supplied primary and secondary mask values in that order. Changed bytes
   store to `+120/+121`; primary `FF` sets `+12C` bit 4 and secondary `FF` sets
   `+140` bit 0. These flag stores occur even when the byte was already `FF`.
6. If the initial notification or either mask byte changed, request redraw and
   invoke `568520(Cell, House, notification)` in order. Otherwise return false
   after the counter/flag work without either child.
7. Independently request `47BE00` when bit 1 is now set, it was previously clear,
   and the supplied rules word has bit `0x1000` set. Return the changed byte.

The notification passed to `568520` is the saved pre-mask value, not the final
changed result. Counter mutation therefore can occur on a false return. Native
callbacks observe logical operations; the original proof also audits selected
store widths/order and caller state.

## Evidence and limits

Accepted fresh evidence is
`private/boot-camp-20261018/cell-visibility-change-fresh-a3/`. Its 96 complete
wrapper/parent/map/decrement calls include 192 supplied mask calculations, 90
redraw and resident-projection calls, 15 refresh calls and six unchanged returns.
Coverage includes present/shared-fallback Cells, initial counter one/zero/negative/
positive/extreme values, all relevant low flag combinations, changed/unchanged/
`FF` mask bytes, signed Houses and refresh enabled/disabled.

Expectation SHA256 is
`33996ff417f7ec45212e3f6db53e34426966207eb14d2b815a1e8ccf09323483`.
Normal, sanitizer and uncached replays each retain 96 hits and zero misses:

- `cell-visibility-change-replay-normal-a2.json`
- `cell-visibility-change-replay-sanitize-a2.json`
- `cell-visibility-change-replay-uncached-a2.json`

Fresh original generation took 0.083 seconds. Final comparison bodies took
0.006, 0.296 and 0.005 seconds; complete audited invocations took 0.150, 0.480
and 0.271 seconds. The first restricted invocation ended with SIGILL. The first
host run exposed a missing exact-address oracle override, then `fresh-a1` exposed
an untouched fallback sentinel mismatch. `fresh-a2` passed but every case took
the changed branch; `fresh-a3` added six exact unchanged paths and is accepted.
No failed comparison was accepted.

This does not recover mask calculator `6A8D40`, redraw internals, local refresh,
the `47C8A0` increment branch, structure Cell membership, startup spread arrays,
sight scheduling, fog/shroud drawing or objective UI. The production application
does not call this kernel. No Windows action, download, runtime executable read
or public/generated/lifted code was introduced. Only Apple Silicon macOS is
tested.

## Reproduce and next integration

```sh
./build.command
./test.command

env DEVELOPER_DIR=/Library/Developer/CommandLineTools \
  PYTHONHASHSEED=0 PYTHONPATH=tests:tools \
  build/tools-env/bin/python -B tools/run_evidence.py \
  --audit private/cell-visibility-change-next.audit.json \
  tests/compare_cell_visibility_change.py \
  --exe private/official-1006-probe/game.exe \
  --native build/native/cell-visibility-change-vectors \
  --expectations private/boot-camp-20261018/cell-visibility-change-fresh-a3/expected.json \
  --report private/cell-visibility-change-next.json
```

Fresh original execution requires the authorized Mac-host JIT context and a new
private destination. Add `--uncached` before the comparison driver for the
inspection-reuse control.

Next recover the required stock branch of visibility-mask calculator `6A8D40`
and verified spread initialization/ownership. Then compose actual Boot Camp
structure Cell membership and ordinary SDL movement-driven Techno sight through
the recovered reveal and discovery chain.

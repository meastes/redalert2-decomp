# Invocation-local inspection reuse

[run_evidence.py](../tools/run_evidence.py) runs an existing evidence driver with
optional reuse of immutable-input binary inspections. This is supported test
infrastructure, separate from the closed method assessment and private pilot.
It changes neither native runtime code nor the driver's existing validation.

Only already loaded `verify` functions owned by `tools/verify_*.py` are installed.
Aliases of one function share one cache. Keys include the exact binary bytes,
argument types, scalar values and keyword names. Bool/int and floating-point bits,
including signed zero, stay distinct. Mutable arguments, Paths and unsupported
types bypass reuse. Exceptions are not cached. Insertions and every returned hit
use independent deep copies, preventing callers from changing later inspections.
Aliases are restored on exit, including aliases imported during the invocation.
The cache dies with that invocation; there is no disk cache or cross-run reuse.

Original routines, original results, fixture construction, native comparisons and
mutable map/actor state are never cached by the inspection helper. A separate
explicit whole-generation protocol is now available for nine reviewed drivers;
see [ORIGINAL_RESULT_REUSE.md](ORIGINAL_RESULT_REUSE.md). `--uncached` controls
inspection reuse only. Inspectors first imported
after installation may run uncached. This affects performance, not validation.
The supported inspectors read their supplied binary bytes/scalars; source hashes
and final guards protect their implementation. Do not apply this helper to a
function with hidden mutable inputs or side effects.

The wrapper requires explicit `--exe` and `--native`. Before and after execution
it fingerprints both files, explicit secondary runners/derived-data files, and
the replay expectations/original receipt when present. For drivers declaring
`SOURCES`, the source guard covers that declaration, transitive local Python
imports (including imports in functions), and quoted native headers. It records
`source_guard_scope=driver-dependency-closure-v1` and all guarded hashes in the
audit. An unrelated checkout edit does not invalidate this invocation. Drivers
without `SOURCES` retain the conservative `whole-source-legacy` guard. Relevant
source, input or runner changes during a run still fail; a rebuilt runner is a
new invocation. Default data dependencies retain the driver's own identity
checks. Existing driver identity,
receipt, input, output and runner guards still execute. Changed identities fail
the wrapper. A separate **new private audit** records those identities, arguments,
cache statistics, elapsed time and the driver's result hash. It is supplemental
to the driver's evidence receipt and cannot replace it. An uncached control uses
the same wrapper and guards with `--uncached`.

```sh
PYTHONPATH=tools:tests build/tools-env/bin/python -B -m unittest -v test_inspection_reuse

build/tools-env/bin/python -B tools/run_evidence.py \
  --audit private/map-depth-1006/reuse-replay-new.audit.json \
  tests/compare_ground_drive_stores.py \
  --exe private/official-1006-probe/game.exe \
  --native build/native/ground-drive-advance-vectors \
  --expectations private/map-depth-1006/ground-drive-stores-v1/expected.json \
  --report private/map-depth-1006/reuse-replay-new.json
# Put --uncached before the driver for an independent control, with new output paths.
```

Use `--output` and a new directory instead of `--expectations`/`--report` for fresh
original execution; the usual authorized host JIT context is still required.
Never use this wrapper to bypass changed-source proofs or original receipt guards.
Keep uncached controls at verification boundaries and record the actual command
and timing. `nested_inspection_seconds` is inclusive across nested inspectors and
can exceed wall time; `elapsed_seconds` and externally measured CLI time describe
the invocation.

The first supported-tool controls retain equal executable/source/input/runner/
expectations identities and pass the same native comparisons:

| Replay | Results | Uncached CLI | Reused inspection CLI |
| --- | --- | --- | --- |
| Selected Drive stores | 594 | 10.368s | 1.105s |
| Complete Unit caller/world | 56 | 66.342s | 4.454s |

The world run has 25 inspection hits /23 misses; the small run has 1 hit /5 misses.
Both pairs ran while the separate original-refresh queue was active, so scheduling
was not controlled. These are measured command-pair costs, not project-wide or
gameplay speedups. The private commands, logs, audits and result-identity comparison
are under `private/map-depth-1006/drive-store-candidate/supported-reuse-*`.
Twelve focused regression tests cover hits/misses, exact scalar types/bits,
mutable-input bypass, defensive copies, exception behavior, alias restoration,
invocation separation, verifier scope and binary/source/CMake/runner/receipt guards.

A separate fresh original run through the wrapper also executes all 11,026
Advance calls. Its 594 commands, original expected streams, labels, inspection/
source/input/runner identities and store counts equal the uncached canonical
suite. The unchanged original routines really execute; reuse does not substitute
their results. This validation takes 30.984s during the concurrent refresh and is
not a speed comparison. Its separate expectations and audit are private under
`drive-store-reuse-fresh-validation/` and `drive-store-candidate/reuse-fresh*`.

# Guarded reuse of complete original generations

Original execution dominated the last terminal-Advance refresh: 10,160.069s
aggregate original generation versus 95.050s of reported native comparisons
(fresh/normal/sanitizer across 26 families). Wall time was 5,505.868s with at most
two original-test processes. Terrain-runtime comparison time was not separately
reported. These costs justified separating original provenance from native
implementation identity; they are not game performance measurements.

`tools/original_results.py` provides **opt-in, persistent whole-generation reuse**.
It never caches native execution or native pass/fail. It is separate from the
invocation-local immutable inspection cache in [INSPECTION_REUSE.md](INSPECTION_REUSE.md).
No gameplay, runtime reads, original addresses or recovered algorithms change.

Full-family cache population during the later Process join gives these guarded
wall measurements. Every normal/sanitizer hit executes its current native
comparison; original command/label/output streams remain identical to the prior
family proof.

| Full family | Fresh miss | Normal hit | Sanitizer hit |
| --- | --- | --- | --- |
| Moving Unit world | 1,168.187s | 9.304s | 10.916s |
| Shared ground world | 1,680.606s | 10.374s | 13.633s |
| Owned command world | 990.793s | 12.760s | 19.114s |
| Owned Unit processes | 988.848s | 17.699s | 20.184s |
| Owned Unit world | 852.566s | 12.418s | 18.273s |
| Owned Advance world | 1,117.969s | 13.591s | 18.586s |
| Owned Advance runtime | 801.488s | 17.859s | 27.927s |

Receipts and immutable audits:
`private/map-depth-1006/process-join-candidate-20261017/refresh.json` and the
corresponding family folders. These compare fresh generation with replay.
Same-source replay already existed; the new protocol also permits eligible
native C++/CMake and runner changes while preserving original provenance.
The first population still pays the full generation cost. These bounded timings
are not a project-wide speedup or game performance measurement.

The v1 checkpoint has a known cross-command limitation: its full environment
fingerprint includes `CODEX_TOOL_CALL_ID` and `CODEX_SANDBOX`. These measurements
are valid within one coordinating command, but a separate Codex command changes
the key. This was measured before claiming cross-command reuse. A separate
versioned fix must retain those fields as invocation metadata outside the key
and prove hits across actual commands; old v1 receipts must remain unchanged.

## Supported drivers

Eight reviewed `tests/compare_*.py` drivers opt in explicitly:

- `compare_ground_drive_stores`
- `compare_moving_unit_world`
- `compare_shared_ground_world`
- `compare_owned_unit_world`
- `compare_owned_unit_processes`
- `compare_owned_command_world`
- `compare_owned_advance_world`
- `compare_owned_advance_runtime`

The seven expensive world/movement families represent about 75.5% of the previous
aggregate original-generation cost. This is coverage of a measured workload,
not a measured project-wide speedup. Their original generators use Python/original
routines and supplied data; they do not invoke the current native runner to
construct original inputs. Both pilot and full scopes have separate keys.
Other drivers retain existing behavior. In particular, `compare_terrain_runtime`
uses native-produced inputs and is **not supported**. Adding a driver requires
reviewing its generator and transitive helpers, input sources, nondeterminism and
any native/subprocess producers before opting in. Do not merely exclude a native
producer from provenance because its output is called an original input.

## Identities and receipts

Default is **off**. Existing `--expectations` replay remains strict, including its
mixed source identity checks. Cache mode cannot combine with `--expectations` or
`--report`; it requires a new output directory outside the store. Historical
receipts cannot be imported or silently relabeled. The first use of each new key
executes originals and the current native comparison before publishing an entry.
The existing closed 200-record gameplay closure remains pinned to its original
sources; this tooling update does not regenerate it or reopen its finalizer.

Each key includes:

- exact executable, supplied inputs and recursive asset-tree hashes; implicit
  retained disc executable for the drawing families;
- all original inspection/data identities, nested fixtures, input associations,
  scope options and deterministic seed/order construction;
- declared Python source dependencies plus the static transitive local import
  closure, including imports inside functions, oracle/service construction,
  verifiers, comparison helpers, the cache and audit tools;
- interpreter bytes/version/flags, stdlib files, Unicorn/Capstone/PE library trees
  including native libraries, environment bootstrap files, OS/architecture and
  import paths; every environment variable value is hashed rather than exposed.

Require Python `-B` and `PYTHONHASHSEED=0`. Seeded original-case generation remains
in the fingerprinted driver/helpers. Only C++/header/CMake entries in named source
maps and the current native runner are excluded from the **original** key. All
other identity fields remain exact. This is deliberately conservative: Python
helper/test, data, environment or research-runtime changes can require a fresh
original generation even when behavior would have stayed the same.

Every invocation still fingerprints and executes the current native runner.
Existing ordered-state/output comparisons and malformed-input/native guard checks
still run. The new report keeps current full source/runner identities, explicitly
states whether originals executed and records the original key and origin hashes.
A hit validates the untouched original receipt and every existing structural/scope
guard against its historical identity **after** matching current original
provenance. It never substitutes old identities into a current report. The outer
`run_evidence.py` audit retains its full before/after source/input/runner guards.

A store entry contains unchanged `expected.json` and `report.json` bytes plus a
manifest with provenance, origin paths and both content hashes. Complete entries
are published by same-filesystem directory rename after writing/fsyncing files.
Incomplete staging directories are never looked up. Missing, corrupt, symlinked
or mismatched entries fail closed; they are not silently replaced. Concurrent
publishers must agree on complete command/expected/label streams. Existing entries
and receipts are never replaced, including by a fresh-original control. This is
local evidence integrity, not independent acceptance or proof of original startup,
whole-frame fidelity or whole-game completion.

## Commands

Run from the project root. Choose new private output/audit paths each time.
The usual authorized Mac host JIT context is required on a miss or refresh.

```sh
PYTHONHASHSEED=0 PYTHONPATH=tools:tests \
  build/tools-env/bin/python -B tools/run_evidence.py \
  --audit private/reuse-stores-01.audit.json \
  tests/compare_ground_drive_stores.py \
  --exe private/official-1006-probe/game.exe \
  --native build/native/ground-drive-advance-vectors \
  --original-cache private/original-results \
  --output private/reuse-stores-01
```

Repeat with a **new** output and audit path for a hit. Use the sanitizer runner
with those new paths for a separate current sanitizer comparison. Rebuilt runners
and changed C++ sources can share original expectations when original provenance
still matches. A changed original dependency selects a different key and executes
fresh originals. Old entries stay available under their old keys.

Append `--original-cache-mode refresh` to execute fresh originals as a control.
It never reads cached outputs into generation; after successful native comparison
it checks the complete command/expected/label streams against any retained entry
for that key. A mismatch fails and preserves both generations. `--uncached` before
the driver disables **inspection** reuse only; it does not disable original-result
reuse. To disable the latter entirely, omit `--original-cache`.

```sh
PYTHONPATH=tools:tests build/tools-env/bin/python -B \
  -m unittest -v test_original_results test_inspection_reuse
PYTHONPATH=tools:tests build/tools-env/bin/python -B \
  -m unittest discover -s tests -p 'test_*.py'
./test.command
```

## Validation and measured costs

The private pilot commands, logs, audits, origins, cache entries and timing records
are under `private/original-result-reuse-20261017/`. Final-source invocations and
validation are in its `final/` subdirectory. Their wall times are:

| Pilot | Fresh miss | Normal hit | Sanitizer hit |
| --- | --- | --- | --- |
| Full Drive stores | 17.084s | 1.410s | 3.082s |
| Shared-world pilot | 86.681s | 9.374s | 14.736s |

The final Drive refresh control takes 24.503s. The initial shared refresh control
takes 93.330s and retains its earlier tool/key identity; final fresh streams match
it exactly, without importing that origin into a new key. Scheduling was not
controlled. These are bounded measurements, not a project-wide speedup. Full
source guards and distinct normal/sanitizer runner identities pass. See the
opening handoff for regression counts and review/repair limitations.

A full Drive-store generation covers 594 sequences and
11,026 original Advance calls. The bounded shared-world pilot exercises distinct
actors with complete original drawing and warm shared state; it is not the full
world-family matrix. The initial pilots each run a fresh miss, normal hit, sanitizer
hit and fresh control. After the report-label/seed-guard refinement, the final Drive suite repeats
all four modes and the final shared pilot repeats miss/normal/sanitizer with fresh
current originals. Native runner identities remain distinct; control streams must agree.

Focused tests cover changed native source/runner reuse with real subprocess
execution, current runner failures on hits, exact whole-sequence retention,
original code/data/seed/scope/runtime invalidation, explicit producer dependencies,
legacy strict validation, changed-during-run guards, corrupt/partial/symlinked
entries, failed publication and immutable fresh controls. Larger supported families
share this protocol; their full expensive matrices are not all repopulated merely
to test infrastructure. A future first miss still pays original-generation cost.
Manual implementation/review/repair time was not measured separately. Retained
failed attempts and measured command costs belong in the private pilot record.

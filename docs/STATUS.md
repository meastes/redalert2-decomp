# Original-target status

As of 2026-10-20: the user activated the sustained original-target recovery goal.
Batches A1–A10 are accepted; the goal is currently paused. Full decompilation and the later
native port remain incomplete. This is the canonical concise recovery status; implementation
owners update it with accepted evidence, not every speculative inventory change.

| Scope | Verified starting point |
| --- | --- |
| Exact supplied input/output | 4,485,392 bytes; SHA256 `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f` |
| Accepted nonoverlapping source regions | 6,763; not independently verified original functions |
| C++-compiled matched body bytes | 215,781 |
| Separate frozen NOP padding | 57,572 bytes |
| Remaining original `.text` scaffold | 3,496,452 bytes; not all classified as code |
| Other original material | Data/resources; PE headers, file padding, overlay; implicit zero tail |
| Source reproduction/build | A10 historical composition exact in 44.156s; migration fresh tracked-source build recorded below |
| Library/game code split | Partial: 8,245 exact archive-section identity bytes; no blanket exclusion/source credit |
| Native phase | Preserved at `historical/native-reconstruction/`; adaptation deferred |

[Batch A10](ORIGINAL_TARGET_BATCH_20261020_A10.md) identifies the latest accepted
manifest, source-reproduction commands, costs and independent review.
[Batch A1](ORIGINAL_TARGET_BATCH_20261020_A1.md),
[A2](ORIGINAL_TARGET_BATCH_20261020_A2.md),
[A3](ORIGINAL_TARGET_BATCH_20261020_A3.md),
[A4](ORIGINAL_TARGET_BATCH_20261020_A4.md) and
[A5](ORIGINAL_TARGET_BATCH_20261020_A5.md) and
[A6](ORIGINAL_TARGET_BATCH_20261020_A6.md) and
[A7](ORIGINAL_TARGET_BATCH_20261020_A7.md) and
[A8](ORIGINAL_TARGET_BATCH_20261020_A8.md) and
[A9](ORIGINAL_TARGET_BATCH_20261020_A9.md) remain preserved. The full-file ledger
accounts for every file byte while preserving unresolved categories.
[Build setup](ORIGINAL_TARGET_BUILD.md) retains the initial baseline and tools. [Handoff](HANDOFF.md) defines next work;
[process](ORIGINAL_TARGET_PROCESS.md) defines the completion boundary.

Inventory is not a source-completion denominator. Baseline Ghidra found 8,077
function hypotheses; the separately frozen seeded pass found 16,331, changed
2,257 earlier bodies and removed 550 earlier entries. It retains 2,764
noncontiguous bodies, 993,622 executable bytes outside bodies, nine body bytes
without instruction coverage and six failed C exports. Successful decompilation
does not verify a function, ABI, source match or gameplay behavior.

Future status updates must account separately for C/C++ body bytes, compiler
padding, original machine-code scaffold, justified original handwritten assembly,
identified library components, data/PE metadata and unresolved ranges. Preserve
exact input/tool/manifest identities and prior accepted receipts. A batch can be
accepted without completing the phase; do not call original-byte reassembly
source recovery or use a shrinking guessed function list to claim completion.

A6 independently refined 347 original unknown-gap partitions while retaining the
baseline function rows byte-for-byte. A contradicted seeded non-return annotation
explained omitted cleanup fallthrough instructions. Thirteen unsupported original
gaps remain refused; no compiler-derived bounds or cross-pass body/gap mixing.
See A6 for the frozen original evidence, owner recheck and preserved unknown suffixes.

A7 adds 31 initializer-like and 55 conditional cleanup intervals. The latter use
55 independently refined original gap partitions; five unsupported endpoints
remain refused. Initializer21 size misses remain preserved. New source/ABI/order,
fresh COFF mappings and actual full output/ledger have independent artifact review.

A8 adds 19 initializer-like and 34 virtual-call loop intervals. Original shift
variation and four signed failure checks/reloads are preserved. Two unsupported
initializer endpoints remain refused. The full 541-byte pow archive identity
(including the prior 25-byte wrapper) is separate evidence with zero source credit,
no library exception and no ledger reclassification.

A9 combines source work by both medium workers: 24 append and 20 live registry
lookup/allocation intervals. Owner independently reviewed all accepted source;
original gap refinements were independently reviewed by the other worker. Three
cached lookup candidates remain zero accepted after two bounded attempts. Larger
nonleaf initialization/control-flow models are next; usage efficiency is unmeasured.

A10 adds one larger nonleaf initializer and 57 factory-like wrappers. A coherent
seeded-only original CFG repair precedes all factory source; 15 unresolved entries
remain excluded. Three larger unique models failed bounded source attempts and
remain zero accepted. Body bytes, padding, library identity and scaffold stay separate.

## Canonical source migration

All 6,763 accepted source files (2,318,875 source-file bytes) are tracked under
root `src/recovered/`, preserving each A10 source SHA256. No new recovery credit.
The canonical manifest contains no original instruction-byte hex or timestamped
machine paths. All 2,968 declared native moves retain exact file contents/modes;
`manifests/native_archive.json` records their original paths and hashes. Private
source experiments/manifests/receipts remain unchanged. Active fresh build uses
tracked authored tooling and canonical source; no ignored Python execution.
See [migration verification](ORIGINAL_TARGET_MIGRATION_20261020.md).

Migration final fresh build: **6,763 tracked sources**, 39 accepted-only compiler
groups, all 4,485,392 packaged bytes exact at target SHA256, **300.992s**.
Receipt: `build/migration-final-a10/build-receipt.json`. Source/extent accounting
unchanged; all 2,968 native moves preserve contents/modes. Tool suite:25 tests.

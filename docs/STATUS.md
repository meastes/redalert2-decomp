# Original-target status

As of 2026-10-20: the user activated the sustained original-target recovery goal.
Batches A1–A15 are accepted; the user has resumed the goal after `f0f7e6f1`. Full decompilation and the later
native port remain incomplete. This is the canonical concise recovery status; implementation
owners update it with accepted evidence, not every speculative inventory change.

| Scope | Verified starting point |
| --- | --- |
| Exact supplied input/output | 4,485,392 bytes; SHA256 `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f` |
| Accepted nonoverlapping source regions | 6,834; not independently verified original functions |
| C++-compiled matched body bytes | 222,597 |
| Separate frozen NOP padding | 58,084 bytes |
| Remaining original `.text` scaffold | 3,489,124 bytes; not all classified as code |
| Other original material | Data/resources; PE headers, file padding, overlay; implicit zero tail |
| Source reproduction/build | A15: fresh 6,834 canonical sources / 50 groups, complete packaged file exact in 348.409s |
| Library/game code split | Partial: 8,245 exact archive-section identity bytes; no blanket exclusion/source credit |
| Native phase | Preserved at `historical/native-reconstruction/`; adaptation deferred |

[Batch A15](ORIGINAL_TARGET_BATCH_20261020_A15.md) identifies the latest accepted
manifest, source-reproduction commands, costs and independent review.
[Batch A1](ORIGINAL_TARGET_BATCH_20261020_A1.md),
[A2](ORIGINAL_TARGET_BATCH_20261020_A2.md),
[A3](ORIGINAL_TARGET_BATCH_20261020_A3.md),
[A4](ORIGINAL_TARGET_BATCH_20261020_A4.md) and
[A5](ORIGINAL_TARGET_BATCH_20261020_A5.md) and
[A6](ORIGINAL_TARGET_BATCH_20261020_A6.md) and
[A7](ORIGINAL_TARGET_BATCH_20261020_A7.md) and
[A8](ORIGINAL_TARGET_BATCH_20261020_A8.md) and
[A9](ORIGINAL_TARGET_BATCH_20261020_A9.md) and
[A10](ORIGINAL_TARGET_BATCH_20261020_A10.md) remain preserved. The full-file ledger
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

## A11 readable-source checkpoint

17 new readable initializers add1,581 body bytes and51 padding bytes.34 previously
accepted serializers now use one documented shared COM header; that cleanup
earns zero recovered bytes. Named IID/import roles are evidenced, concrete class
identities and remaining initializer fields stay unknown. Most source still has
formatting/layout/type/organization debt. Both family generators preserve manual
canonical edits by writing new review candidates only.32 tool tests pass.

Fresh complete receipt: `build/quality-a11-fresh/build-receipt.json`,
SHA256 `2de48e86b50bfa2bd13b6507b816d50b21f883aaa45e493bf3c3f8d805b12bb2`.
All4,485,392 packaged bytes match target SHA256; raw linker output remains
7,606,784 bytes and differs, with retained metadata and3,127,748 zero-tail bytes
explicitly checked. Duration 290.264s includes input validation through
packaging, not total source/review/model effort. Goal remains paused; no native
port/playability/full-decompilation claim.

## One-time accepted-source catch-up

[Scope/evidence](ACCEPTED_SOURCE_CATCHUP_20261020.md) and
[purpose navigation](RECOVERED_SOURCE_INDEX.md):823 existing functions now have
descriptive operation names;789 formerly one-line sources use readable templates
and four neutral shared storage views.34 persistence serializers include the
required SavePersistableCollection_00658940 operation name. Concrete game classes
and unresolved field roles remain unknown. All5,957 other sources are unchanged.

Zero recovered-byte credit; all prior interval/body/padding/scaffold accounting,
options and numeric reference bindings are preserved.35 synthetic tool tests,
focused823 complete extents/actual bindings and one fresh full build pass.
Catch-up receipt: `build/catchup-fresh/build-receipt.json`, **282.520s**,
SHA256 `3827f2cd5cca62713f91da77e94fa10e63557899bc386ee7bfe842cf6157b28a`. Regeneration preserved canonical manual comments and named sources.
Goal is still paused and its condition unchanged. This catch-up creates no permanent
cleanup lane or further recovery assignment.

## Descriptive actual source paths

[Bounded correction](ACCEPTED_SOURCE_PATHS_20261020.md): exactly823 byte-identical
source moves into `address_offsets/`, `word_sequences/` and `persistence/`, using
descriptive operation filenames with address suffixes. No wrappers or copies at
old paths; all5,957 other sources unchanged. Canonical paths drive build and all
three family generators; the index supplements the actual source tree. Compiler
populations/options/order, bindings, coverage and source hashes remain unchanged.
Historical receipts stay unchanged, with a separate tracked old/new-path ledger.

39 focused tests and actual three-generator regeneration/manual-preservation
checks pass. Single fresh complete build: `build/named-paths-fresh/build-receipt.json`,
**281.267s**, receipt SHA256
`a00888781d3bf29d62f2b58936a3d8f79219097f0dfeecd03eed231b710723c8`.
All4,485,392 packaged bytes match the target SHA256. Raw linker output differs
at7,606,784 bytes; four payloads and3,127,748 zero-tail bytes checked before
original metadata retention. Independent bounded review and limits are recorded
in the correction note. Zero new recovery; goal remains paused and unchanged.

## A12 connected recovery

19 new exact regions add **2,358 body bytes +138 frozen padding bytes**.17word-
storage copies share a16-byte prefix/24-byte view; seven existing initializer/copy
pairs now have one class declaration each, justified by both original dispatch
tables and field/ABI evidence. Seven initializer paths/declarations change with
zero new credit. Two message helpers share observed0x24gadget/0x4cnode declarations;
constructor bodies and HSV remain unmatched, not complete classes.

Historical e641-target lifecycle, shadow/color and message proofs now actively
guide assignments and source interfaces; their supplied/native boundaries remain
explicit. [A12](ORIGINAL_TARGET_BATCH_20261020_A12.md) separates matching coverage,
actual reused knowledge/architecture, remaining links, failures and costs.
59 focused tests pass; actual three-family regeneration preserves manual edits.
Fresh complete build: `build/recovery-a12-fresh/build-receipt.json`, **288.830s**,
receipt SHA256 `f00d3ce0441d1557968a59862145193b23ad663525d8bfa7699c553d3bcd5c9b`.
All supplied bytes match; raw linker output still differs. Source ledger SHA256
`a423ff6fc9efa2f75baa810f23eddda7fd6f0ee303fcf7617a640e11271b5ede` overlays
current accepted source without changing prior classifications/archive evidence.
The sustained goal remains active and incomplete; native porting remains later.

## A13 connected source

Seven new regions add395body/21padding: actual gadget/message constructors,
raw font color/clipping exchanges, ordered RGB blending, link insertion and
nonzero-argument dispatch. Shared declarations correct node30 to a UTF16 pointer,
connect the bounded link prefix and preserve actual base construction. Full fresh
6,806-source/46-group build matches every target byte in324.306s;61 tool tests
and all three connected-family regenerations pass. The larger drawing caller,
endpoint traversals and flag refresh remain unmatched. The final source ledger
retains8,245 archive-identity bytes,16 instruction/data-conflict bytes and9
body-without-instruction bytes, with zero library completion exceptions. See
[A13](ORIGINAL_TARGET_BATCH_20261020_A13.md) for exact hashes, independent reviews,
failed recipes, actual costs and next original-only evidence. Goal remains active
and incomplete; no native/playability/full-decompilation claim.

## A14 typed array construction

Seventeen new exact regions add2,067body/157padding. Real element/owner array
construction retains supplied-storage selection, allocation-failure ownership,
actual strides/partial element writes and five qualified base/final dispatch
sequences. Two shared headers and existing tracked renderer/plans/templates keep
source readable and regenerate all17 accepted sources unchanged. Three ordinary
induction-anchor misses, four cookie models and the connected Cell pair remain
closed at zero, with all original endpoint/reference holds preserved.

Fresh6,823-source/48-group build matches every target byte in331.621s. ReceiptSHA256
`d161b2f9f629a8387528c76f1e3e015ac3fcdafac47758425982a9cae5940c81`.
Two reviewed closed policies explicitly omit the known48-byte implicit compiler
iterator from each fresh source group;96generated discard bytes earn zero original
source/body/padding/library credit. Original40AED0 remains scaffold, with no new
coverage exception.73focused tool tests pass, including adversarial policy refusals.
Ledger SHA256`59333b09ecf5919eedb295625cc1aa9a0953e3191222a137bbd3124778d953e6`
preserves all previous archive/unknown/conflict labels. Independent final artifact
review passes, SHA256`a4642280749b916fabda1f26bce68f5227be2ae768a85140cb3f019f4f1c6fa3`; no independent
compiler/linker rerun. See [A14](ORIGINAL_TARGET_BATCH_20261020_A14.md) for source,
policy/review identities, actual attempts/failures, cost scope and next selection.
The sustained goal remains active and incomplete; native adaptation remains later.


## A15 — storage construction and coordinate conversion

Eleven regions add 415 body bytes and 145 frozen NOP bytes: nine empty word-vector
constructors and two signed pair conversions. Existing24-byte storage declarations
are reused; source fields, signed truncation/narrowing, live identities and ordered
writes remain explicit. Canonical plans/templates reproduce all eleven sources
and three header dependencies using the existing renderer. Most original code
remains unrecovered.

Fresh complete build `build/recovery-a15-fresh/` compiles all 6,834 canonical sources
in 50 groups and matches all supplied bytes in348.409s. Receipt SHA256:
`f73979fbdc275732d84801c615586b9ce7c2d4b8e9e6eb74a2fd8137245f6259`.
Final ledger SHA256:
`08a400d47f92f5166931261fb5f95cd5532f741a15b43cbb613130fac97f2ed6`.
No new library exception/compiler-output allowance; existing8,245 archive-identity
bytes and unresolved labels remain intact. Name-list/filter/projection/INI parser
models retain zero accepted bytes after bounded trials and justified corrections.
Whole padding/boundary holds remain excluded; failed provisional APIs are private.
Independent final artifact review passes, SHA256
`b02ceb900c6ff36eb0f833cacf9ec5929c497cb069e9e78d3b8575955a4634c4`. All 6,834 actual fresh extents, bindings, placements,
logical payloads, zero tails, packaged bytes and ledger were checked without
rerunning the compiler/linker.

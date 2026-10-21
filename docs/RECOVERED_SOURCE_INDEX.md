# Recovered source by supported purpose

This index navigates understood operations without assigning unverified concrete
game classes. The completed catch-up changed **823 already-accepted sources**
without changing matching coverage. Later A12 adds19 regions and A13 adds7 connected regions, described below. Those original823have descriptive actual filenames
with stable address suffixes under `address_offsets/`, `word_sequences/` and
`persistence/`. This index and the [family map](../manifests/source_families.json)
supplement the purpose directories in the actual source tree. The [canonical manifest](../manifests/original_target.json)
is authoritative for every entry's source, symbol, population/options and hashes.

| Supported purpose | Sources | Representative named entry and source | Existing evidence |
| --- | ---: | --- | --- |
| Guarded scaled unsigned address difference | 331 | `GetGuardedScaledOffset_0040b210`, VA `0x0040b210`, [GetGuardedScaledOffset_0040b210.cpp](../src/recovered/address_offsets/GetGuardedScaledOffset_0040b210.cpp) | [A4](history/ORIGINAL_TARGET_BATCH_20261020_A4.md) |
| Compare counted word sequences | 154 | `EqualWordSequences_0040b610`, VA `0x0040b610`, [EqualWordSequences_0040b610.cpp](../src/recovered/word_sequences/EqualWordSequences_0040b610.cpp) | [A3](history/ORIGINAL_TARGET_BATCH_20261020_A3.md) |
| Find first matching word index | 304 | `FindFirstWordIndexGuarded_0040b730`, VA `0x0040b730`, [FindFirstWordIndexGuarded_0040b730.cpp](../src/recovered/word_sequences/FindFirstWordIndexGuarded_0040b730.cpp); ordinary `FindFirstWordIndex_0040b840`, [FindFirstWordIndex_0040b840.cpp](../src/recovered/word_sequences/FindFirstWordIndex_0040b840.cpp) | [A3](history/ORIGINAL_TARGET_BATCH_20261020_A3.md) |
| Save persistable collections through COM | 34 | `SavePersistableCollection_00658940`, VA `0x00658940`, [SavePersistableCollection_00658940.cpp](../src/recovered/persistence/SavePersistableCollection_00658940.cpp) | [A11](history/ORIGINAL_TARGET_BATCH_20261020_A11.md) |

Each family map lists all member addresses; the canonical manifest supplies all
current descriptive names, decorated symbols and source paths. To list a family:

```sh
python3 - <<'PY'
import json
from pathlib import Path
catalog = json.loads(Path('manifests/original_target.json').read_text())
for row in catalog['regions']:
    if row.get('source_quality_family') == 'word-sequence-search':
        print(hex(row['entry']), row['semantic_name'], row['source'])
PY
```

## Address and sequence primitives

[Four bounded x86 storage views](../src/shared/word_sequence_views.hpp) describe
observed fields; unique synthetic per-address owner classes are retained. Shared
offsets do not prove original class identity or justify unifying game classes.
All fields retain their original types/widths, and unknown words remain named by
offset. Compiler populations/options and address bindings are preserved.

The guarded offset methods consume a 32-bit address word and base word at `+4`.
A zero byte at `+0x0c` returns zero; otherwise unsigned wrapping subtraction is
shifted right by 1/2/3/4 (2/291/28/10 sources respectively). This is a scaled
unsigned difference, without alignment/bounds checks or a signed pointer-distance
claim. The gate and address-space roles remain unknown.

Equality compares signed counts at `+8`, then corresponding words through item
pointers at `+4`. Equal nonpositive counts succeed without element reads. Search
has 151 gated count-at-8 forms and 153 ungated count-at-16 forms. A false gate
returns zero, while exhausted search returns minus one. The sought word remains
a const reference, with its existing read timing and alias possibilities. Accepted
member-expression patterns are retained; original pure scans can hold inputs in
registers, so this is not a per-iteration memory-reload claim.

These helpers have no child calls. They interact with existing storage through
the observed views; word meanings, concrete classes and game-level callers remain
unknown. The accepted-source reference map currently contains no explicit edges
into these selected entries. Frozen original inventories retain their caller/data
references; absence from this partial map does not mean no original callers exist.

## Persistence serialization

[The shared COM view](../src/shared/com_collection.hpp) exposes the observed
collection item pointer at `+4`, signed count at `+0x10` and an opaque interface
vtable. The code writes a saved local count through slot 4, obtains IPersistStream
through slot 0, calls the PE-bound `ole32.dll!OleSaveToStream`, then calls slot 2.
The IID at `0x007afcd0` independently matches the supplied UUID library's
`_IID_IPersistStream`; the import is at IAT `0x0079a5e8`.

The count local's address escapes; item backing and queried-interface locals keep
their original reload order across calls. Preserve four signed-negative exits,
missing Release on failed save, and the signed test after Release. The actual
callee implementations, imported game data and concrete game collection classes
remain outside this family's recovered-source claim. The operation is understood
enough to name even though the original developer/class names are unknown.

## Existing readable initialization and explicit deferrals

The 17 A11 [word-storage initializers](history/ORIGINAL_TARGET_BATCH_20261020_A11.md), for
example `WordStorage_0046d1f0::initialize` in
[0046d1f0.cpp](../src/recovered/word_storage/InitializeWordStorage_0046d1f0.cpp), are linked here without source changes
in this pass. They preserve wrapped allocation sizing, supplied-storage selection,
ownership-on-null-result and dispatch-store order. Unknown fields at `0x0c`,
`0x10` and `0x14` remain explicit; no class/API identity is invented.

The other **5,957 sources are unchanged** by the catch-up, including those 17.
Opaque leaf accessors, FP/math identities, factories, cleanup/lifetime helpers and
broader game relationships are deferred rather than given speculative names.
Cleanup field-role ambiguity and guarded global-copy aliases do not become new
research assignments in this pass. Existing failures/refusals remain excluded.

The [filename correction](history/ACCEPTED_SOURCE_PATHS_20261020.md) records byte-identical
moves and current build verification. The [catch-up record](history/ACCEPTED_SOURCE_CATCHUP_20261020.md) reports prior source changes,
regeneration/compile checks and limits. This is a finite navigation/source-quality
improvement, not a claim that the remaining program or game architecture is understood.

## Connected word-storage construction and copying (A12)

Seventeen new [copy methods](../src/recovered/word_storage/CopyWordStorage_0046ce20.cpp)
use the [shared16/24-byte layouts and class declarations](../src/shared/word_storage_layout.hpp).
Seven construction/copy pairs share both original base and derived tables;
for example, [initialization0046D1F0](../src/recovered/word_storage/InitializeWordStorage_0046d1f0.cpp)
and copying0046CE20 are now declared on one owner class. The other ten copy
owners remain separate; equal offsets do not establish original class identity.
The family map lists all seven pairs and canonical paths.

Copying binds the original static base-table clear slot and allocator, preserves
self-copy writes before the comparison, signed copy bounds, wrapped allocation
sizes, live source/backing reads, unknown tail words and final dispatch identity.
Nine actual clear children already have accepted sources; two A6 boundary
refusals remain original scaffold. Historical capacity/ownership vocabulary is
reused at its exact-target scope, without importing native callback APIs or
claiming the unknown tail meanings. See [A12](history/ORIGINAL_TARGET_BATCH_20261020_A12.md)
for exact matching, source connections, costs and gaps as separate results.

## Connected message/gadget helpers (A12)

[Draw admission004CF240](../src/recovered/gadgets/AdmitDirtyOrForcedDraw_004cf240.cpp)
and [focus004CF630](../src/recovered/messages/IsFocusedMessageNode_004cf630.cpp)
now use the [same observed gadget/message declarations](../src/shared/message_gadget_layout.hpp).
The exact-target historical6F1620 caller uses both and HSV4FF050. The declarations
record the actual base projection and inspected constructor ABI; the constructor
source bodies were unmatched at A12; A13 below adds them. No complete class/draw/HSV claim follows.
Admission consumes raw32 force or the dirty byte, clears dirty only on success,
and returns full32 truth. Focus compares this with the live global owner word.
See [A12](history/ORIGINAL_TARGET_BATCH_20261020_A12.md) for historical proof reuse and limits.

## Connected construction, links and font state (A13)

[The gadget constructor](../src/recovered/gadgets/ConstructGadgetState_004cefe0.cpp)
and [message constructor](../src/recovered/messages/ConstructMessageNode_006f15c0.cpp)
are actual C++ constructors on the existing shared classes. The derived constructor
calls the recovered base constructor on the same receiver, then installs the node
dispatch table. The node's `+0x30` is a UTF-16 text pointer, as passed directly to
wide length and drawing children; the earlier native adapter's integer slot is
not the original representation. The obsolete failed `Initialize...` method
prototypes have been removed. Padding at base `+0x1f` and node `+0x42/43` remains
untouched; insertion, rather than construction, supplies style bit15.

[Link insertion005390A0](../src/recovered/links/InsertAfterAndFindFirst_005390a0.cpp)
uses an observed [12-byte link prefix](../src/shared/link_prefix_layout.hpp), also
named by the gadget's next/previous pointer fields. It inserts the receiver after
the argument, repairs the following node's previous link if present, then calls
dynamic slot18 and returns its actual result. This prefix view establishes no new
concrete-class inheritance. Endpoint traversal source remains unmatched.
[Nonzero argument dispatch004CF220](../src/recovered/gadgets/DispatchNonzeroArgument_004cf220.cpp)
marks the gadget dirty and calls slot78 only for a nonzero first argument; it
retains a second unused stack argument and returns full-width truth.

The [font state view](../src/shared/font_message_views.hpp) supplies the observed
line height, packed color, clip rectangle and raw clipping byte.
[Color exchange00431430](../src/recovered/fonts/ExchangeFontColor_00431430.cpp)
and [clipping exchange00431450](../src/recovered/fonts/ExchangeFontClippingFlag_00431450.cpp)
return the prior raw word/byte. [RGB interpolation0063CF20](../src/recovered/colors/BlendRgbTowardTarget_0063cf20.cpp)
uses the factor's low byte, signed division by256 toward zero, and ordered channel
reads/stores, including alias-sensitive access. These operations connect the
historically inspected font/message path without adopting native service APIs.

The larger drawing parent006F1620, HSV conversion and flag-refresh helpers remain
unrecovered after bounded attempts. [A13](history/ORIGINAL_TARGET_BATCH_20261020_A13.md)
records strict coverage separately from these source relationships and failures.

## Typed element-array construction (A14)

[ConstructElementStorage0042D4A0](../src/recovered/containers/ConstructElementStorage_0042d4a0.cpp)
and five related constructors use [observed owner/element declarations](../src/shared/array_element_storage_views.hpp).
Each installs its actual dispatch identity, records signed count and backing,
sets the unknown byte at `+0x0c` to one, then constructs elements in supplied
storage or newly allocated storage. Ownership at `+0x0d` records the allocation
branch even on null allocation; zero count skips allocation. The types preserve
4/8-byte uninitialized elements, mixed 8-byte elements with untouched padding,
and three separately written zero bytes. Actual original class names and the
unknown flag's meaning remain unresolved; matching offsets do not merge owners.

The allocator binds original `782017`; its implementation remains unrecovered.
VC6 emits an unused vector-construction iterator as well. Its complete original
48-byte identity and metadata-only references justify explicit prelink omission,
with zero source/library/image credit; original `40AED0` stays scaffold.
[Batch A14](history/ORIGINAL_TARGET_BATCH_20261020_A14.md) separates constructor matches,
source relationships, discarded output, unsuccessful Cell models and costs.

Eleven further [array constructors](../src/recovered/containers/ConstructArrayStorageExtension_0042b620.cpp)
use [separate observed extension declarations](../src/shared/array_extension_ordinary_views.hpp).
They include byte/word scalar storage, untouched 16-byte elements, mixed 16-byte
initialization, and five base/final dispatch construction sequences with observed
`+0x10 = 0` and `+0x14 = 10` tail stores. Distinct per-address base projections
express those sequences without merging concrete original owner identities.
Three unused view hypotheses remain in that header but emit no main bodies and
earn zero credit. Three induction-pointer-anchor misses remain closed; four
count-cookie constructors remain refused because their objects emit additional
unresolved destructor helpers. Matching their main regions does not accept them.


## Empty word storage and signed coordinate conversion (A15)

Nine [empty word-vector constructors](../src/shared/empty_word_vector_views.hpp)
reuse the accepted24-byte storage view while preserving distinct dispatch bindings.
For example, [EmptyWordVector_004fa630.cpp](../src/recovered/word_storage/EmptyWordVector_004fa630.cpp)
clears backing/capacity/count, sets ownership false and growth10, then installs its
observed dispatch word. Bytes0E/0F remain untouched. Equal layout/table links do
not establish concrete game class identity.58DC70 remains held for a raw pointer
into its otherwise NOP gap.

Two [signed pair conversions](../src/shared/integer_coordinate_views.hpp), including
[CopyDiv256PairAsSignedWords_00413770.cpp](../src/recovered/coordinates/CopyDiv256PairAsSignedWords_00413770.cpp),
truncate each signed32 coordinate toward zero after dividing by256, narrow to16
bits, then write the combined pair after both source reads. Source offsets differ
across the two unknown owner types. The explicit observed output-pointer ABI is
supported; an original hidden aggregate-return API remains a hypothesis. Larger
60/30 projection candidates still miss and their unused header declarations earn
zero credit. See [A15](history/ORIGINAL_TARGET_BATCH_20261020_A15.md) for exact matching,
held regions, failed parser/filter models and build evidence.

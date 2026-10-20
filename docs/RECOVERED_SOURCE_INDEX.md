# Recovered source by supported purpose

This index navigates understood operations without assigning unverified concrete
game classes. The bounded catch-up changes **823 already-accepted sources**;
matching coverage is unchanged. All 823 now have descriptive actual filenames
with stable address suffixes under `address_offsets/`, `word_sequences/` and
`persistence/`. This index and the [family map](../manifests/source_families.json)
supplement the purpose directories in the actual source tree. The [canonical manifest](../manifests/original_target.json)
is authoritative for every entry's source, symbol, population/options and hashes.

| Supported purpose | Sources | Representative named entry and source | Existing evidence |
| --- | ---: | --- | --- |
| Guarded scaled unsigned address difference | 331 | `GetGuardedScaledOffset_0040b210`, VA `0x0040b210`, [GetGuardedScaledOffset_0040b210.cpp](../src/recovered/address_offsets/GetGuardedScaledOffset_0040b210.cpp) | [A4](ORIGINAL_TARGET_BATCH_20261020_A4.md) |
| Compare counted word sequences | 154 | `EqualWordSequences_0040b610`, VA `0x0040b610`, [EqualWordSequences_0040b610.cpp](../src/recovered/word_sequences/EqualWordSequences_0040b610.cpp) | [A3](ORIGINAL_TARGET_BATCH_20261020_A3.md) |
| Find first matching word index | 304 | `FindFirstWordIndexGuarded_0040b730`, VA `0x0040b730`, [FindFirstWordIndexGuarded_0040b730.cpp](../src/recovered/word_sequences/FindFirstWordIndexGuarded_0040b730.cpp); ordinary `FindFirstWordIndex_0040b840`, [FindFirstWordIndex_0040b840.cpp](../src/recovered/word_sequences/FindFirstWordIndex_0040b840.cpp) | [A3](ORIGINAL_TARGET_BATCH_20261020_A3.md) |
| Save persistable collections through COM | 34 | `SavePersistableCollection_00658940`, VA `0x00658940`, [SavePersistableCollection_00658940.cpp](../src/recovered/persistence/SavePersistableCollection_00658940.cpp) | [A11](ORIGINAL_TARGET_BATCH_20261020_A11.md) |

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

The 17 A11 [word-storage initializers](ORIGINAL_TARGET_BATCH_20261020_A11.md), for
example `WordStorage_0046d1f0::initialize` in
[0046d1f0.cpp](../src/recovered/0046d1f0.cpp), are linked here without source changes
in this pass. They preserve wrapped allocation sizing, supplied-storage selection,
ownership-on-null-result and dispatch-store order. Unknown fields at `0x0c`,
`0x10` and `0x14` remain explicit; no class/API identity is invented.

The other **5,957 sources are unchanged** by the catch-up, including those 17.
Opaque leaf accessors, FP/math identities, factories, cleanup/lifetime helpers and
broader game relationships are deferred rather than given speculative names.
Cleanup field-role ambiguity and guarded global-copy aliases do not become new
research assignments in this pass. Existing failures/refusals remain excluded.

The [filename correction](ACCEPTED_SOURCE_PATHS_20261020.md) records byte-identical
moves and current build verification. The [catch-up record](ACCEPTED_SOURCE_CATCHUP_20261020.md) reports prior source changes,
regeneration/compile checks and limits. This is a finite navigation/source-quality
improvement, not a claim that the remaining program or game architecture is understood.

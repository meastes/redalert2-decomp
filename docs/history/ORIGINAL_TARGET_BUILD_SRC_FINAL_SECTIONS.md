# Original-target build: sections of the earlier tree (archived)

Moved out of docs/ORIGINAL_TARGET_BUILD.md by lane O276 (quality review item 26, 2026-12-02). These sections describe
the earlier tree (`src/recovered/`, `src/shared/`, catalog `manifests/original_target/`, now the tag `src-final`) and
its candidate, plan, rename and family-generator workflow. Several tools they name were removed with that tree or
at the layout move of 2026-11-25 (for example generate_word_views.py, generate_com_collection.py,
generate_message_gadget.py, generate_copy_word_storage.py, source_ledger.py, check_plans.py, lane_tools.py,
class_inventory.py, refine_gaps.py, permute_seeds.py, ghidra_seed_pass.py, organize_by_class.py, throughput.py,
treemap.py); read them at the tag `src-final`. Relative links below were written for docs/.

## Family generation (from "Shared headers and candidate regeneration")

Family generation writes fresh candidates under ignored private/build paths.
Canonical manual edits remain authoritative until explicit promotion.
A generation test must demonstrate that current canonical comments/names/types
survive regeneration. This is part of normal batch acceptance, not a new pilot.

Candidate commands for the existing A11 families (completed first application):

```sh
python3 -B tools/original_target/generate_com_collection.py \
  --output private/my-com-candidates
python3 -B tools/original_target/generate_word_storage_family.py \
  --repository . \
  --plan tools/original_target/word_storage_family.json \
  --template tools/original_target/templates/word_storage.cpp.in \
  --exe /path/to/legitimate/game.exe \
  --evidence-inputs /path/to/private/evidence-inputs.json \
  --output private/my-storage-candidates
```

The word-storage evidence map binds the plan's `functions`, `gaps`, `facts` and
`peer_review` IDs to private immutable paths. All are hash-pinned; the exact
independent-approval status/counts/held entry must match. The plan/template carry
no original-byte payload or machine-specific paths. These commands do not compile
or promote candidates. A11 records the actual regeneration/manual-edit proofs.

Keep semantic improvements in canonical tracked source, templates/shared declarations
and existing symbol mappings. Capture names, interfaces and relationships during
recovery; generation cannot erase manual work. Descriptive function/symbol renames
and purpose-based reorganization require normal affected compiler/reference checks
and preservation of compiler populations/options and original address bindings.
These are ongoing procedures, not an instruction to rename or rebuild the A11
example on every checkpoint. The final source-organization outcome is defined in
[the process](../ORIGINAL_TARGET_PROCESS.md); portable API design is deferred.


## Existing-family catch-up reproduction

The [bounded accepted-source catch-up](ACCEPTED_SOURCE_CATCHUP_20261020.md) changes
names/layout views without changing original coverage or compiler settings.
`generate_word_views.py` renders the fixed A3/A4 membership through four templates;
`generate_com_collection.py` now emits descriptive persistence operation names.
Both write fresh ignored candidates and retain actual canonical hashes for review.

```sh
python3 -B tools/original_target/generate_word_views.py \
  --output private/my-word-view-review
python3 -B tools/original_target/generate_com_collection.py \
  --output private/my-com-name-review
```

Canonical manual comments/names remain authoritative; these commands do not install
or compile candidates. The purpose index and family map link current operation
names and descriptive actual paths to the canonical manifest. The catch-up used focused strict
comparison of only the changed823 sources/four recorded-option groups, followed by
one fresh full canonical build. No candidate-search matrices or native tests are
needed merely to rename/format already-accepted source. Scope new checks to actual
changes; the catch-up is not a recurring ceremony.

## Descriptive canonical paths

Understood operations use descriptive filenames with address suffixes under
conservative purpose/family directories. Unknown/discovery sources may remain
address-only. The canonical manifest is the authoritative path mapping; no build
or family generator derives a canonical path from an address. The index
supplements the actual source tree. Safe nested paths retain containment,
normalization, duplicate/hash/completeness and include-closure checks. The shared
stdlib path resolver is also pinned among build dependencies.

The [bounded filename correction](ACCEPTED_SOURCE_PATHS_20261020.md) moves exactly
823 existing sources without changing bytes, compiler populations/options/order
or bindings. All three family generators render new candidates at catalog paths,
preserving manual canonical edits. Frozen historical manifests/receipts remain
unchanged; [the move ledger](../../manifests/accepted_source_path_moves_20261020.json)
records old/new paths and unchanged hashes separately.

```sh
RA2_PYTHON=private/matching-pilot/20261020T123117Z/env/bin/python ./test.command
RA2_PYTHON=private/matching-pilot/20261020T123117Z/env/bin/python ./build.command --output build/named-paths-fresh
```

The fresh-build destination must be new. The completed proof is recorded in
the correction note: all6,780sources/40groups,281.267s, complete target SHA256
exact. Receipt `build/named-paths-fresh/build-receipt.json`, SHA256
`a00888781d3bf29d62f2b58936a3d8f79219097f0dfeecd03eed231b710723c8`.
Historical proof directories are not overwritten.

## A12 source and ledger reproduction

[A12](ORIGINAL_TARGET_BATCH_20261020_A12.md) adds19regions in populations29/30 and
changes seven existing initializer declarations to shared storage interfaces.
The configured paired inventories remain hash-pinned. The current fresh complete
build compiles6,799sources/42groups in288.830s and matches all target bytes:
`build/recovery-a12-fresh/build-receipt.json`, SHA256
`f00d3ce0441d1557968a59862145193b23ad663525d8bfa7699c553d3bcd5c9b`.

`compile_candidates.py --manifest <frozen-private-population> --output <new-ignored-child>`
performs supported-option source trials plus strict V4 checks, retaining misses
without canonical writes. `generate_copy_word_storage.py` and
`generate_message_gadget.py` take tracked plans/templates and explicit pinned
private evidence maps; both render review candidates only. The initializer
renderer selects its pinned shared-declaration variant only for canonical rows
that declare that header. Manual canonical source remains authoritative.
`source_ledger.py` overlays the current fresh source on a hash-pinned prior
partition, preserving archive/unknown/conflict labels; the A12note gives the exact
command. It does not regenerate inventories or establish a library exception.

## A13 connected-source reproduction

A13 adds seven regions/395body/21padding in populations31–34. Fresh canonical
build `build/recovery-a13-fresh` compiles6,806sources/46groups and matches the whole
supplied file in324.306s; receiptSHA256
`3a9a2f1ad2ee258b881d6ba9d75ebc628118adff33e6188411d74a8dce5f71f3`.
The shared message header now uses real constructors, a UTF16 pointer and the
observed link prefix. Full fresh compilation verifies affected old helpers too.

The existing `generate_message_gadget.py` also renders the connected plans
`message_gadget_family.json`, `font_message_family.json` and
`link_prefix_family.json`, using `--repository`, `--plan`, `--templates`,
`--executable`, two `--evidence NAME=PATH` bindings and a new ignored `--output`.
The plans pin private original-fact and peer-review evidence by hash; pass those
legitimate local files explicitly. They contain no machine-specific paths or
original bytes. Multi-header plans copy/recheck every pinned declaration, preserve
manual canonical source and use catalog paths. Actual A13 commands/results are
recorded in private `owner-a13-integration/render-commands.json` and
`regeneration-review.json`; the renderer and all essential authored logic are tracked.
[The batch note](ORIGINAL_TARGET_BATCH_20261020_A13.md) records bounds, failures,
reviewed actual COFF and packaging/ledger limitations. No candidate search matrix
is run during ordinary `./build.command` reproduction.

## Explicitly discarded compiler output

The reviewed A14 array-construction population opts into
`manifests/a14_array_compiler_output.json`. This closed policy pins the ordered
source hashes, actual recursive shared-header dependencies, compiler/options,
frozen original inventories and complete parsed object structure. All section
contents/flags, symbol/auxiliary identities and relocation targets are pinned;
physical file storage must partition completely. Only the COFF timestamp and
sole source-file debug pathname (and consequent offsets/indices) are normalized.
Unsupported header/line states, duplicates, extra output, changed references or
unknown helper variants refuse the proof. Populations without this explicit
policy retain the previous all-game-section coverage requirement.

The sole classified output is VC6's implicit vector-constructor iterator, whose
complete 48-byte section matches independently bounded original `40AED0` (42 body
plus six NOP bytes). Its only incoming reference is validated associated FPO
metadata; every runtime/alias/data/root reference still refuses. The 34-byte
variant is unapproved. `compiler_output.py` supplies accounting, not source or
library recognition and not a claim about ordinary linker dead stripping.

`discarded-output-receipt.json` proves that only the verified game-section
selectors enter the freshly generated placement object and records its hash plus
the actual two link inputs. Raw compiler objects are never linked. Every original
comparison and the complete packaged-file check remain required. The discarded
helper earns zero body/padding/library/source credit; original `40AED0` remains
scaffold. A changed source population or object structure requires a separate
reviewed policy, rather than inheriting this allowance by symbol name.

The separate eleven-source extension uses
`manifests/a14_array_extension_compiler_output.json`, with its own ordered sources,
header, coherent gap inventory and complete object fingerprint. It identifies the
same48-byte helper under a separately reviewed group; the original six-source
allowance does not transfer automatically. `compiler_trial_options` can restrict a
frozen candidate manifest to a nonempty unique subset of the three already
supported option lists. This supports recorded-G5 aggregate reproduction without
repeating other options; no new flags or code-generation search is introduced.


## A15 connected source reproduction

A15 adds nine empty word-storage constructors and two signed pair conversions in
populations37/38. The existing renderer consumes the tracked plans
`empty_word_vector_family.json` and `integer_coordinate_family.json`, with
`empty_word_vector_templates/` and `templates/` respectively. Bind
`original_facts` to each frozen private family facts file and `peer_source_review`
to its owner source-review receipt; plans pin the exact evidence hashes. Actual
regeneration from the promoted canonical catalog matches all11 sources and their
three header dependencies. No new generator or compiler-output policy is needed.

`./run.command` verifies the6,834-source catalog and legitimate input hashes.
Fresh combined build output is `build/recovery-a15-fresh/`; its final receipt,
packaged-byte verification and independent artifact review pass and are recorded in
[the batch note](ORIGINAL_TARGET_BATCH_20261020_A15.md). Failed
name-list/filter/projection/INI parser recipes and unsupported original gaps remain
private evidence; ordinary reproduction compiles accepted sources only.

## Rename batches

A signature or name change (a parameter retyped, a function, field or global
renamed, a template argument retyped) changes source text and manglings in many
accepted populations but no original byte. `apply_rename.py` lands it in one
pass instead of one whole-population plan per population:

```sh
$RA2_PYTHON -B tools/original_target/apply_rename.py SPEC.json --dry-run
$RA2_PYTHON -B tools/original_target/apply_rename.py SPEC.json \
  --config private/original-target.interactive.json
./build.command
```

The spec names old -> new manglings (`renames`, or `mangling_rewrite` regex
rules expanded over every name in the catalog and symbols.json), regex text
rules for sources and headers (`rewrite`), worker header copies merged with
`git merge-file` against `header_base`, whole-file `sources` and file `moves`.
The tool renames the catalog, its reference tables, relocation receipts and
symbols.json exactly; recompiles every population that holds a changed source
or names an old mangling, as the build's whole compile groups with recorded
options (through `compile_units`, so `RA2_REMOTE_COMPILE` applies); requires every region to reproduce its complete original extent; and
runs the canonical V4 audit over those groups (`CanonicalAudit.verify_fresh`
with `complete=False`). `--header-users` also verifies unchanged units that
include a changed header. Population ids, inventories, source order, options
and semantic names stay as accepted; the population's `historical_*` hashes
point at the rename receipts under `private/original-target-20261020/rename-NAME/`.
Any miss, unbound reference or old name left anywhere restores every written
file and leaves the catalog untouched. The full build remains the final gate;
the batch still lands alone. New regions in the same round go through
`accept_sources.py` afterwards as usual.

## Plan bounds and template-instance bindings

A plan item that replaces an accepted region ending in switch tables and
states no `body_bytes` takes that region's recorded extent (code plus tables,
the evidence it was accepted with); the table length recomputed from the
original bytes must equal the recorded `switch_data_bytes`. Copied populations
no longer restate it by hand. A composite pass is frozen: rerunning a plan
name whose `composite-NAME` pass holds other rows refuses (rename the plan).

Each primary vtable of the original carries its class's decorated name in its
RTTI type descriptor, so every template instance has its own original copy:
`DynamicVectorClass<T *>`, `DynamicVectorClass<T const *>` and
`VectorClass<T *>` are three vtables with distinct slot functions. When a
population leaves an emitted vtable (`??_7X6B@`) or its deleting destructor
(`??_E`/`??_G`, slot 0 unless COM-derived) unbound, the audit binds it there
(`Audit.rtti_binding`) and still compares every slot. A plan or `@ref`
binding of a vtable name that the RTTI places elsewhere is printed as a
warning (a source may model a `T const *` instance as `T *`), and a vtable
that differs from the original names the RTTI class at the bound address and
each differing slot. A vtable or template instance that "belongs to another
population" needs no takeover: the audit never transfers an emitted vtable, it
compares its bytes with the original, and a plan's own `// @ref NAME=ADDRESS`
lines take precedence over the shared table. When the table binds a name to the
sibling instance (the usual refusal: `VectorClass<T *>` bound to the
`T const *` vtable), the refusal ends with `try plan bindings: // @ref ...`:
the vtable name at its RTTI address plus every slot whose emitted binding
differs from that copy.

## Iteration tools

All write only to ignored `build/` directories and never touch the canonical
catalog. Run them with the research Python (`$RA2_PYTHON`, which needs capstone
and pefile) from the repository root.

```sh
# Ghidra export -> compilable scratch candidate in build/candidates/<entry>/
$RA2_PYTHON -B tools/original_target/seed_candidate.py 6b1710
# Compile under each recorded option set and print a scored, aligned diff
$RA2_PYTHON -B tools/original_target/diff_candidate.py build/candidates/006b1710/candidate.cpp --entry 6b1710 --watch
# Lane loop: score several variant files in one call; whole-population plan from HEAD; frozen delivery
$RA2_PYTHON -B tools/original_target/lane_tools.py scores --entry 6b1710 w/v_*.cpp
$RA2_PYTHON -B tools/original_target/lane_tools.py plan pl/r1.json lane-r1 6b1700 6b1710=w/v_a.cpp:SYMBOL --copy-dir p/r1
$RA2_PYTHON -B tools/original_target/lane_tools.py freeze pl/r1.json d/r1 lane-r1 6b1710=classes/Foo/Foo_Bar_006b1710.cpp
# Seed/compile/score many unrecovered functions (resumable) -> build/sweep/queue.md
$RA2_PYTHON -B tools/original_target/sweep_seeds.py --limit 1000
# Rank vtable classes by remaining bytes -> build/classes/classes.md
$RA2_PYTHON -B tools/original_target/class_inventory.py
# Split alignment NOPs from frozen gaps into '-aligned' inventory passes
$RA2_PYTHON -B tools/original_target/refine_gaps.py
# Strictly accept a sweep's byte-exact seeds into src/recovered/ (then build)
$RA2_PYTHON -B tools/original_target/promote_sweep.py --sweep build/sweep --output private/original-target-20261020/sweep-promotion-N
# Rewrite still-generated accepted seeds with the current generator (then build)
$RA2_PYTHON -B tools/original_target/regenerate_seeds.py
# Hill-climb signedness/option variants of near-miss seeds (promote like a sweep)
$RA2_PYTHON -B tools/original_target/permute_seeds.py --entries 004732d0 ... --output build/permute-N
# Seeded Ghidra discovery pass -> new frozen inventory pass (no compiler)
$RA2_PYTHON -B tools/original_target/ghidra_seed_pass.py --base-project P --project NEW --seeds S.jsonl --output INV
# Reference pass 6a (2026-10-30): pass5 + every accepted MSVC symbol demangled and applied (name, namespace,
# parameters, return, convention), no re-analysis (re-analysis split ~2,700 bodies), full decompile export.
# READ-ONLY reference for field/callee names and argument counts; seeds still use pass5 (inventory.PASSES).
# symbols: one {entry, symbol} line per accepted region whose symbol starts with '?' (not '??_', no '$').
$RA2_PYTHON -B tools/original_target/ghidra_seed_pass.py --no-analysis --base-project .../recovery-pass5/ghidra-project \
  --project .../recovery-pass6a/ghidra-project --output .../inventory/seeded-pass6a \
  --pre-script ApplyKnowledge.java SYMBOLS.jsonl - MEMBERS.json(= {}) APPLY-OUT named
# A trial or newer pass can be put ahead of the defaults with RA2_INVENTORY_PASSES=dir[:dir...].
# Seed pass 6b (2026-10-30): same pre-script on a pass5 copy with layouts and members:
#   ApplyKnowledge.java SYMBOLS.jsonl build/pass6b/types.h build/pass6b/members-rendered.json OUT fun
# (types.h: build/pass6b/render_layouts.py over clang -cc1 -triple i686-pc-windows-msvc -fdump-record-layouts of each
# class's shared header; 'fun' keeps accepted callees named FUN_ for seed binding). inventory/seeded-pass6b = pass5 rows
# + OUT/decompiled for the typed members, class prefix stripped from headers. Use: RA2_INVENTORY_PASSES=.../seeded-pass6b.
# RTTI class inventory, docs/CLASS_HIERARCHY.md and manifests/rtti_classes.json
$RA2_PYTHON -B tools/original_target/class_inventory.py --write-docs
# Move class-owned flat sources into src/recovered/classes/<Class>/
$RA2_PYTHON -B tools/original_target/organize_by_class.py
# Regenerate the numeric block in docs/STATUS.md (its structure rows come from cleanup_census.py --structure)
# and the flat function map manifests/function_map.csv
$RA2_PYTHON -B tools/original_target/status.py --write
# The function map alone (address, size, source, symbol, population, options, flags; byte-free, ~2.4 MB)
$RA2_PYTHON -B tools/original_target/export_function_map.py --output manifests/function_map.csv
# Matched bytes landed per worker per day from status history (no compiler; ~1 s warm):
# --markdown for HANDOFF, --lanes for per-Mac-lane columns, --hours 6 for 6 h buckets
$RA2_PYTHON -B tools/original_target/throughput.py --markdown
# Recovery treemap (build/treemap.png/.svg, ignored; needs Pillow, so system python3; ~2 s, no compiler)
python3 tools/original_target/treemap.py [--threshold 16000] [--out path]
```

`diff_candidate.py` binds relocations from in-source `// @ref NAME=ADDRESS`
comments (scratch drafts only: accepted sources carry none since lane A1, 2026-11-17, because the
population reference tables hold every binding), accepted manifest symbols/references, address-named symbols
(`FUN_00401000`, `DAT_00830b50`, `_data_402190_4022c0`, Ghidra string labels),
`--ref NAME=ADDRESS` and `--refs-json` (a candidate population, which also
supplies frozen body lengths). `--include DIR` adds a private header tree.
Trailing alignment NOPs are reported separately; scores compare bodies.
Seeds and sweep matches are scratch: promotion still uses
`compile_candidates.py` and its strict audit. Each CrossOver session costs
roughly 7–10 seconds of startup, so the sweep batches about 150 compiles per
session.

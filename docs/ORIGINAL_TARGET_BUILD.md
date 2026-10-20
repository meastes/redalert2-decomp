# Canonical original-target build

The source of truth is tracked `src/recovered/`, selected by
`manifests/original_target.json`. The active build executes tracked Python under
`tools/original_target/`. Frozen old private source, manifests and receipts stay
unchanged as provenance; they are not the source implementation consumed by this
build. [Prior setup/evidence](ORIGINAL_TARGET_BUILD_HISTORY_20261020.md) and
[A10](ORIGINAL_TARGET_BATCH_20261020_A10.md) retain the historical commands.

## Local inputs

Use the existing Python environment with `requirements-research.txt`; select it
with `RA2_PYTHON` if it is not the default Python. No package installation is part
of the build. Private configuration defaults to
`private/original-target.local.json`; pass `--config /absolute/path/config.json`
to select another. Paths are explicit local values; no machine or timestamped
input path is embedded in active tooling or the source catalog.

Configuration keys:

| Key | Input |
| --- | --- |
| `executable` | Absolute path to legitimate supplied PE, 4,485,392 bytes, SHA256 `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f` |
| `compiler_directory` | Existing VC6 directory containing CL.EXE, C1.DLL, C1XX.DLL, C2.DLL, MSPDB60.DLL |
| `linker` | Existing VC6 LINK.EXE, with MSPDB60.DLL beside it |
| `wine` | Existing CrossOver wine executable |
| `bottle` | Existing working private bottle; setup is not run |
| `lock` | Shared compiler/linker lock file, common to any local recovery jobs |
| `assembler` | Optional clang path; otherwise `xcrun --find clang` honors `DEVELOPER_DIR` |
| `populations` | Map each catalog population ID to absolute `inventory` and `gaps` JSONL input paths |

Compiler/linker components are pinned by `manifests/toolchain.json`. Each of the
28 frozen independent original inventory/gap pairs is pinned by catalog hashes.
These private files contain original analysis/byte evidence; no ignored authored
Python is loaded. A fresh checkout needs these legitimate private inputs, existing
tools/bottle and Python dependencies supplied explicitly. It does not need old
candidate sources, reports, compiler objects, aggregate files or build scripts.

## Commands and acceptance

```sh
./test.command
./run.command
./build.command
# Optional deterministic destination, which must not already exist:
./build.command --output build/my-fresh-build
```

`run.command` verifies sources, inventories, executable and tool hashes, without
launching original code. CMake is an optional wrapper with `LANGUAGES NONE`:
configure using a Python with the listed dependencies, then build target
`original-target` or `check-inputs`. Root entrypoints do not configure SDL.

The accepted-only compiler groups preserve historical population, recorded options
and relative source order: 39 groups for A10 and40 for A11, one recorded option per source.
Base flags are `/nologo /c /TP /Zp4 /GX- /GR- /W3`; accepted options are in the
catalog. No misses or four-option candidate searches run during reproduction.
Compiler/linker sessions share the configured lock and sanitized environment;
CrossOver requires local IPC access outside a restricted shell sandbox.

The canonical adapter checks source completeness/hashes and private original
bounds, then uses the tracked V4 verifier for complete decoding, emitted-section
coverage, supported DIR32/REL32 relocations, original operand/call targets, frozen
padding and full resolved extent equality. Unaccounted code/data, ambiguous or
unbound references, common symbols and overlapping extents refuse acceptance.
The integrator transfers verified fresh compiler byte snapshots, creates remaining
scaffold directly from the pinned executable, assembles i386 COFF and invokes VC6
LINK. No previous accepted object is reused.

Packaging checks all four logical payloads/RVAs/virtual sizes and complete zero
tails, then retains original headers/file padding/overlay. Every packaged byte
must match the supplied target. Raw linker equality is reported separately.
Outputs and command/cost/dependency receipts remain in ignored root `build/`.
Failures preserve their actual outputs/logs and require a new build destination.
TMP/TEMP assignments use quoted CMD syntax; A11 validated that repair with
the shared-header build changes.
No original game launch, full decompilation, native-port or playability claim.

[Migration evidence](ORIGINAL_TARGET_MIGRATION_20261020.md) records the fresh
tracked-source reproduction. Native build entrypoints are preserved separately
under `historical/native-reconstruction/`; old root native caches are stale after
the move and were not tested during this migration.

## Shared headers and candidate regeneration

The canonical catalog may declare `headers: [{"path": "src/shared/name.hpp",
"sha256": "..."}]`. Header hashes and completeness are checked with source
hashes, and quoted includes must resolve to declared tracked headers beneath
`src/`. The compiler includes root `src/`; implicit private/SDK headers and computed
includes are not part of this workflow. Shared declaration changes receive normal
strict compiler/reference/full-extent checks. Do not move functions across accepted
compiler populations/settings merely to share files.

Family generation writes fresh candidates under ignored private/build paths.
Canonical manual edits remain authoritative until explicit reviewed promotion.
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
[the process](ORIGINAL_TARGET_PROCESS.md); portable API design is deferred.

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
names/address paths to the canonical manifest. The catch-up used focused strict
comparison of only the changed823 sources/four recorded-option groups, followed by
one fresh full canonical build. No candidate-search matrices or native tests are
needed merely to rename/format already-accepted source. Scope new checks to actual
changes and retain independent review; the catch-up is not a recurring ceremony.

# Canonical original-target build

**One tree (layout move at port parity, user decision 2026-11-24/25; lane O88, 2026-11-25).** The
source of truth is `src/` (one source per original unit) and `include/` (one header per class), selected
by the catalog `manifests/catalog/`, with handwritten assembly under `asm/` (ledger
`manifests/assembly.json`). `./build.command` builds it:
`build.py --config build/r/rebuild-config.json --manifest manifests/catalog` (both are also build.py's
defaults). The build config is written by the gate (`tools/original_target/rebuild.py catalog` after
`rebuild.py check` of the units) and never tracked; a fresh worktree copies
`build/r/{check,last,rebuild-config.json,xcu-table.json}` from a gated checkout (plus the `private/`
link), and may point `RA2_OBJECT_CACHE` at that checkout's `build/object-cache` (the cache key is the
compile's inputs, not the checkout path). `./test.command` runs `tests/`. There is no tree switch
(`RA2_TREE` and `--tree src` are gone); `tools/original_target/tree.py` names the single layout.

The earlier tree (`src/recovered/`, `src/shared/`) is the tag `src-final`; its catalog
`manifests/original_target/` stays in the repository, read-only, as the evidence the catalog rows cite
(bounds, hashes, `bound_population`), for the library ledger (`library.json`) and as src-final's
reference column in STATUS. Build it from a checkout of the tag with that checkout's own
`./build.command --tree src`. The sections below were written for that tree; where they name
`src/recovered/` or `src/shared/`, read `src/` and `include/` for the current tree. The catalog format
is the same in both:

The active build executes tracked Python under `tools/original_target/`. Frozen old private source, manifests and receipts stay
unchanged as provenance; they are not the source implementation consumed by this
build. The catalog is sharded by population (`index.json` holds the global keys,
the populations and region order and every shard's SHA-256;
`populations/<id>.json` holds a population's entry, reference table and
regions). Tools load and dump it only through `tools/original_target/catalog_io.py`,
which presents the same dictionary the former monolithic
`manifests/original_target.json` did and rewrites only changed shards; the build
receipt's `canonical_manifest_sha256` is the index's hash. [Prior setup/evidence](history/ORIGINAL_TARGET_BUILD_HISTORY_20261020.md) and
[A10](history/ORIGINAL_TARGET_BATCH_20261020_A10.md) retain the historical commands.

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
| `wine` | Wine executable: CrossOver's `wine`, or plain Wine's `bin/wine` |
| `wine_kind` | Optional `wine` for plain Wine; default `crossover` |
| `wine_prefix`, `wineserver` | Plain Wine only: project-local prefix and its `wineserver` (started with `-p`) |
| `bottle` | CrossOver only: existing working private bottle; setup is not run |
| `lock` | Shared compiler/linker lock file, common to any local recovery jobs |
| `assembler` | Optional clang path; otherwise `xcrun --find clang` honors `DEVELOPER_DIR` |
| `populations` | Map each catalog population ID to absolute `inventory` and `gaps` JSONL input paths |

Compiler/linker components are pinned by `manifests/toolchain.json`. Since 2026-11-06 the compiler is Visual C++ 6.0 Service Pack 3 (C2.DLL 12.00.8447, shipped in VS6SP3_1.EXE as `msvcep.dll`; C1.DLL and C1XX.DLL 12.00.8472; CL.EXE and MSPDB60.DLL unchanged from RTM; the object's compiler stamp comes from C2, lane O257); the original's PE Rich header records all 505 game C++ objects at build 8447 (the 8168 entries are LIBCMT members), and the RTM 8168 back end fails Plan_Route 0x707F60 where SP3 matches. The switch needed three signed loop bounds (0x40DB60, 0x40DB90, 0x65D370, exact under both compilers) and re-pinned the two A14 compiler-output policies (`@comp.id` carries the C2 build). The SP3 files come from the VS6 SP3 disc (TNSB9908.iso); the private config's `compiler_directory` points at them, and the remote host keeps them in `C:/ra2/remote-sp3` (pass `compiler=C:/ra2/remote-sp3` in the remote URL). Each catalog population's frozen original inventory/gap pair is pinned by catalog hashes.
These private files contain original analysis/byte evidence; no ignored authored
Python is loaded. A fresh checkout needs these legitimate private inputs, existing
tools/bottle and Python dependencies supplied explicitly. It does not need old
candidate sources, reports, compiler objects, aggregate files or build scripts.

### Library ledger (identified runtime code linked from archives)

The C runtime and COM support code in `.text` (0x781C8C to 0x797440) is
Microsoft's, not source to recover. `manifests/original_target/library.json`
(schema `original-target-library-v1`, generated by
`tools/original_target/library_link.py --write`) lists each identified archive
section: archive name, role and SHA-256, member, section index, symbols, the
relocation values read from the original image, and the SHA-256 of the original
bytes. Identity comes from `library_identity.py` (relocation sites masked,
longest section first, non-overlapping, SP3 LIBCMT before RTM before COMSUPP; the
original links Service Pack 3's LIBCMT, shown by `tzset.obj`). At build time
`library_build.py` locates each archive by its pinned SHA-256 (`libraries` in
`manifests/toolchain.json`; directories from the local config key `libraries`
or the toolchain `media-sp3`/`media` `VC98/LIB` folders), extracts the member
section, patches the recorded relocations, proves the bytes equal the original,
and places them as `.text$VA` fragments beside the accepted compiler sections.
They count under `library_bytes`/`library_regions` in the build receipt and the
library ledger, never as source credit; the whole-file comparison is unchanged.
Sections overlapping an accepted source region are left out
(`skipped_overlapping_accepted`) until that source is retired to the ledger.
Linker import thunks (`jmp dword ptr [IAT slot]`, 6 bytes each) are identified by
the import the slot names against the VC98 import library of that DLL: a
long-format library (OLEAUT32) supplies the thunk as a member section; for a
short-format import object the linker synthesizes the thunk itself, so the row
(`kind: linker-import-thunk`) names the import object and the build emits the
fixed form, checked against the original. Thunks whose import convention differs
from the VC98 library (WSOCK32 and COMCTL32 were linked against other import
libraries) and BINKW32's (RAD's library, not on the disc) stay scaffold and are
listed under `skipped_other`.

### Handwritten assembly ledger (archive sources assembled with MASM)

Westwood's assembly (the VQA/audio codecs, clipping, CPU detection, the MMX
interpolation block) was assembled with MASM 6.13.7299 (Rich header: 48 objects).
The tree assembles them from `asm/` (and `asm/ra2asm/`), listed in `manifests/assembly.json`
(`tree.ASM`, `tree.ASSEMBLY`); the earlier tree's copy was `src/recovered/asm/` (at `src-final`).
`asm/*.asm` holds the TibSun archive's `.asm` files adopted
unchanged (THIRD_PARTY.md; SPDX and EA lines inside). `tools/original_target/
assembly_link.py --write` assembles them with the pinned MASM 6.15.8803
(`assembler` in `manifests/toolchain.json`; files under the local-config key
`assembler_directory`, default `toolchain/masm615/`, from the VC6 Processor Pack
`vcpp5.exe`, SHA-256 `96817df1…cfb6c`), splits each object at its public symbols,
searches every procedure in `.text` with relocation sites masked, and writes
`manifests/assembly.json`: source and its SHA-256, section,
symbol, offset, length (trailing alignment fill the original does not keep is
trimmed), relocation values from the original, SHA-256 of the original bytes.
At build time `assembly_build.py` re-assembles the sources under the compiler
lock, patches each row and proves it equal to the original before it joins the
placement container; the receipt reports `assembly_bytes`/`assembly_regions`.

Revised, binary-derived lines (user decision 2026-11-24, AGENTS.md "No fake
source"): `asm/ra2asm/` holds ra2-decomp's `src/ra2asm` files
(f707224; detproc.asm, isoasm.asm, winasm.asm) adopted unchanged with their
notices. Each revises a TibSun archive procedure with lines read off the binary.
Only the procedures on the per-source allowlist (`assembly_tools.py`
`REVISED_ALLOWLIST`, six procedures, 1,553 B) are taken; `assembly_link.py`
assembles these files in a folder of their own (same names as the archive files),
places them after every archive procedure, and records each row with
`revised: binary-derived` and its cited `archive_parent`; an archive miss of the
same procedure leaves `misses`. The manifest's `revised` block names the
reference, sources and allowlist. `assembly_tools.validate_manifest` (run by the
strict audit, `canonical.validate_assembly_ledger`, and by `assembly_build.load`)
refuses an unflagged revised row, a procedure off the allowlist, a flag on an
archive row, a procedure placed from both, or a revised file without its notices.
STATUS shows the category on its own line in both trees; it counts toward
Reproduced .text only, never C/C++, and the receipt adds `revised_assembly_bytes`.
Procedures the original changed (`Iso_Blit_Asm1`: two `add` operands;
`Detect_MMX_Availability`; the four `Draw_Voxel_*_Normals_ASM` RA2 dropped) and
RA2-only code in the MMX block are listed under `misses` and stay scaffold.

### Generated data modules and data-only bindings

`manifests/original_target/generated_data.json` lists data modules a tracked generator
writes at build time (no original bytes in the repository): `tools/original_target/
generate_fastmath.py` computes the fastmath tables with integer and exact rational
arithmetic (x87 semantics, round-toward-zero stores; one flagged constant). `generated_data.py`
writes the MASM source under the build folder, assembles it with the pinned MASM, and
requires one initialised data section whose public symbols the accepted references all bind
to one base equal to the declared range start, the section length equal to the range and
its bytes equal to the original; it then replaces the scaffold's copy of the range and the
integration receipt lists it (`generated_data_modules`, `generated_data_bytes`).

A source may declare `data_bound_by` (`{symbol: "layout" | "elimination"}` with
`data_bound_by_note`, on every row; canonical validates) for data symbols no code names.
`data_bindings.py` binds them only under docs/DECISIONS.md "Data-only symbols bound by
section layout / bss by elimination" (enclosed section with a reference-bound symbol inside
and independent items at both edges; or the single free hole of the unit's bss); the strict
audit and module_ledger use the same function and the audit result lists `data_bound_by`.

## Commands and acceptance

```sh
./test.command
./run.command
./build.command                 # the tree: fresh compile, strict audit, link, compare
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
catalog. An explicitly recorded `/GR` replaces the base `/GR-`; default
candidate trials keep RTTI disabled. With `/GR`, emitted RTTI structures bind
only through the exact original RTTI graph and every resolved structure and
vtable is byte-compared. Unreachable, conflicting or mismatching structures
refuse acceptance. Use ordinary C++ casts rather than handwritten compiler
helper calls. No misses or four-option candidate searches run during reproduction.
All compile groups run in one Wine session (each group keeps its own source,
object, `compile.log` and `returncode.txt`); session startup, about 5.5s, had
dominated the former one-session-per-group build (310s → 45s on the SSD, with
identical code/data sections and named relocations). Compiler/linker sessions
share the configured lock and sanitized environment;
CrossOver requires local IPC access outside a restricted shell sandbox.

The canonical adapter checks source completeness/hashes and private original
bounds, then uses the tracked V4 verifier for complete decoding, emitted-section
coverage, supported DIR32/REL32 relocations, original operand/call targets, frozen
padding and full resolved extent equality. Unaccounted code/data, ambiguous or
unbound references, common symbols and overlapping extents refuse acceptance.
The integrator transfers verified fresh compiler byte snapshots, creates remaining
scaffold directly from the pinned executable, assembles i386 COFF and invokes VC6
LINK. No previous accepted object is reused.

The audit runs per compile group in a pool of forked processes
(`RA2_VERIFY_JOBS` or `--verify-jobs`, default min(4, CPUs); 1, or a host
without fork, audits in-process through the same code). The build first writes
`fresh-accepted.json` streamed (each population's reference table is encoded
once and spliced into its rows; the bytes equal `json.dumps` of the manifest)
and records each row's byte span. Every task reads its group's rows back from
that file, re-reads and re-parses its object and audits every row completely
(`Audit.audit_row`); nothing is cached across builds or reused from earlier
objects. The parent replays what the tasks recorded (discarded output, RTTI and
data copies, kept-elsewhere names) in the serial audit's row order and checks
extent overlap over all rows, so `fresh-verification.json` and every receipt are
byte-identical to the serial `Audit.audit` path. The former path held the 2.4 GB
manifest and its parsed copy in one process (about 10 GB at peak); the parent
now peaks near 1.6 GB and each worker near 0.7 GB.

Final input checks read each file once: (1) authored tools, toolchain manifest,
catalog and policies equal their build-start fingerprints; (2) `validate_catalog`
again over the tree as it is now (every source and header hash, no uncatalogued
file, includes), so source drift cannot hide behind the audit's snapshots; (3)
every proof input the audit read is unchanged: by content for files read in the
build process (compared with the bytes step 2 just read where they overlap), by
SHA-256 for inputs read in workers and for the streamed manifest
(`Audit.verify_inputs_unchanged`). After a successful build the compile-NNN
folders and `fresh-accepted.json` are deleted (hashes stay in
`compile-receipt.json`, `fresh-verification.json` and `integration-receipt.json`;
the build receipt lists the removal), leaving about 50 MB. `--keep-intermediates`
keeps them, e.g. for `source_ledger.py`, which reads `fresh-accepted.json`.

Packaging checks all four logical payloads/RVAs/virtual sizes and complete zero
tails, then retains original headers/file padding/overlay. Every packaged byte
must match the supplied target. Raw linker equality is reported separately.
Outputs and command/cost/dependency receipts remain in ignored root `build/`.
Failures preserve their actual outputs/logs and require a new build destination.
TMP/TEMP assignments use quoted CMD syntax; A11 validated that repair with
the shared-header build changes.
No original game launch, full decompilation, native-port or playability claim.

[Migration evidence](history/ORIGINAL_TARGET_MIGRATION_20261020.md) records the fresh
tracked-source reproduction. Native build entrypoints were preserved separately
under `historical/native-reconstruction/` (since removed on 2026-11-17 at the user's request, recoverable from git history at tag `historical-final`;
the native ports moved to github.com/meastes/redalert2-modern on 2026-11-25); old root native caches were stale after
the move and were not tested during this migration.

## Gates, locks and stage timings (lane P1, 2026-11-15; one tree since 2026-11-25)

**Stage timings.** build.py writes `stages` (seconds per stage, in order) and `lock_waits`
(seconds each Wine step waited for the compiler lock) into build-receipt.json and prints the
table at the end. join_gate.py records the same stages.

**Which gate.** `gate_scope.py --base REV`: a change touching only documentation is scope `none`; a
change touching `manifests/original_target/` (src-final's catalog, read-only evidence) is scope
`frozen` and refused; anything else is scope `exact`: the gate (catalog of the touched units,
structure gate, whole-file build; `private/tools/land_rebuild_lane.sh`). `join_gate.py --base REV`
runs the whole-file step of it and records a whole-file receipt. build.py takes the full-build lock
itself, then heavy-job slots (`job_control.py`; `RA2_HEAVY_SLOTS`, default 4, 0 turns it off).

The native gate, the native test tiers and the identical-build rule (lanes P1 and P2) moved with
`native/` to github.com/meastes/redalert2-modern; their text is in this file at the tag `src-final`.

## Fixed compile folder (build environment, 2026-11-13)

Every compile runs at one path layout (`build.compile_units`, all tools that compile):

```
<drive>:\private\tmp\ra2c\<8 hex>\g<4 digits>\accepted.cpp   cwd, source name, /Fo ...\accepted.obj
<drive>:\private\tmp\ra2c\<8 hex>\src                        /I (a link to the tree's src/)
<drive>:\private\tmp\ra2c\<8 hex>\tmp-N                      TMP of the N-th Wine session
```

On the Mac `<drive>` is Wine's `Z:` (`/private/tmp/ra2c`); natively it is `%SystemDrive%`
(`C:`), a junction for `src`. The 8 hex digits name one compile call (repository, process,
call), so concurrent builds never share a folder while every spelling keeps its length; the
4 digits number the call's units. Objects are copied back to the usual build folders, and
the object cache key names the layout (`compile_path`).

What varies without it: under `/GR`, VC6 SP3 (C2.DLL 8447) writes the attributes word of a
class hierarchy descriptor (`??_R3`, bit 4 "ambiguous") from memory whose contents follow the
length of the compile folder and of the include directory. TMP's length does not change the
bit, but it changes the order of sections in some objects (house: same sections, same bytes),
so TMP is fixed too.
Identical source and arguments give `1` or `5` depending on the folder alone (tagtype under
`build/laneD/<name>`: path lengths 94, 97-107, 109 give `1`, 95, 96, 108 give `5`; terrtype
flips at 97-98; campaign, house and version did not flip over 94-109). Without `/GR`, 1,531 of 1,617
group objects are byte-identical between the old per-build folders and the fixed folder;
83 differ only in the order of their sections (same sections, same bytes, same relocations by
name), two had no old object to compare, and the whole-file build is exact either way. The owner
ruled (2026-11-13) that the 83 meet the intent: acceptance and the linked image depend on content,
not raw object order.

How the layout was chosen: one grid over folder spelling length (31-36 characters) and
include spelling length (32-33) for the five units then measured under `/GR` (tagtype,
campaign, terrtype, house, version), comparing every emitted descriptor with the original's.
Only some combinations reproduce the original for all five (folder 34 / include 32, 31/33,
32/33, 34/33 partly measured); the chosen layout (34 / 32) is one of them, chosen once for
every population. It is not unique and was picked by outcome over five units, not a property of the
compiler: units under `/GR` later whose descriptors differ under it keep their RTTI from
original bytes and are listed with the differing field. Same path, same bytes: 20 runs each
(tagtype, terrtype), 3 each (campaign, house, version), and two other spellings of the same
lengths (another folder name, another 8-hex root) all gave identical objects (COFF time
stamp zeroed). `tools/original_target/compile_determinism.py UNIT --gr --runs N` repeats it.

Widened sample (2026-11-13): 47 units, 147 classes, 51 with multiple inheritance, at the
three layouts that matched the first five units (34/32, 31/33, 32/33). Each reproduces the
original's bit for only 76-80% of the multiple-inheritance classes, a different set each, and
AbstractClass matches in some units and not others under one layout. The bit is therefore not
recoverable as an environment setting: no layout is chosen by outcome (its handling: docs/DECISIONS.md
"Class hierarchy descriptor ambiguous bit"). The fixed folder stays: it makes every object
deterministic per input (20 runs, cold, cache-off and warm builds of all 1,617 groups agree) and
fixes TMP, whose length drives the section order of some objects (83 groups at the first
measurement, 75 against the final layout with 10 groups lacking an old object to compare:
docs/history/FIXED_FOLDER_REORDERED_20261113.tsv). Reboot or tmp cleanup: removing
/private/tmp/ra2c and building again recreates it, and the cache key still matches (a warm build
after the removal reused all 1,617 groups; cold, cache-off and warm objects agree).

The build refuses a `/GR` compile outside the layout (`unit_lines`), and a `/GR` unit never
goes to the remote backend. The root lives under /private/tmp: every compile call creates it
(`stage_fixed`), so a reboot or tmp cleanup needs nothing, and the cache key names the layout,
not the per-call root, so cached objects stay valid.

## Shared headers and candidate regeneration

The canonical catalog may declare `headers: [{"path": "src/shared/name.hpp",
"sha256": "..."}]`. Header hashes and completeness are checked with source
hashes, and quoted includes must resolve to declared tracked headers beneath
`src/`. The compiler includes root `src/`; computed includes are refused.

System headers come only through the `RA2_SDK_HEADERS` migration switch
(docs/DECISIONS.md "SDK headers for a unit"). One header set is pinned by hash in
`manifests/toolchain.json` `sdk_headers` (the VC98 CD1 INCLUDE tree, a hypothesis;
later Platform SDK, DirectX, Bink and WOL headers unverified; changing the set is a
whole-tree change). The files stay private: config `sdk_include_directory`, else the
pin's `default_directory`; the build verifies the tree against the pin. A unit
converts by defining `RA2_SDK_HEADERS` at line 1 of its first row; only such a unit's
compile also searches the pinned tree (after `src/`; the remote backend stages it),
and its object-cache key carries the tree digest. Angle includes are allowed only in
the wrapper headers `canonical.SDK_WRAPPERS` (src/shared counterparts of the
original's irtti.h, win.h and, for now, the flat `sdk_prelude.hpp`), only inside an
`#ifdef RA2_SDK_HEADERS` block, and only naming pinned files; no shared header may
define the switch. Stand-in declarations in src/shared that the SDK provides are
guarded `#ifndef RA2_SDK_HEADERS`. Converted units are tracked in HANDOFF.md.
Shared declaration changes receive normal
strict compiler/reference/full-extent checks. Do not move functions across accepted
compiler populations/settings merely to share files.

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
[the process](ORIGINAL_TARGET_PROCESS.md); portable API design is deferred.

## Existing-family catch-up reproduction

The [bounded accepted-source catch-up](history/ACCEPTED_SOURCE_CATCHUP_20261020.md) changes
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

The [bounded filename correction](history/ACCEPTED_SOURCE_PATHS_20261020.md) moves exactly
823 existing sources without changing bytes, compiler populations/options/order
or bindings. All three family generators render new candidates at catalog paths,
preserving manual canonical edits. Frozen historical manifests/receipts remain
unchanged; [the move ledger](../manifests/accepted_source_path_moves_20261020.json)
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

[A12](history/ORIGINAL_TARGET_BATCH_20261020_A12.md) adds19regions in populations29/30 and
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
[The batch note](history/ORIGINAL_TARGET_BATCH_20261020_A13.md) records bounds, failures,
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
[the batch note](history/ORIGINAL_TARGET_BATCH_20261020_A15.md). Failed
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

### Source-permutation search (permute.py, lane O108, 2026-11-27)

`tools/original_target/permute.py UNIT FUNC --entry ADDR [...]` is an unattended beam search over one parked
function's text (its RA2_NON_MATCHING guard opened in a scratch copy; the tree's file is never written). It
extends `order_search.py`'s rules (statement and declaration order, `++` spelling, for/while) with
commutative operand order, flipped relational operators, `!x`/`x == 0`/`x != 0` spellings, `&&` against nested
ifs, ternary against if/else, inlining a once-used builtin or pointer local, and a named `bool` for an if
condition. It never adds dead statements, dummy variables, duplicate copies, `__forceinline`, header or
include changes or asm. Each variant compiles through `build.compile_units` (the compiler lock and
`parallel_sessions`, so the Windows workers' native config works unchanged) and is compared with
`rebuild.compare` on the unit's row, or on `manifests/image_bounds.csv` for a no-row function (`--symbol SUB`
picks the mangled name). A variant counts only when every row exact in the base stays exact. Scores are cached
by text in `WORK/UNIT-ENTRY/cache.jsonl` (default `private/scratch/permute/`), so a rerun resumes.

```sh
$RA2_PYTHON -B tools/original_target/permute.py ownrdraw Adjust_Control_Position --entry 5e9410 \
    --beam 6 --depth 4 --slack 2 --budget 2500 --hours 1.25 --report private/dossiers/fable/permute/X.md
# --list prints the base's single mutations; --open TEXT also opens a guard holding TEXT (a guarded
# declaration the draft uses); --ref NAME=ADDR binds an unbound static (NAME may be a substring);
# --kinds perm,comm,... limits the mutations; --alt ALTS.json adds twin/archive texts as in order_search.
```

A hit (0 bytes differ, every other row still exact) is a candidate, not a landing: it lands under the normal
rules (flags for any named local or spelling, catalog, whole-file build). Tests:
`tests/test_original_target_permute.py` (the mutations, no compiler).

## Plain Wine host

The default local config uses WineHQ's macOS build 11.18
(`wine-devel-11.18-osx64.tar.xz`, SHA256
`aa0ea4c82e636ae7bca2076387cb0a5affa26509ad13f119ecd0d62bd7ba6f82`, from
github.com/Gcenx/macOS_Wine_builds) extracted under `private/tools/wine-11.18/`,
with a fresh prefix at `private/tools/wine-prefix/` (`wineboot -i`, no other
setup). Homebrew disabled its Wine casks on 2026-09-01. It runs the same pinned
VC6 files from the compiler directory. A persistent `wineserver -p` brings each
session start to ~0.5s (CrossOver ~5.3s; its launcher blocks on a persistent
server). Verified: full fresh build exact in 35s, all 6,886 code/data sections
and named relocations identical to the CrossOver build. CrossOver remains
supported via `private/original-target.crossover.json`. Stop the server with
`WINEPREFIX=private/tools/wine-prefix <wineserver> -k`.

## Optional remote compile host

`build.py` and `compile_candidates.py` (so `accept_sources.py` and
`check_plans.py`) can send their VC6 compiles to a Windows host over ssh;
assembly, link, verification and packaging stay local. Opt in per shell or
per config:

```sh
export RA2_REMOTE_COMPILE='ssh://USER@HOST/C:/ra2/remote?identity=~/.ssh/KEY&jobs=6&compiler=C:/ra2/remote-sp3'
# or "remote_compile": "<same URL>" in the private config; RA2_REMOTE_COMPILE=off disables it
```

`remote_compile.py` stages the units' sources and every non-`.cpp` file under
`src/` into `ROOT\<job>` with the repository-relative layout, checks the five
compiler files in `compiler` (default `ROOT/toolchain`) against
`manifests/toolchain.json` with `certutil`, runs the same command lines in
`jobs` (default 6, at most 12) concurrent `start /belownormal` cmd sessions,
streams back only each unit's object, log and exit code and deletes the job
folder (`RA2_REMOTE_KEEP=1` keeps it). Remote jobs from one Mac serialize on
`remote-compile.lock` beside the compiler lock; they do not take the Wine
compiler lock. An unreachable host, ssh/tar failure, toolchain drift or
missing output falls back to local Wine, recorded as `remote_fallback` in
the compile receipt (`backend` says which ran). Compile errors are ordinary
results, not fallbacks.

Every unit compiles from its own directory with a relative source name. VC6
records the source name exactly as given in the object's `.file` symbol (it
was the absolute `Z:\...\compile-NNN\accepted.cpp` before), and `/I`, `/Fo`
and `TMP` paths do not reach the object, so objects no longer depend on the
host or on the build folder. Remote and local Wine objects for all build
groups are identical except the COFF header timestamp (bytes 4-7, the compile
time, which also differs between two local builds and is not read by the
verifier).

VC6 itself orders some symbol-table entries and COMDAT sections
nondeterministically (about 1.5% of build groups, under Wine and natively
alike; section bytes and relocation targets are unchanged), so object hashes
can differ between any two compiles; the verifier binds by name and the
packaged file stays exact. Measured on a 20-thread Windows PC (2026-10-27):
all 2,784 build groups compile in about 18 s with six sessions (29 s
including staging and fetch) against about 200 s in four local Wine sessions
on an idle Mac; host CPU rose by roughly a quarter during the run.

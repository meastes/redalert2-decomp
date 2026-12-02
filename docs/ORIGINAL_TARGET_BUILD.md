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
`./build.command --tree src`. The sections written only for that tree (family generators, batch
reproductions A12-A15, rename batches, plans, its iteration tools) are in
[history/ORIGINAL_TARGET_BUILD_SRC_FINAL_SECTIONS.md](history/ORIGINAL_TARGET_BUILD_SRC_FINAL_SECTIONS.md);
where the text left here names `src/recovered/` or `src/shared/`, read `src/` and `include/`. The catalog
format is the same in both:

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

## Fresh clone

What a new user needs before the first build, all from their own legitimate copies (nothing here is in the
repository or downloaded by it):

1. **The original `game.exe`** of Red Alert 2 1.006: 4,485,392 bytes, SHA256
   `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`. The build reads it and compares with it;
   check the hash first (`shasum -a 256 game.exe`).
2. **Visual C++ 6.0 with Service Pack 3** (CL.EXE, C1.DLL, C1XX.DLL, C2.DLL 12.00.8447, MSPDB60.DLL, LINK.EXE, and
   the VC98 `LIB` folder for the library ledger), pinned by hash in `manifests/toolchain.json`; MASM 6.15 from the
   VC6 Processor Pack for the handwritten assembly. "Local inputs" below lists every pinned file.
3. **On a Mac, Wine** (WineHQ's macOS build, section "Plain Wine host", or CrossOver) to run the compiler; on
   Windows the compiler runs natively.
4. **Python 3** with `requirements-research.txt` (capstone, pefile), selected with `RA2_PYTHON`.
5. **The private inputs the gate reads**: a local config `private/original-target.interactive.json` (keys in
   "Local inputs"), the frozen per-population inventories made from the executable that the catalog pins by hash,
   and a checkout of mischa85's RedAlert2 at `private/reference/mischa85-RedAlert2` (its `names.csv` resolves some
   references). The inventories are not in the repository and no tool here regenerates them yet, so a fresh clone is
   not yet a one-command build.

With those in place, from the repository root:

```sh
export RA2_PYTHON=/path/to/python          # the environment from requirements-research.txt
./test.command                             # tool tests, no compiler
for u in $("$RA2_PYTHON" -c 'import json; print(" ".join(json.load(open("manifests/units.json"))))'); do
  "$RA2_PYTHON" -B tools/original_target/rebuild.py check "$u" >/dev/null || echo "check failed: $u"
done
"$RA2_PYTHON" -B tools/original_target/rebuild.py catalog   # writes build/r/rebuild-config.json and the catalog
./build.command                            # fresh compile, strict audit, link, compare with game.exe
```

The build ends with the packaged file compared byte for byte with the supplied `game.exe`; any difference fails
it. A checkout that has already run the gate can lend its `build/r/{check,last,rebuild-config.json,xcu-table.json}`
to a new worktree instead of the per-unit checks (and `RA2_OBJECT_CACHE` may point at its `build/object-cache`).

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

Each catalogued unit compiles with its recorded options (`manifests/units.json`, carried into the catalog).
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
keeps them, e.g. for `data_measure.py`, which measures a build made with it.

Packaging checks all four logical payloads/RVAs/virtual sizes and complete zero
tails, then retains original headers/file padding/overlay. Every packaged byte
must match the supplied target. Raw linker equality is reported separately.
Outputs and command/cost/dependency receipts remain in ignored root `build/`.
Failures preserve their actual outputs/logs and require a new build destination.
TMP/TEMP assignments use quoted CMD syntax.
The build makes no original game launch, native-port or playability claim.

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
stamp zeroed). The tool that repeated it (`compile_determinism.py`) was removed at the layout move; it is at
the tag `src-final`.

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

## Shared headers

The catalog declares the headers its units read (`include/`, one header per class, plus the units'
shared headers; `src/shared/` in src-final) with their SHA-256. Header hashes and completeness are
checked with source hashes, and quoted includes must resolve to declared tracked headers; computed
includes are refused. The paragraph below was written for src-final, where `src/shared` held the
headers; the mechanism (the switch, the pin, the verification) is the same in build.py today.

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
guarded `#ifndef RA2_SDK_HEADERS`. Converted units were tracked in the handoff log ([history/HANDOFF_LOG_2026-11.md](history/HANDOFF_LOG_2026-11.md)).
Shared declaration changes receive normal
strict compiler/reference/full-extent checks. Do not move functions across accepted
compiler populations/settings merely to share files.


## Iteration tools

Run them with the research Python (`$RA2_PYTHON`, which needs capstone and pefile) from the repository root.
They write only under ignored `build/` (or `private/`) folders; only `rebuild.py catalog` writes the catalog.
The earlier tree's candidate, seed, sweep and plan tools are described in
[history/ORIGINAL_TARGET_BUILD_SRC_FINAL_SECTIONS.md](history/ORIGINAL_TARGET_BUILD_SRC_FINAL_SECTIONS.md).
Those tools, the rename tools and refile_unit.py were deleted on 2026-12-02 (lane O277); the tag `src-final` and git
history keep them. The matching phase's analysis and binding tools that nothing in the landing, status, census,
catalog or build calls (tail, tailmap, permute, order_search, the probes, guard probes, il_lab, mainhist, nodraft_queue,
ptrbind, tblbind, keptcopy, flag_audit and the like) live in `tools/original_target/matching/`; each puts
`tools/original_target` on its path, so it runs from anywhere. twinmap.py (the landing's twin refresh), guard.py,
countsens.py and notes_index.py stay at the top.

```sh
# Compile one unit (src/<unit>.cpp) and compare every row with the original; --learn records symbols
$RA2_PYTHON -B tools/original_target/rebuild.py check UNIT [--learn]
# Write the catalog manifests/catalog/ from the last checks (runs the structure gate)
$RA2_PYTHON -B tools/original_target/rebuild.py catalog
# Structure census of the tree (duplicates, externs, address-suffixed names)
$RA2_PYTHON -B tools/original_target/rebuild_census.py
# Format only the lines a change adds or modifies under src/ and include/
$RA2_PYTHON -B tools/original_target/fmtnew.py [--base REV]
# Compile one scratch candidate and print a scored, aligned diff (scratch drafts only)
$RA2_PYTHON -B tools/original_target/diff_candidate.py FILE.cpp --entry 6b1710 [--watch]
# Yuri's Revenge twins of RA2 functions (ra2-decomp)
$RA2_PYTHON -B tools/original_target/twinmap.py [--write]
# Functions a reference decompilation reports matched that the catalog does not hold
$RA2_PYTHON -B tools/original_target/reference_hits.py
# Which gates a change needs, and the whole-file step of the landing gate
$RA2_PYTHON -B tools/original_target/gate_scope.py --base REV
$RA2_PYTHON -B tools/original_target/join_gate.py --base REV
# The numeric block of docs/STATUS.md, docs/TAIL.md, and the provenance table
$RA2_PYTHON -B tools/original_target/status.py --write
$RA2_PYTHON -B tools/original_target/tail_doc.py --write
$RA2_PYTHON -B tools/original_target/provenance_rollup.py
```

`diff_candidate.py` binds relocations from in-source `// @ref NAME=ADDRESS` comments (scratch drafts only;
accepted sources carry none, the catalog's reference tables hold every binding), catalog symbols and
references, address-named symbols (`FUN_00401000`, `DAT_00830b50`), `--ref NAME=ADDRESS` and `--refs-json`.
`--include DIR` adds a private header tree. Trailing alignment NOPs are reported separately; scores compare
bodies. A scratch match is a candidate, not a landing: it lands through `rebuild.py check` and the gate.

### Source-permutation search (permute.py, lane O108, 2026-11-27)

`tools/original_target/matching/permute.py UNIT FUNC --entry ADDR [...]` is an unattended beam search over one parked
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
$RA2_PYTHON -B tools/original_target/matching/permute.py ownrdraw Adjust_Control_Position --entry 5e9410 \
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

`build.py` and `rebuild.py check` (both through `build.compile_units`) can send
their VC6 compiles to a Windows host over ssh;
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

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
27 frozen independent original inventory/gap pairs is pinned by catalog hashes.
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
and relative source order: 39 groups for A10, one recorded option per source.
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
Current TMP/TEMP command setup assumes build paths without CMD metacharacters
such as `&`; the migration used ordinary paths. A quoting repair is pending
the next build-tool change and does not affect this reproduction.
No original game launch, full decompilation, native-port or playability claim.

[Migration evidence](ORIGINAL_TARGET_MIGRATION_20261020.md) records the fresh
tracked-source reproduction. Native build entrypoints are preserved separately
under `historical/native-reconstruction/`; old root native caches are stale after
the move and were not tested during this migration.

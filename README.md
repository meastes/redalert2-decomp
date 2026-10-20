# Red Alert 2 reconstruction

The active phase is **original-binary-first decompilation** of the exact supplied
base RA2 executable. Recover C/C++ in broad automated batches, preserve original
connections/layouts and continuously reproduce the complete packaged binary.
Native Apple Silicon/SDL porting follows this phase; both the full recovery and
native game remain incomplete. Existing native code and evidence are preserved.

Start with [handoff](docs/HANDOFF.md), [current status](docs/STATUS.md), and the
[process and full-phase completion criteria](docs/ORIGINAL_TARGET_PROCESS.md).
[AGENTS.md](AGENTS.md) governs agent work; [architecture](docs/ARCHITECTURE.md),
[evidence rules](docs/RECOVERY.md), and [reference policy](docs/REFERENCES.md)
define implementation boundaries.

## Current verified recovery

The private source rebuild integrates **4,045 nonoverlapping matched source
regions / 99,605 body bytes**, plus 38,159 frozen NOP padding bytes. The complete
packaged output matches all **4,485,392 bytes** and the expected SHA256.
This still uses mostly original-byte scaffolding. Original headers, file padding
and overlay are explicitly retained; raw linker output differs structurally.
Region counts are not independently confirmed function counts. Types, function
boundaries and game/library classification remain partly unresolved.

The [accepted A2 batch](docs/ORIGINAL_TARGET_BATCH_20261020_A2.md) records the
source reproductions, independent review and full-file ledger. See
[toolchain setup](docs/ORIGINAL_TARGET_BUILD.md) for the preserved initial baseline.
All proprietary inputs/generated recovery artifacts stay ignored and private.

## Active continuation

This existing chat is the build/integration owner; up to two medium-reasoning
recovery workers use isolated private outputs. The user has activated the sustained recovery goal; [current status](docs/STATUS.md)
and [handoff](docs/HANDOFF.md) track it. The [prepared goal
condition](docs/ORIGINAL_TARGET_GOAL.md) remains as its recorded launch text.

## Preserved native work

[Native-phase archive](docs/NATIVE_ARCHIVE_20261020.md) preserves the previous
instructions, handoff, architecture, recovery/reference history and README.
The last native delivery before this process update was `3b46136` (INI index
growth and key lookup). Source, CMake, tests and native launch scripts remain
unchanged; their old playable checkpoints and remaining limitations are described
in [the archived README](README_NATIVE_20261020.md). Native feature delivery and
SDL acceptance are deferred-phase requirements, not current batch gates.

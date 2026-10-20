# Red Alert 2 original-target recovery

The active project reconstructs readable C/C++ for the exact user-supplied base
RA2 executable before a later native Mac adaptation. It is incomplete.

Root `src/recovered/` contains **6,799 accepted source files**, retaining the A10
baseline and reviewed A11/A12 improvements. They compile to **219,720 matched body
bytes** plus **57,761 frozen NOP padding bytes**. Another **3,492,324 logical `.text` bytes remain original
scaffolding**, with unresolved code/data/library classification. These are
matched intervals, not certified original functions or a playable-game claim.

| Path | Purpose |
| --- | --- |
| `src/recovered/` | Canonical accepted recovered C/C++, tracked in Git |
| `manifests/` | Source hashes, recorded options, bindings and frozen provenance identities |
| `tools/original_target/`, `tests/` | Active authored build/acceptance tools and synthetic tests |
| `docs/` | Active recovery process, status, handoff and batch evidence |
| `historical/native-reconstruction/` | Preserved native source, CMake, scripts, tests, tools and docs |
| Ignored `private/`, `build/` | Legitimate game/compiler inputs, byte scaffolding, experiments and outputs |

Navigate by [supported source purpose](docs/RECOVERED_SOURCE_INDEX.md).
Read [status](docs/STATUS.md), [handoff](docs/HANDOFF.md) and
[build setup](docs/ORIGINAL_TARGET_BUILD.md). Configure private inputs in
`private/original-target.local.json` and select a Python with the dependencies in
`requirements-research.txt` through `RA2_PYTHON`. Then:

```sh
./test.command
./run.command       # verify input/source hashes; does not launch the game
./build.command     # fresh compile, strict extent checks, assemble/link/package
```

The fresh build consumes tracked root sources, using their recorded VC6 options
in the existing local CrossOver bottle. It executes no ignored authored scripts
and reruns no candidate-search matrix. Private input paths are configurable;
clang selection honors `DEVELOPER_DIR` through `xcrun`, or an explicit assembler.
No download or installer is part of the build.

Complete packaged reference size: **4,485,392 bytes**, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output differs. Packaging retains original headers, file padding and
overlay after checking every logical payload and the complete zero virtual tail.
Exact output still relies on substantial original-byte scaffolding.

The recovery goal is active and incomplete. Native adaptation
and Yuri's Revenge remain later work. See [provenance](THIRD_PARTY.md); this local
migration grants no rights to proprietary material and publishes nothing.

[A11](docs/ORIGINAL_TARGET_BATCH_20261020_A11.md) makes34 serializers share a
documented COM layout and adds17 readable initializers. Candidate regeneration
preserves manual canonical edits. Semantic understanding and source-organization
debt remain separate from exact output.

Capture semantic understanding during recovery: name supported operations without
waiting for original class/developer names, preserve address provenance, and connect
families through observed calls, data and shared layouts. The completed source must
be navigable with documented subsystem relationships and explicit uncertainties;
exact byte coverage and formatting alone do not establish that endpoint. See the
[ongoing process and completion criteria](docs/ORIGINAL_TARGET_PROCESS.md).

The [one-time accepted-source catch-up](docs/ACCEPTED_SOURCE_CATCHUP_20261020.md)
names823 operations and expands789 one-line sources, with zero new-byte credit.
The fresh complete build still matches every target byte; the goal remains paused.

Understood operations use descriptive actual filenames with address suffixes in
conservative purpose/family directories; unknown/discovery files may remain
address-only. The [source index](docs/RECOVERED_SOURCE_INDEX.md) supplements that
tree. [823 byte-identical moves](docs/ACCEPTED_SOURCE_PATHS_20261020.md) and their
canonical mappings preserve existing coverage, options and bindings.

[A12](docs/ORIGINAL_TARGET_BATCH_20261020_A12.md) adds19exact regions and joins
seven construction/copy interfaces in real shared declarations. Historical
exact-target evidence actively guides connected work. The full6,799-source build
matches every supplied byte; substantial scaffold, unmatched bodies and source
architecture work remain. Native porting will require further design work.

# Original-binary-first process

Workflow and full-phase completion contract. [AGENTS.md](../AGENTS.md) holds the
fixed constraints; [STATUS.md](STATUS.md) the generated numbers; [HANDOFF.md](HANDOFF.md)
current work; [ORIGINAL_TARGET_BUILD.md](ORIGINAL_TARGET_BUILD.md) tools and commands.
Per-batch records up to A15 are in [history/](history/).

## Phases

1. **Reference foundation (done):** original-byte scaffolding, original data and
   PE metadata link and package to the exact supplied file. Zero source credit.
2. **Source recovery (code done, 2026-12-02):** every code function is exact from C/C++, linked
   library members or assembled handwritten assembly (Reproduced .text 99.97%; STATUS lists the
   remainder). Data as source is the standing secondary goal (user, 2026-12-02), reported beside
   the code figure and outside acceptance.
3. **Clean-up (active):** the clean-up end point below and the 2026-12-02 quality review
   (readable source, retired tools, documents), each source change byte-neutral under the
   whole-file build.
4. **Native adaptation:** lives in github.com/meastes/redalert2-modern, which builds this tree at a
   pinned commit. Not a gate on this repository's phases.

## The recovery loop

There is one tree at the repository root (section "One tree" below). The loop:

```text
edit src/<unit>.cpp ──> rebuild.py check <unit> ──> iterate on the misses ──> landing ──> commit
                                                     (catalog, structure gate, whole-file build)
```

**Check.** `tools/original_target/rebuild.py check UNIT` compiles the unit once with the real
compiler and compares every row with the original, references resolved by name; it lists the
object's other functions. `diff_candidate.py` scores a scratch draft instruction by instruction.
Change statement order, temporaries, types, signedness, expression grouping, loop form, inlining or
the option variant; the source-shape rules are in [VC6_MATCHING_NOTES.md](VC6_MATCHING_NOTES.md).
Time-box each function (about 30 minutes per KB of body, capped at four hours); record the best score
and move on. A miss is never closed; anyone may resume it.

**Land.** The owner's landing runs `rebuild.py catalog` (the structure gate), the whole-file build and
`manifests/progress.csv`. No separate reviewer is required for source, tool or build changes: the
catalog audit and the exact whole-file build are the checks. Rulings follow the decision policy in
[AGENTS.md](../AGENTS.md) and the precedents in [DECISIONS.md](DECISIONS.md).

**Honest source.** Nothing added only to steer the inliner or register allocator: no empty or dead
inline calls, `if (0)` code, `__forceinline`, or aliases declared only to force an out-of-line call,
except the flagged kinds AGENTS.md lists. A natural Westwood shape (an inline helper that is a real
operation, a macro, a local) is fine.

The earlier tree's loop (seed, sweep, plans, `compile_candidates.py` promotion) and the worker rules
of that time are in [history/ORIGINAL_TARGET_PROCESS_LOOP_SRC_FINAL.md](history/ORIGINAL_TARGET_PROCESS_LOOP_SRC_FINAL.md).

**Build and commit.** Run `./build.command` once before committing accepted source or build-logic
changes; it must reproduce the complete packaged file. Run `status.py --write`, update `HANDOFF.md`
in a few lines, commit.

**One tree (user decision 2026-11-24/25: layout move at port parity; before it, the rebuild was the
tree of record from 2026-11-24 under the decision of 2026-11-22).** The tree at the root (`src/`,
`include/`, `asm/`, catalog `manifests/catalog/`) is the exact-match tree: acceptance, STATUS,
ByteMatch and the public snapshot follow it. The earlier tree is the tag `src-final`; its catalog
(`manifests/original_target/`) stays read-only as the evidence the rows cite (bounds, hashes,
`bound_population`). The native ports live in github.com/meastes/redalert2-modern and vendor this
tree at a pinned commit. `tools/original_target/gate_scope.py --base REV` decides the gate:

- Documentation only: scope `none`.
- Anything else the build or tools read: scope `exact`. The gate: `rebuild.py check` of each touched
  unit, `rebuild.py catalog` (it runs the structure gate), the whole-file build `./build.command`
  (= `build.py --config build/r/rebuild-config.json --manifest manifests/catalog`) and, for a tool
  change, `./test.command`, as the owner's landing script does.
- `manifests/original_target/`: scope `frozen`, refused (`join_gate.py` refuses it).

There is no tree switch (`RA2_TREE` is gone; `tree.py` names the one layout). STATUS shows the tree
first and src-final as the frozen reference column, never added. Rebuild-only commits publish at
most hourly.

## Accounting

The canonical manifest and git history are the record. `status.py` reports
regions, body bytes, frozen padding, remaining `.text` scaffold and matched
bytes per hour from the manifest's commit history. Keep these categories
separate in any claim:

- Recovered C/C++ body bytes (exact receipts in the manifest).
- Compiler padding/alignment: no source credit.
- Remaining original machine-code scaffold.
- Evidenced original handwritten assembly, with justification.
- Identified library components with provenance and license boundary; unclassified
  bytes are never silently excluded as library code.
- Original data, resources, zero tails, PE headers, file padding and overlay.
- Unresolved or conflicting ranges, boundaries, signatures and references.

Region counts are not verified function counts; no whole-game percentage beyond
the `.text` byte ratio.

## Full-phase completion criteria

The original-target decompilation is complete only when a final auditable record
demonstrates all of these:

1. **Complete justified coverage.** The whole supplied image is accounted for with
   defensible nonoverlapping ranges/categories and connections. No unexamined
   potential game code, unresolved game/library split or uncertain code/data area
   is omitted to manufacture completion; boundary, dispatch, signature and ABI
   issues affecting the claim are resolved.
2. **Game/program code recovered.** All game/program machine code builds from
   recovered readable C/C++, except evidenced original handwritten assembly and
   identified, reproducibly supplied or rebuilt library components. No hidden
   scaffold, instruction arrays, lifted runtime or opaque library bucket. The
   source is navigable: descriptive function/symbol names and filenames where
   operations are understood, meaningful parameter/local names, observed
   layouts/interfaces, purpose-based grouping and documented subsystem
   relationships, entry points, key data and interactions, with address mappings
   and explicit bounded uncertainties. Anonymous exact matches alone do not meet
   this. Unknown original developer/class names and perfect field knowledge are
   not gates; unresolved behavior, coverage, references or ABI cannot be excused
   as naming uncertainty.
3. **Reproducible complete exact build.** A fresh compile/assemble/link/package
   from documented source, legitimate frozen inputs and identified tools
   reproduces every supplied byte and the SHA256, without masks. Retained data/PE
   metadata and raw-linker differences are explicit. Matched padding is not
   source recovery; cached binaries do not replace a fresh build.
4. **Reviewed final accounting.** The final sources, build logic, range ledger,
   provenance, library/assembly exceptions and unresolved-work audit are reviewed,
   stating what was independently reviewed versus locally checked.
5. **Clean-up end point** (user, 2026-11-15). Generated by
   `tools/original_target/cleanup_census.py --block` and reported in every status:
   1. every unit with a TibSun or mischa85 counterpart reads as ordinary source:
      real names, no decompiler-style variables, no placeholder names, no
      address-named files;
   2. every unit without a counterpart has no decompiler-style variables and no
      address-named files (names that cannot be established stay `unknown_0xNN`);
   3. every function sits in its unit's file, except recorded leftovers (shared
      initialisers, rows held by Print_CRCs/WinMain, the true .CRT$XCU groups);
   4. all typed data is produced from source; untyped data stays original bytes
      and is counted;
   5. the non-exact drafts stay labelled drafts, counted with their bytes (none is left in the
      count since 2026-12-02; the guarded draft texts still in some files are review item 9).

These complete base original-target decompilation, not native porting,
playability, YR recovery or distribution. Never mark unfinished work complete
because time, usage or a ready queue ran out.

## Canonical layout

Accepted source lives in tracked `src/` (one file per original translation unit) with
one header per class in `include/`, catalogued in `manifests/catalog`. The earlier tree
(`src/recovered/` with descriptive purpose directories and address suffixes, and `src/shared/`) is
the tag `src-final`, pinned by its catalog `manifests/original_target/`. Fresh builds compile each tracked unit with its recorded options.
Scratch drafts live under ignored `build/` or `private/`. Private inputs are configured, pinned by hash, and
never executed as authored tooling.

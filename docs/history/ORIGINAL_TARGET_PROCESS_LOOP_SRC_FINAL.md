# Original-target process: the earlier tree's recovery loop (archived)

Moved out of docs/ORIGINAL_TARGET_PROCESS.md by lane O276 (quality review item 26, 2026-12-02). This is the
method the earlier tree (`src/recovered/`, catalog `manifests/original_target/`, now the tag `src-final`) was
built with: seed, diff, plan, promote through `compile_candidates.py` / `accept_sources.py`, and the Windows
worker rules of that time. Several tools it names (`class_inventory.py`, `check_plans.sh`/`check_plans.py`,
`source_index.py`) were removed with that tree; read them at the tag `src-final`.

The unit of progress is matched body bytes. The loop is designed to be short:

```text
select ──> seed ──> diff/iterate ──> promote exact ──> build ──> commit
  ^                     │                                          │
  └──── best-score misses stay in the queue ◄──────────────────────┘
```

**Select.** Two ranked queues:

- `class_inventory.py` → `build/classes/classes.md`: vtables, their slot
  functions, vptr writers (constructor/destructor candidates), accepted vs
  remaining bytes, and the vtable sharing most slots (base/sibling hint).
- `sweep_seeds.py` → `build/sweep/queue.md`: every unrecovered contiguous
  function seeded from Ghidra, compiled and scored. Byte-exact rows promote
  directly; rows scoring ≥75 are quick iteration targets.

Prefer class work for the large connected hierarchies (recover the layout once,
then sweep members) and seed sweeps for bulk. Consult
the earlier native reconstruction's notes for names and field meanings (at tag
`historical-final`, `historical/native-reconstruction/docs/`), checking that their addresses
refer to this target.

**Seed and iterate.** `seed_candidate.py ENTRY` writes
`build/candidates/ENTRY/candidate.cpp`. `diff_candidate.py FILE --entry ENTRY
[--watch]` compiles under each recorded option set and prints:

- `score`: exact instruction agreement after alignment (100 = identical).
- `loose`: agreement ignoring absolute addresses and unresolved references.
- `shape`: agreement of the mnemonic sequence (structure, ignoring registers).

High shape with low score means control flow is right and register allocation
or scheduling differs. Change statement order, temporaries, types, signedness,
expression grouping, loop form, inlining or the option variant. Replace Ghidra
type names with shared types as the layout becomes clear. Time-box each function
(about 30 minutes per KB of body, capped at four hours; big functions get the controlled-study method: lab experiments that yield a rule, then the rule applied); record the best score in the handoff or queue
and move on. Misses are never closed permanently; anyone may resume one.

**Promote.** Build a candidate population (bounds from the frozen inventory,
padding from the gap inventory, references bound by name) and run
`compile_candidates.py`. Its strict audit is the acceptance test. Install exact
sources under a descriptive path in `src/recovered/` and add the regions to
the catalog `manifests/original_target/`. No separate reviewer is required for
source, tool or build changes: the strict audit and the exact whole-file build
are the checks.

**Worker rules.** Workers iterate in private scratch folders and hand the owner
plans; the owner accepts, builds and commits.

- **Writes.** Write only under your own `build/class-work/<Worker>/` folder plus
  plan JSONs beside it. Never write `src/`, `manifests/`, `docs/`, `tools/` or
  the private configs, and never run `accept_sources.py` or `build.command`
  against the main tree.
- **Frozen inputs.** Once a plan is delivered, its drafts and header copies are
  frozen. A later round uses a new folder; never edit or rename a delivered draft
  in place, since acceptance reads it.
- **Plan shape.** A plan is one translation unit in address order. It takes a
  hand-written population whole unless it sets `allow_split`, which is only for
  separate-unit populations. Where the inventory bound is wrong, state
  `body_bytes` with evidence.
- **Shared headers.** Propose changes as header copies (`<Worker>/shared/`),
  based on the current `src/shared`; rebase after each commit.
- **Honest source.** Nothing added only to steer the inliner or register
  allocator: no empty or dead inline calls, `if (0)` code, `__forceinline`, or
  aliases declared only to force an out-of-line call. A natural Westwood shape
  (an inline helper that is a real operation, a macro, a local) is fine.
- **Kept elsewhere.** Bind a compiler-generated copy as kept elsewhere only to a
  real copy found at another address. Never bind a non-matching instance to its
  own address, and never treat output that the original has no copy of as dead:
  its absence means the source shape is wrong.
- **Check before delivery.** `tools/original_target/check_plans.sh NAME HEADER_DIR
  PLAN...` runs the real acceptance in a throwaway worktree (set `RA2_CONFIG` to
  your own compiler config). A plan is deliverable only when it accepts there
  with nothing missed. When a delivery changes a shared header, add `--build`
  (`check_plans.py --build ...`): the full build then runs in the same worktree
  and catches units outside the plans that the header change breaks.
- **Reports.** One consolidated report per round: plans with item counts and
  bytes, header changes, best-score misses, and decisions needed. Append notes
  to your folder's `NOTES` file so a successor can resume.
- **Shell.** On the owner's Mac `cp`, `mv` and `rm` are interactive aliases
  that hang background commands at a prompt; use `/bin/cp -f`, `/bin/mv -f`,
  `/bin/rm -f`. On Windows, `check_plans.py` needs `RA2_CHECK_ROOT` set to a
  short folder (paths stay under 260 characters).
- **Keep running.** Send round reports as messages and continue straight into
  the next round; a final hand-back ends the run. End it only when you are
  blocked on an owner decision with nothing else to do, or out of work.

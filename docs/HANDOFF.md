# Active handoff — original-target decompilation

The user activated the sustained recovery goal after preparation commit `73b48f5`.
Batches A1/A2 advance it; **the full goal remains active and incomplete**.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Owner and accepted state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns original-target build,
shared declarations/symbols, acceptance, integration and canonical status. Up to
two medium recovery workers use isolated private outputs/frozen shared inputs.
The native implementation remains preserved at its last delivery `3b46136`; no
other chat's goal was changed or formal release claimed. Check concurrent writes.

Latest [A2](ORIGINAL_TARGET_BATCH_20261020_A2.md) state: **4,045 nonoverlapping
matched source regions / 99,605 C++ body bytes / 38,159 frozen NOP padding bytes**.
Since the initial1,815-region state this adds2,230regions/75,635bodybytes through
forwarding/virtual wrappers, constructors, owned-buffer cleanup and global FP/math
conversion routines. Earlier [A1](ORIGINAL_TARGET_BATCH_20261020_A1.md) is preserved.

Every packaged output byte matches the supplied **4,485,392-byte** target, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output is structurally different; original PE headers/padding/overlay
packaging remains explicit. Most code is still original scaffold:3,632,041logical
`.text` bytes, not all classified as instructions. Counts are source intervals,
not confirmed original functions or a whole-game completion percentage.

## Current immutable evidence

Private root: `private/original-target-20261020/`.

- Final manifest: `build/goal-a2-fresh-composed/accepted.json`, SHA256
  `00eda8fda68fa947eb68ef187741941cb46f52c0b2956224c720d239038dd4a1`.
- Final complete build: `build/goal-a2-fresh-composed/composition-receipt.json`,
  35.248s. It uses unchanged freshly built A1 plus newly source-reproduced FP
  objects; it does not falsely claim every old matrix was rerun for A2.
- FP source reproduction receipts: `build/rebuild-1792513376499199000/` (706regions,
  36.575s) and `build/rebuild-1792513377938683000/` (940regions,29.610s).
- FP frozen delivery: `goal-recovery-fp-a1/final-evidence.json`; explicit source/
  script snapshots exist for each generation, including the zero-yield `/Op` trial.
- Author-independent component/width/reference reviews and changed fresh-object/
  full-file artifact extension:
  `goal-coverage-a1/ACCEPTANCE_EXTENSION_A2_FRESH_FINAL.md`,
  `ACCEPTANCE_REVIEW_FP706.md`, `ACCEPTANCE_REVIEW_FP940.md`.
- Ledger: `goal-coverage-a1/final-source-ledger-a2/`,72,286nonoverlapping rows
  covering all4,485,392file bytes. Original/evidence categories and previous ledgers
  remain intact.8,245archive-identity bytes remain scaffold with zero source credit
  or final library exceptions;16instruction/data conflict and9undecodedbody bytes
  remain explicit. Equivalence links the ledger to the final fresh-object manifest.
- Tracked acceptance tools `tools/original_target/{coff,verify_manifest,compose}.py`
  have author-independent V4 review and seven negative probes. Seven synthetic
  parser tests pass. Frozen original/helper proof and native sources are unchanged.

Exact bytes preserve original x87 operand order, but source global types/API/ABI,
FP control word/precision/portability and helper-library identity remain qualified.
The accepted `__ftol` calls bind the inspected original target, not a recovered
helper implementation. No native gameplay/port, YR or pristine-authenticity claim.

## Next ready work

The two medium workers finished the current delivery/review/ledger assignments;
no recovery command is intended to remain running at this checkpoint. Verify live
agent/session state before reuse; do not restart an actually live command because
an observation expires. No persistent supervisor/automation was created.

Continue inventory/boundary/classification improvements alongside confidently
bounded sweeps; a complete inventory audit is not a prerequisite for source recovery.

1. Refresh remaining recurring-shape ranking against the4,045accepted ranges using
   frozen inventory, not a new expensive whole-program analysis. The previous
   `goal-coverage-a1/recurring-shapes*.json` identifies a substantial unhandled
   loop/container equality family (159seeded hypotheses/about9,858bodybytes before
   re-filtering). Recover reusable loop/signature/layout forms, with exact full
   extents and supported references, while leaving hard cases scaffolded.
2. Investigate module/option differences and independently justified boundaries for
   remaining source misses.41FP candidates are full-extent mismatches; do not trim
   them or infer expected lengths from candidate alignment. `/Op` yielded no matches.
3. Build shared global/type/reference classification from the new explicit bindings
   and refine library/code/data uncertainty. Keep exact archive-section identities
   separate from whole-component exemptions or C-source progress. Preserve original
   global alias/order/width behavior; temporary per-source names are not final APIs.
4. Review and compose the next exact batch, exercise changed source/build coverage
   and compare every packaged byte. Refresh the ledger by immutable overlays;
   do not regenerate unchanged Ghidra/archive/original matrices. Check source/
   compiler/COFF/manifest hashes and record generation/queue/compare/link/repair costs.

Use true population ownership when composing prior unions. Never compile a merged
candidate population as a single source batch. The tracked `compose.py` route is
incremental; source-reproduction commands and existing tools are in the A1/A2
notes. Independent artifact review is distinct from actual compiler execution.
Native owner/feature/arm64/SDL acceptance remains later, not a recovery batch gate.

The initial process/baseline and earlier native instructions are preserved in
[build setup](ORIGINAL_TARGET_BUILD.md) and
[native archive](NATIVE_ARCHIVE_20261020.md). No new downloads, Windows steps,
global tool/license changes, publication or other chat lifecycle changes are
authorized by continuation. One batch, region count or file reconstruction does
not complete the full-phase criteria in [process](ORIGINAL_TARGET_PROCESS.md).

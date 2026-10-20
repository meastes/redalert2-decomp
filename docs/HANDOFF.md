# Active handoff — original-target decompilation

Process preparation: 2026-10-20. No goal was activated by this update.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence rules](RECOVERY.md), and
[build instructions](ORIGINAL_TARGET_BUILD.md).

## Current ownership and state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns the original-target
build, declarations/symbols, acceptance, integration and canonical status.
Up to two medium recovery subagents may work in disjoint private outputs once the
user activates the sustained goal. The completed inventory/recovery workers have
finished; the process update itself launches none.

The earlier native chat was observed idle at `3b46136` before editing, with a
clean tree. This records a process-documentation handoff authorized by the user,
not a formal release or a change to that chat's goal. Recheck ownership and
concurrent writes before implementation. Preserve the native implementation and
all previous evidence; do not resume its old next-child queue as the active plan.

## Verified baseline

Private root: `private/original-target-20261020/`.
Integrated receipt: `build/union-1792510609009051000/rebuild-receipt.json` beneath
that root. **1,815 nonoverlapping matched source regions, 23,970 body bytes,
14,594 frozen NOP padding bytes**; full packaged **4,485,392-byte** output is exact.
[Build note](ORIGINAL_TARGET_BUILD.md) gives the full hash, immutable accepted
manifests, reproduction command, tool dependencies and measured evidence.

Most code remains original-byte scaffold. This is not full decompilation or a
confirmed original function count. Ghidra ranges/types/ABIs and library/game
identity remain partly uncertain. Whole-file equality includes explicit original
PE headers/padding/overlay packaging; raw linker output is not the exact file.

## Next broad recovery priorities

Inventory/boundary/classification improvements run alongside broad sweeps of
confidently bounded populations. A complete whole-program inventory audit is
not a prerequisite for source recovery; unresolved coverage remains a final
completion limitation. The priorities below are not a serial dependency chain.

1. Audit the existing boundary/coverage deltas and classify unknown executable
   ranges, shared tails, thunks, code/data and library ownership without replacing
   frozen accepted ranges opportunistically. Maintain an honest coverage ledger.
2. Expand reusable reference/signature/type/control-flow transformations for
   recurring unmatched populations. Use broad candidate/compile/compare batches;
   leave bounded hard cases in the scaffold. Raw Ghidra C is available separately;
   the accepted baseline uses conservative instruction-to-C transformations.
3. Review exact receipts and compose accepted source into the original-target
   build. Refuse overlapping/unknown extents and references; check placement,
   logical section bytes and every byte of the packaged executable. Record costs.
4. After each batch reassess remaining full-phase scope and choose the next useful
   population. No native feature/owner adaptation/arm64/SDL acceptance per batch.

Use compact private assignments and immutable handoffs; workers never mutate
central build/state files. No recovery work or new worker launch is part of this
documentation-only preparation. The user-facing prompt is
[ORIGINAL_TARGET_GOAL.md](ORIGINAL_TARGET_GOAL.md).

Previous native state is preserved exactly in
[HANDOFF_NATIVE_20261020.md](HANDOFF_NATIVE_20261020.md), indexed with the other
historical entry points in [NATIVE_ARCHIVE_20261020.md](NATIVE_ARCHIVE_20261020.md).

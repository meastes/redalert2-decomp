# Active handoff — original-target decompilation

The user activated the sustained recovery goal after preparation commit `73b48f5`.
The goal remains active; batch A1 advances it and does not complete the phase.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence rules](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Owner, accepted state and evidence

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns original-target build,
shared declarations/symbols, acceptance, integration and canonical status. Use up
to two medium recovery workers in isolated private outputs and frozen shared inputs.
The native implementation remains preserved at its last delivery `3b46136`; no
other chat's goal was changed or formal release claimed. Check concurrent writes.

[Batch A1](ORIGINAL_TARGET_BATCH_20261020_A1.md) is accepted: **2,399 nonoverlapping
matched source regions, 55,509 C++ body bytes, 18,428 frozen NOP padding bytes**.
This adds584regions/31,539bodybytes through forwarding/virtual wrappers, constructors
and owned-buffer cleanup. Fresh eight-population source build passed in149.025s;
every packaged output byte matches the supplied4,485,392-byte target and expected
SHA256. Raw linker output still differs; PE headers/padding/overlay are retained.

Private root: `private/original-target-20261020/`.

- Latest accepted manifest: `shared/union-1792512611408384000/manifest.json`, SHA256
  `37f4468d9fa552d5bbea18942ac442695982a3fe1f19f2548eac87d550d2436c`.
- Fresh-source receipt: `build/union-1792512611408384000/rebuild-receipt.json`.
- Current provenance audit: `goal-build-a1/fresh-source-provenance-audit-v4.json`.
- Author-independent review: `goal-coverage-a1/ACCEPTANCE_REVIEW_V4_FINAL.md` and
  changed fresh-object/artifact extension `ACCEPTANCE_EXTENSION_FRESH_A1.md`.
- Full-file ledger: `goal-coverage-a1/final-source-ledger-a1/`; all4,485,392file
  bytes partitioned, unresolved categories preserved. Separately8,245bytes match
  supplied VC98 archive sections: identity evidence, no source credit/exemption.
- Worker source delivery: `goal-recovery-calls-a1/final-evidence.json`; older
  generator versions were not all snapshotted, but frozen source recompilation
  and decisive exact evidence are available. Snapshot each future generator version.

Most code remains original scaffold:3,695,868logical.text bytes, including uncertain
code/data/padding. Ghidra boundaries, game/library split, types and ABIs remain
partly unresolved. These are source intervals, not confirmed original functions.
Full-phase completion is unproven; no native gameplay/port or YR claim.

## Next broad work and live assignment

Inventory/boundary/classification improvements run alongside broad recovery of
confidently bounded populations; a complete inventory audit is not a batch gate.

The medium source worker has the next independent FP-global/math-call transformation
assignment in `goal-recovery-fp-a1/`, excluding the accepted2,399intervals. Its first
frozen generation has1,687candidates (global expressions and scalar math/conversion
calls); compiler work was running when this checkpoint was written. It is **not**
accepted or integrated yet. Inspect its actual agent/run handle and receipts before
assuming completion; do not restart a live job from a stale timestamp. The coverage
worker finished its A1 ledger/review lane and can take the next disjoint assignment.

Next owner actions:

1. Consume FP worker immutable source/compiler/manifest evidence. Extend support
   only with inspected references and independently frozen full bounds; preserve
   misses. Check DIR32 operands, mathcall signatures and compiler-helper bindings.
2. Use tracked `tools/original_target/verify_manifest.py` to audit selected source
   and COFF provenance before composition. `compose.py` is an incremental build
   route with correctly recorded compiler-output reuse. Preserve true population
   owner metadata when combining prior union manifests; do not synthesize a merged
   candidate population for compilation.
3. Integrate a coherent exact batch and check complete packaged output. Review
   changed acceptance/build logic independently; record local reproduction versus
   independent artifact review accurately. Refresh the range ledger by overlaying
   new accepted ranges, not regenerating unchanged Ghidra/archive research.
4. Continue broad recurring transformations and resolve boundary/library/code/data
   uncertainties within the full objective. Do not stop at one batch or resurrect
   the old native next-child queue. Native feature/owner/arm64/SDL gates are later.

Preparation history and the original1,815-region starting point remain in
[build setup](ORIGINAL_TARGET_BUILD.md) and the private initial union receipts.
Previous native instructions/handoff are exact snapshots indexed in
[NATIVE_ARCHIVE_20261020.md](NATIVE_ARCHIVE_20261020.md). No new downloads, Windows
steps, global tool/license changes or publication are authorized by continuation.

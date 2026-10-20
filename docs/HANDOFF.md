# Active handoff — original-target decompilation

The user activated this sustained goal after preparation commit `73b48f5`.
Batches A1–A5 advance it; **the full goal remains active and incomplete**.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Ownership and accepted state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns build, shared declarations/
symbols, acceptance/integration and canonical status. Use up to two medium recovery
workers in isolated private outputs with frozen shared inputs; owner also medium.
Native work remains at `3b46136`. No other chat's goal changed or formal release
claimed. Verify concurrent writes and actual live worker/process state before reuse.

Latest [A5](ORIGINAL_TARGET_BATCH_20261020_A5.md): **5,941 nonoverlapping matched
source intervals / 170,404 C++ body bytes / 51,342 frozen NOP padding bytes**.
A5 adds 706 affine/integer-FP/chained power/math wrappers and 26,417 body bytes.
Earlier [A4](ORIGINAL_TARGET_BATCH_20261020_A4.md),
[A3](ORIGINAL_TARGET_BATCH_20261020_A3.md),
[A2](ORIGINAL_TARGET_BATCH_20261020_A2.md) and
[A1](ORIGINAL_TARGET_BATCH_20261020_A1.md) retain their exact evidence and costs.

Packaged output matches all **4,485,392 supplied bytes**, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output differs; original headers/padding/overlay packaging is explicit.
**3,548,059 logical `.text` bytes remain original scaffold**, not all classified
as code. Counts are intervals, not confirmed original functions or whole-game
percentages. Most source recovery and substantial classification remain.

## Immutable evidence

Private root: `private/original-target-20261020/`.

- Final manifest: `build/goal-a5-fresh-composed/accepted.json`, SHA256
  `cd6660e576b1bae28fa75cdf4d9c80d099532d2be3c41636576edf6bfc240f09`.
- Complete build: `build/goal-a5-fresh-composed/composition-receipt.json`, 39.901s.
  Unchanged A4 plus both newly source-reproduced A5 populations; unchanged earlier
  compiler/original matrices were not rerun. Private driver snapshots supplement
  the normal tracked acceptance-tool snapshot without modifying old receipts.
- Owner fresh source/full-reference reproductions:
  `build/rebuild-1792515235245202000/` (467 intervals, 22.909s), and
  `build/rebuild-1792515243491814000/` (239 intervals, 20.313s).
- Frozen worker delivery: `goal-recovery-fp-a5/final-evidence.json`, SHA256
  `5470da1f8ee35a2520ef371b42faa9e9232a8df43624bf6fd9f619d0986a59b8`.
  724 independently bounded candidates; 706 exact; 18 extent-size misses retained
  (three affine, nine integer-scale, six chained). Every generator/source version,
  original field/width audit, source model, attempt and cost is preserved.
- Independent source/order/width/ABI qualifications, fresh-object mappings and
  final actual artifact acceptance: `goal-coverage-a5/REVIEW_A5_FINAL.md`,
  `HANDOFF_A5_FINAL.md` and `independent-a5-output-check.json`. All 5,941 transferred sections/
  bindings, four linked logical payloads, 3,127,748 zero-tail bytes and every
  packaged byte checked. Reviewer did not rerun compiler/linker; owner did.
- Ledger: `goal-coverage-a5/final-source-ledger-a5/`, 72,402 nonoverlapping file
  ranges sum to 4,485,392 bytes; partition SHA256
  `761c9cd7437a76593a8b11802f1888e9ad9da500ce9560dcd11adc5764830a96`.
  Existing 8,245 archive-identity bytes remain scaffold with no source credit/final
  library exception. Sixteen instruction/data-conflict and nine body-without-
  instruction bytes remain unresolved. Older category/virtual evidence is preserved.

## Helper and type boundaries

`goal-coverage-a5/targeted-helper-library-probe.json` proves the original 25-byte
`0x7821b0` wrapper equals the complete `__CIpow` extent in legitimate VC98 LIBC/
LIBCMT archive objects. This supports x87-register intrinsic ABI/load order, not
all 541 object-section bytes, the full power implementation or a library exception.
It remains separate identity evidence with zero implementation/source credit.

Original conversion helper `0x77f110` is not stock VC98 `__ftol`: its 61-byte body
conditionally loads `0x0e7f` at `0x7d8964` (truncation/53-bit precision) and does
not restore it. Source casts lower to that actual bound target; do not infer stock
CRT identity, recovered helper code or portable FP-state equivalence. Math callee
`0x4ba410` remains opaque. Preserve exact x87 operation/load order and scalar widths.

Global/class/API/type/ABI identities, aliases/lifetimes and library origins remain
qualified. Exact target operations are not unrestricted portable C++ semantics.
A4 opaque pushed code-address declarations recover no callback bodies/extent/API.
No native/SDL/gameplay, pristine authenticity or YR claim follows.

## Reviewed build changes

Tracked COFF reader now indexes immutable parsed symbols/section offsets. Prefix
ambiguity, defined-function filtering, alias offsets, auxiliary extent precedence
and backing caps are unchanged. No source/object/reference/byte checks removed.
Actual A4 full audit: 19.664s before, 10.158s tracked candidate with identical full
result (prototype 9.380s). Twelve synthetic tests pass; independent old/new checks
covered 25 actual objects / 17,788 selectors with identical 17,666 results and
122 refusals. Evidence: `build/audit-io-a5/` and
`goal-coverage-a5/coff-index-independent-review.json`. Parsed-object mutation is
outside the explicit immutable-snapshot contract; production does not mutate them.

Current `tools/original_target/coff.py` SHA256:
`71a08ef7b773681db733dfae265d763056435a10012d01c735bcc04a812228e8`.
V4 verifier/composer hashes remain unchanged; all three tools snapshot per composition.
Approved A3 private integrator object-read/hash cache remains unchanged; its old/
candidate/control/adoption/negative-check evidence remains in A3 paths. Neither
optimization counts as source recovery. Native code/proofs remain unchanged.

## Live state and next work

Source worker `goal_recovery_calls` finished/froze A5 and reports no active jobs.
Coverage worker `goal_coverage` finished component/fresh-object/artifact/ledger
checks, final prose and a cheap current-rank refresh under `goal-coverage-a5/`.
Verify actual agent/session state before reuse; never restart a live command merely
because an observation expires. No persistent supervisor/automation exists.

1. Use `goal-coverage-a5/remaining-shapes-after-a5.jsonl` (5,941 exclusions),
   SHA256 `42577c686a33733a188941926f47585c34bb13bdbecb95b22fb1223f4458e65e`.
   Promising baseline cleanup families: 179 hypotheses / 7,518 body bytes and
   183 / 7,137, differing in pre-call count-clear order. Also guarded four-word
   global copies (76 / 4,256; stack arguments/RET8 and alias-sensitive write order),
   and global ECX-receiver initialization (160 / 3,680; custom thiscall/EDX-zero
   convention). These are hypotheses, not additive source-progress denominators;
   preserve each independent inventory population and original gap provenance.
   Expand reusable ordinary C++ forms after original layout/control-flow/reference
   checks. No new giant Ghidra pass or whole-program audit prerequisite.
2. Keep A2's 41 FP, A3's seven loop, A4's 37 and A5's 18 misses explicit. Resize35
   remains zero accepted across three source variants / four standard options
   plus six owner module options: preserve both frozen failed evidence packages.
   Do not trim bounds, mask bytes, invent alignment or count hard cases as assembly.
3. Refine code/data/library/shared-type/ABI evidence alongside source recovery.
   A3's bounded 7,630-relocation corpus / 2,923 targets / 2,487 memory targets /
   2,421 scalar-declared globals is not a whole-program alias/object model. Do not
   merge declarations or exclude libraries on access widths/names/decompilation alone.
4. Review new manifests, freshly compile changed populations, compose with unchanged
   accepted state and compare every packaged byte. Preserve true population ownership;
   never compile a union manifest as one candidate population. Overlay the ledger,
   preserve previous scripts/failed attempts and record actual/unavailable costs.

Exact commands are in A1–A5 notes. Local reproduction and independent review remain
separate. Native arm64/SDL acceptance is later, not a recovery-batch gate. Routine
continuation authorizes no downloads, Windows actions/messages/transfers, global
system/tool/license changes, publication or other chat lifecycle changes. Do not
mark this goal complete at a batch, an empty queue or original-byte reassembly.

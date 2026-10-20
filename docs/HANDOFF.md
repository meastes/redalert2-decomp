# Active handoff — original-target decompilation

The user activated the sustained recovery goal after preparation commit `73b48f5`.
Batches A1–A4 advance it; **the full goal remains active and incomplete**.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Owner and accepted state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns build, shared declarations/
symbols, acceptance/integration and canonical status. Use up to two medium recovery
workers with isolated private outputs/frozen shared inputs; the owner also uses
medium. Native work remains at `3b46136`; no other chat's goal changed or formal
release claimed. Check concurrent writes and actual live worker/process state.

Latest [A4](ORIGINAL_TARGET_BATCH_20261020_A4.md): **5,235 nonoverlapping matched
source regions /143,987C++bodybytes /43,871frozen NOP padding bytes**.
A4 adds401global initializer and331guarded unsigned-offset regions /21,319bodybytes.
[A3](ORIGINAL_TARGET_BATCH_20261020_A3.md) added458search/equality regions;
[A2](ORIGINAL_TARGET_BATCH_20261020_A2.md) FP/math wrappers and
[A1](ORIGINAL_TARGET_BATCH_20261020_A1.md) wrappers/constructors/cleanup are preserved.

Packaged output matches every supplied **4,485,392-byte** target byte, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output is structurally different; original headers/padding/overlay
packaging remains explicit. **3,581,947logical `.text` bytes remain original
scaffold**, not all classified as instructions. Regions are not confirmed original
function counts or a whole-game percentage. Most recovery/classification remains.

## Immutable current evidence

Private root: `private/original-target-20261020/`.

- Final manifest: `build/goal-a4-fresh-composed/accepted.json`, SHA256
  `8cd350e44f4ade1cbcc8665c7f7f63321252e744d22c8c5ab4a77e3c708bd05c`.
- Complete build: `build/goal-a4-fresh-composed/composition-receipt.json`,40.546s.
  Unchanged A3 plus newly source-reproduced initializer/offset objects. Unchanged
  A1–A3matrices were not rerun. Private driver identities/snapshots supplement the
  normal tracked V4 tool snapshot without modifying original receipts.
- Owner fresh source/full-reference reproductions:
  `build/rebuild-1792514634390472000/` (401regions,15.186s),
  `build/rebuild-1792514783530357000/` (331regions,14.036s).
- Frozen global delivery: `goal-recovery-globals-a1/final-evidence.json`, SHA256
  `88f68b5c323bc4f9c7d8453368fd7cbb83784136965baf8f9fc9d71fbaf4de17`.
 416attempted/401exact/15extent-size misses. All154pushed code-address references
  are opaque declarations and recover no callback implementation/extent/signature.
- Frozen offset delivery: `goal-recovery-offsets-a1/final-evidence.json`, SHA256
  `87f6c51fa2dedb26fe53d3ac7d70add3e7405c04cf8a16434caa7d3b0adf6b6f`.
 353attempted/331exact/22extent-size misses. Preserve unsigned32wrapping subtraction,
  rawguardtruth and per-row logical shifts. Initial failed gap-provenance assertion
  and partial generation preserved; excluded181-byte unknown gap was not changed.
- Independent source/layout/ordered stores/refs, actual fresh-object mapping and
  final artifact review: `goal-coverage-a4/REVIEW_A4_FINAL.md`,
  `HANDOFF_A4_FINAL.md` and `independent-a4-output-check.json`. All5,235transferred
  sections, four logical linked payloads and3,127,748zero-tail bytes checked.
  Reviewer did not rerun compiler/linker; owner reproduction is separate.
- Ledger: `goal-coverage-a4/final-source-ledger-a4/`,72,399nonoverlapping rows,
  full4,485,392filebytes; partition SHA256
  `cde910139493ce89cc9945232c41dd561b5cbd3def46250c1eba2c36bfe1c3e6`.
  All8,245archive-identity bytes remain scaffold:zero source credit/library exception.
 16instruction/data conflict and9undecodedbody bytes remain explicit.
- Failed resize35: `goal-recovery-resize-a1/final-evidence.json` preserves three
  source revisions/four standard options,0exact/420misses. Owner additional module
  variants: `owner-resize-options-a1/final-evidence.json`,0exact/630misses. No bounds
  changed, acceptance manifests invented or source credit; no jobs remain.
- Approved A3private integrator IO cache remains unchanged. Before/candidate/control/
  adoption in `build/integrator-io-a3/`; independent review in
  `goal-coverage-a3/integrator-cache-review.json`. No source credit; every row's
  expected object hash still checked against the parsed immutable snapshot.

Temporary global/class/API/type/ABI, alias and helper/library identities remain
qualified. Exact bytes preserve target operations/order, not unrestricted portable
source semantics. No native/SDL/gameplay, YR or pristine-authenticity claim.
Tracked V4 acceptance tools and native code/proofs remain unchanged.

## Next ready work and live-state check

Source worker `goal_recovery_calls` finished/froze both A4deliveries and reports
no active compiler processes. Coverage worker `goal_coverage` finished source/
artifact/ledger checks and final prose under `goal-coverage-a4/`. Both assignments
are complete; no worker recovery command is intended to remain running. Verify
actual agent/session state before reuse; do not restart genuinely live jobs based
on an expired observation. No persistent supervisor/automation exists.

1. Re-filter `goal-coverage-a4/recurring-shapes.jsonl` (4503-baseline ranking)
   against final5235accepted extents. Next substantial hypotheses:245chained FP
   wrappers/~9800bodybytes and244affine integer-FP wrappers/~9516bodybytes. Check
   actual x87/helper/intrinsic ABI and constants before ordinary C++ generation;
   do not model register-helper calls as arbitrary stack-cdecl calls.
2. Continue bounded hard misses/module variations only where evidence justifies
   a reusable form. A2's41FP, A3's7loops and A4's37new misses remain scaffolded;
   failed resize35 is not an exception. No boundary trimming or masks.
3. Continue classification alongside source recovery, not a whole-program audit
   prerequisite. A3's bounded explicit-reference corpus has7630relocations,
   2923alltargets/2487memorytargets/2421scalar-declaredglobals; this is not complete
   object/API/alias evidence. Do not merge shared declarations or exclude libraries
   based solely on access widths, symbol names or successful decompilation.
4. Independently review new manifests, freshly compile changed source populations,
   compose with unchanged accepted state and compare every packaged byte. Preserve
   population ownership:never compile union manifests as one candidate population.
   Overlay ledger; keep prior evidence/failures/scripts and record actual costs.

Exact reproduction commands are in A1–A4notes. Local reproduction and independent
review remain distinct. Native arm64/SDL acceptance is later, not a recovery-batch
gate. No downloads, Windows actions/messages/transfers, global tools/licenses/system
changes, publication or other chat lifecycle changes by routine continuation.
Do not mark the sustained goal complete at a batch or original-byte reassembly.

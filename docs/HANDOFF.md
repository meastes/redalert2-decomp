# Active handoff — original-target decompilation

The user activated the sustained recovery goal after preparation commit `73b48f5`.
Batches A1–A3 advance it; **the full goal remains active and incomplete**.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Owner and accepted state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns original-target build,
shared declarations/symbols, acceptance, integration and canonical status. Up to
two medium recovery workers use isolated private outputs/frozen shared inputs;
the owner also uses medium. Native work remains preserved at `3b46136`; no other
chat's goal was changed or formal release claimed. Check concurrent writes.

Latest [A3](ORIGINAL_TARGET_BATCH_20261020_A3.md): **4,503 nonoverlapping matched
source regions / 122,668 C++ body bytes / 41,960 frozen NOP padding bytes**.
A3 adds458 word-search/equality loop regions /23,063bodybytes after
[A2](ORIGINAL_TARGET_BATCH_20261020_A2.md)'s global FP/math conversion batch and
[A1](ORIGINAL_TARGET_BATCH_20261020_A1.md)'s wrappers/constructors/cleanup.

Every packaged output byte matches the supplied **4,485,392-byte** target, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output is structurally different; original headers/padding/overlay
packaging remains explicit. Most code is still original scaffold:3,605,177logical
`.text` bytes, not all classified as instructions. Counts are source intervals,
not confirmed original functions or a whole-game completion percentage.

## Current immutable evidence

Private root: `private/original-target-20261020/`.

- Final manifest: `build/goal-a3-fresh-composed/accepted.json`, SHA256
  `7406931e584414fcda2ceef115f06881b92e6d9416232cea66c70d3b12d293b7`.
- Final complete build: `build/goal-a3-fresh-composed/composition-receipt.json`,
  37.328s. Unchanged A2 plus newly source-reproduced search/equality objects;
  unchanged A1/A2 matrices were not rerun. Private driver identities/snapshots
  supplement the normal tracked V4 acceptance-tool snapshot without changing receipts.
- Loop source reproductions: `build/rebuild-1792514171829168000/` (304regions,
  21.730s), `build/rebuild-1792514213156125000/` (154regions,14.498s).
- Frozen delivery: `goal-recovery-loops-a1/final-evidence.json`, SHA256
  `0e4602ea3c7584d22eb728167670422dcad263b527928f1534e9e526f9ef0a24`.
 465 distinct candidates;458 exact;7 extent-size misses retained unchanged.
- Author-independent source/layout and actual fresh-object/full-file review:
  `goal-coverage-a3/REVIEW_A3_FINAL.md`, with independent component audits,
  fresh mappings and `independent-a3-output-check.json`. No independent compiler
  rerun claimed; owner source reproduction remains distinct.
- Ledger: `goal-coverage-a3/final-source-ledger-a3/`,72,397nonoverlapping rows
  over all4,485,392file bytes; partition SHA256
  `ced51ce68e3263ade784d0b63eb8e457340c0b98c837ab9f0ad464ca1d6b6796`.
  All8,245archive-identity bytes still scaffold; no source credit/library exception.
 16instruction/data conflict and9undecodedbody bytes remain explicit.
- `goal-coverage-a3/` records shared reference/type and remaining shape hypotheses.
 7,630accepted relocation uses /2,923boundtargets are not whole-program symbols;
 2,487absolute-memory and2,421scalar-declared views are overlapping subsets.
  Explicit access widths/zero bounded-span overlaps do not establish alias freedom.
- Bounded private integrator IO change independently reviewed/adopted: same object
  snapshot supplies parser+hash; every row's expectedhash still checked. Preserved
  before/candidate/control/adoption: `build/integrator-io-a3/`; independent review:
  `goal-coverage-a3/integrator-cache-review.json`. Candidate4.985s/control6.937s,
  identical actual artifacts, later-row wronghash rejects. No source credit.

Temporary class/global/API/type/ABI identities and library origin remain qualified.
Exact target bytes preserve operations/order, not portable semantics. No native
port/gameplay, YR or pristine-authenticity claim. Tracked V4 acceptance tools and
existing native source/proofs are unchanged.

## Live work and next ready work

The two medium lanes continue. At this checkpoint source worker
`goal_recovery_calls` owns new `goal-recovery-resize-a1/`, investigating35
resize/copy-loop hypotheses after freezing A3. Its first canonical population
matchedzero; a bounded source/control-flow/type revision is in progress. Do not
restart a live compiler/proof because an observation expires. The coverage worker
`goal_coverage` owns `goal-coverage-a3/` classification/reviews/ledger. Check actual
agent/process status before reuse. No persistent supervisor/automation exists.

1. Finish bounded resize/copy transformations and strict full-extent/call/layout
   comparisons. Do not expand A3's frozen delivery; use a separate next batch.
   Hard misses remain scaffold, with original bound and option uncertainty explicit.
2. Use refreshed recurring-shape ranking against accepted extents to select another
   substantial source population; inventory/classification runs alongside recovery,
   not as a whole-program prerequisite. No new giant Ghidra pass is needed now.
3. Refine shared reference/global/class/API/library classification. No blanket
   library exceptions or shared declaration rewrite from access-width evidence.
   A2's41FP misses and A3's7loop misses remain unrepaired extent mismatches.
4. Review new source/object manifests with V4, recompile changed populations as
   appropriate, compose with unchanged accepted state and compare every file byte.
   Overlay category ledger; preserve previous artifacts/scripts/failures. Record
   actual generation/queue/compile/compare/link/repair costs and unavailable costs.

Use true population ownership: never compile a union manifest as one population.
Exact commands are in A1/A2/A3 notes. Local reproduction and independent review
are distinct. Native owner/arm64/SDL acceptance is later, not a source-batch gate.
No downloads, Windows actions/messages/transfers, global tools/licenses/system
changes, publication or other chat lifecycle changes are authorized by continuation.
Do not mark the sustained goal complete at a batch or original-byte reassembly.

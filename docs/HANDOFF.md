# Active handoff — original-target decompilation

The user activated this sustained goal after preparation commit `73b48f5`.
Batches A1–A8 advance it; **the full goal remains active and incomplete**.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Ownership and accepted state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns build, shared declarations/
symbols, acceptance/integration and canonical status. Use up to two medium recovery
workers in isolated private outputs/frozen inputs; owner also medium. Native work
remains at `3b46136`. No other chat's goal changed or formal release claimed.
Verify concurrent writes and actual live worker/process state before reuse.

Latest [A8](ORIGINAL_TARGET_BATCH_20261020_A8.md): **6,661 nonoverlapping matched
source intervals / 204,282 C++ body bytes / 56,687 frozen NOP padding bytes**.
A8 adds 19 initializer-like and 34 virtual-call loop intervals / 5,724 body bytes.
Earlier A1–A7 notes preserve evidence/refusals/costs. Packaged output matches all
**4,485,392 supplied bytes**, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output differs; original headers/padding/overlay packaging is explicit.
**3,508,836 logical `.text` bytes remain original scaffold**, not all classified
as code. Counts are intervals, not original functions or whole-game percentages.
Most source recovery and substantial classification remain.

## Current immutable evidence

Private root: `private/original-target-20261020/`.

- Final manifest: `build/goal-a8-fresh-composed/accepted.json`, SHA256
  `dcb47799cdcf47184f9b0fc74514002f28af5ec7b5b70e103ea5d519e8b6b5bb`.
  Composition 37.611s; unchanged A7 plus two freshly recompiled populations.
- Owner fresh source/full-reference reproductions:
  `build/rebuild-1792517734054142000/` (initializer19, 13.988s) and
  `build/rebuild-1792517940638265000/` (virtual34, 13.299s).
- Worker final evidence: `goal-recovery-constructor19-a8/final-evidence.json`
  and `goal-recovery-virtual34-a8/final-evidence.json`; hashes in A8 note.
- Independent actual source/ABI/order, strict extent, fresh COFF mapping, union
  and final artifact review: `goal-coverage-a8/REVIEW_A8_FINAL.md`,
  `HANDOFF_A8_FINAL.md` and JSON reports. All 6,661 actual sections/bindings,
  four linked logical payloads, 3,127,748 zero-tail bytes and complete packaged
  bytes pass. Reviewer did not execute compiler/linker; owner did.
- Ledger: `goal-coverage-a8/final-source-ledger-a8/partition.jsonl`, SHA256
  `943c1ed5357db83db189fb248f3ef6f62650adf0b4599d904d2cc2b95925b03e`:
  72,410 ranges cover every file byte. Existing 8,245 archive-identity bytes remain
  scaffold, zero source credit/library exceptions. Sixteen instruction/data-conflict
  and nine body-without-instruction bytes remain unresolved. Prior virtual evidence,
  categories/provenance and A5 helper identity sidecar stay intact.
- Constructor50 original freeze: `goal-coverage-a7/targeted-constructor-gap-v1/`,
  gap SHA256 `c99254a32c074ff700a3f884f6cadc91ae6c5621ff8f97d03bd45f9fdb116516`;
  owner audit `owner-original-constructor-audit-a8/`. Accepted31 A7 + new19 A8;
  two unsupported endpoints stay refused. Function rows/source unchanged; only
  original-only gap partition new. Actual58f2d0 shift3, other18 shift2 in A8.
- Loops preserve items-base read, local-zero store, indexed-element read, all four
  signed-negative checks and count/items/interface reloads. Initial source0/136
  failed; one source-order refinement matches34. Old attempt/audit failures stay
  frozen. Import identity is PE ole32!OleSaveToStream; indirect callees/COM/types
  remain unproved. No added cleanup or semantic callee implementation credit.
- `owner-library-pow-a8/full-pow-identity.json` and independent
  `goal-coverage-a8/independent-pow-identity-review.json`: complete541-byte text
  plus12-byte data identity to legitimate VC6 LIBC pow.obj after23 consistent
  original decoded relocation bindings. Includes prior25 wrapper (516 additional
  text identity only), zero source credit/exception/ledger change/build substitution.
  External symbol meanings remain hypotheses. First assertion failure preserved.

Tracked COFF reader stays A5 indexed SHA256
`71a08ef7b773681db733dfae265d763056435a10012d01c735bcc04a812228e8`;
V4 verifier/composer unchanged. A5's 12 synthetic tests and old/new selector review
remain valid for unchanged code. Approved A3 private integrator read/hash cache
stays unchanged. A6's candidate indexed-reader substitution produced identical
artifacts but no measured saving (16.652s candidate / 15.564s control), so was not
adopted: `build/integrator-index-a6/final-evidence.json`. No optimization source
credit. Native code/proofs remain unchanged.

## Live state and next ready work

A8 is committed as `5e25242`. A9 is active: `goal_recovery_calls` owns append24
then lookup3 private source populations; `goal_coverage` now also recovers source,
registry21 under `goal-recovery-registry21-a9/`. Owner independently reviews that
source, with peer review available. Review/ledger duties rotate when needed.
Verify actual agents/command handles before reuse; never restart a live command
due to observation expiry. No supervisor/automation exists. User-approved throughput
adjustments are in the process note: prioritize body-byte yield/larger control flow,
combine small families, cap four completed pending components overall/two per
worker and avoid build micro-optimization without a material measured bottleneck.

1. Active second source family: baseline21 shape
   `194bf329aeaad61d2249a74acb489041239638252a7c7bcb341396e1728691f2`,
   e.g41c250 /131 bytes: guarded name-list lookup with live count/backing reloads,
   supplied comparison/allocator/constructor calls. Source worker must inspect
   actual original operands/calls/ABI/extents before templates; owner reviews.
   Rank next work by likely accepted body bytes per elapsed effort, not count.
2. Original proposals: `goal-coverage-a8/NEXT_ALGORITHM_PROPOSAL.md`,
   `next-algorithm-original-evidence.jsonl`, SHA256
   `7531bd109a887c814d5fd29b7045d63a9160c8514b0793040f4fcfdbafa1b09c`.
   Append26 / 2,080 body, lookup18 / 3,672 body are baseline hypotheses. Strong
   verified entry refs absent for append61b640/6684f0 and15 lookups; preserve this
   discovery caveat, prioritize24 supported append and three supported lookup
   entries or establish further original evidence before remaining eligibility.
3. Append must increment count before dereferencing caller's value pointer,
   preserve signed gates/wrapped capacity+growth, thiscall-compatible growth
   slot8 with two stackargs, and reload items/count after call. Lookup preserves
   cached record/sort/flag ordering, signed midpoint and five-word fallback call.
   Owner helper-return evidence: `owner-next-helpers-a8/return-evidence.json`;
   nonnull fallback may throw/SEH. No std::vector/sort substitution/API assumptions.
4. Preserve A8 two constructor refusals, A7 five destructor refusals, A6 thirteen
   cleanup refusals/four copy misses; A2 41 FP, A3 seven loops, A4 37 and A5 18
   misses. Resize35 remains zero accepted across recorded revisions/options.
   Do not repeat unchanged recipes. Unknown computed refs remain uncertainty.
5. Improve classifications/signatures/types/ABI alongside broad source recovery.
   No compiler-derived bounds, masks, prefixes or hidden library/assembly buckets.
   Freshly compile changed populations, compose with unchanged accepted state,
   verify every byte and overlay ledger. Preserve actual component ownership;
   never compile a union as one candidate population. Record real costs.

Commands are in A1–A8 notes. Local reproduction and independent review stay
separate. Native arm64/SDL acceptance is later. Routine continuation authorizes no
downloads, Windows actions/messages/transfers, global system/tool/license changes,
publication or other chat lifecycle changes. Do not mark the goal complete at a
batch, an empty queue or original-byte reassembly.

Original follow-up evidence: `goal-coverage-a9/investigate_missing_refs.py` stopped
on an EXTERNAL symbol address before output; no acceptance changed. Seeded call
from664998 to append6684f0 is actual original corroboration, but active append24
inputs remain frozen. Larger original factory hypotheses ending at allocator calls
are truncated by wrong seeded non-return metadata; no full factory source from
those bodies is eligible until independently versioned original CFG/body/gap
repair and author-independent review. Complete seeded refcount73 family is a
possible later sweep, not a higher priority than larger useful algorithms.

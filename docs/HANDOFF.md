# Active handoff — original-target decompilation

The user activated this sustained goal after preparation commit `73b48f5`.
Batches A1–A6 advance it; **the full goal remains active and incomplete**.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Ownership and accepted state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns build, shared declarations/
symbols, acceptance/integration and canonical status. Use up to two medium recovery
workers in isolated private outputs/frozen inputs; owner also medium. Native work
remains at `3b46136`. No other chat's goal changed or formal release claimed.
Verify concurrent writes and actual live worker/process state before reuse.

Latest [A6](ORIGINAL_TARGET_BATCH_20261020_A6.md): **6,522 nonoverlapping matched
source intervals / 192,249 C++ body bytes / 55,968 frozen NOP padding bytes**.
A6 adds 349 cleanup methods and 232 copy/request wrappers / 21,845 body bytes.
[A5](ORIGINAL_TARGET_BATCH_20261020_A5.md),
[A4](ORIGINAL_TARGET_BATCH_20261020_A4.md),
[A3](ORIGINAL_TARGET_BATCH_20261020_A3.md),
[A2](ORIGINAL_TARGET_BATCH_20261020_A2.md) and
[A1](ORIGINAL_TARGET_BATCH_20261020_A1.md) retain their exact evidence and costs.

Packaged output matches all **4,485,392 supplied bytes**, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output differs; original headers/padding/overlay packaging is explicit.
**3,521,588 logical `.text` bytes remain original scaffold**, not all classified
as code. Counts are intervals, not confirmed original functions or whole-game
percentages. Most source recovery and substantial classification remain.

## Current immutable evidence

Private root: `private/original-target-20261020/`.

- Final manifest: `build/goal-a6-fresh-composed/accepted.json`, SHA256
  `9de6b6ec976b15ea2b0293a30305647b792964b92fa7feaba0ca8bbd6adee6d4`.
- Complete build: `build/goal-a6-fresh-composed/composition-receipt.json`, 37.250s.
  Unchanged A5 plus both newly source-reproduced A6 populations; no old two-overlap
  cleanup manifest. Earlier unchanged matrices were not rerun. Private driver
  identities supplement the normal tracked acceptance-tool snapshot.
- Owner fresh source/full-reference reproductions:
  `build/rebuild-1792516204721123000/` (232 requests, 15.156s),
  `build/rebuild-1792516515154421000/` (349 refined cleanup, 15.626s).
- Refined cleanup: `goal-recovery-cleanup-refined-a6/final-evidence.json`, SHA256
  `a06f5329157c75ddc63c4c0faa8989b04a1d331eaade92581aa352267c477160`.
  349 approved candidates / 14,133 body / 2,619 padding; all matched. Actual C++
  source bytes and original function rows remain identical to the initial templates.
- Requests: `goal-recovery-requests-a6/final-evidence.json`, SHA256
  `6521df51b64511b5dfae89943e15510001c13cd6770111604a72bee7e70a5ac2`.
  236 attempted / 232 exact / 7,712 body / 2,007 padding; four copy size misses.
  Keep 72 copies' alias-sensitive read/store order and 160 calls' explicit ECX/EDX
  plus two stack arguments. No constructor/COM/API or callee implementation claim.
- Independent actual source/order/width/ABI, fresh COFF mapping, exact union and
  full artifact acceptance: `goal-coverage-a6/REVIEW_A6_FINAL.md`,
  `HANDOFF_A6_FINAL.md`, `independent-a6-component-union.json` and
  `independent-a6-output-check.json`. All 6,522 transferred sections/bindings,
  four linked payloads, 3,127,748 zero-tail bytes and packaged bytes checked.
  Reviewer did not rerun compiler/linker; owner did.
- Ledger: `goal-coverage-a6/final-source-ledger-a6/partition.jsonl`, SHA256
  `6274f4c46fa0d6282eff40c36bad26f57baa5dc4140c6af8b80005fed45bd6f0`:
  72,405 ranges cover all file bytes. Existing 8,245 archive-identity bytes remain
  scaffold, zero source credit/library exceptions. Sixteen instruction/data-conflict
  and nine body-without-instruction bytes remain unresolved. Old categories/virtual
  evidence and A5's separate 25-byte helper-identity sidecar remain intact.

## Original cleanup-boundary audit

Initial `goal-recovery-cleanup-a6/` used 362 baseline hypotheses: two local full
matches and 360 size failures. The seeded pass's release wrapper `0x781d3b` had an
incorrect global non-return annotation, contradicted by the same original wrapper's
return and a reachable return witness in helper `0x7825e8`. That explains six omitted
post-call bytes. No release/free/library semantics or helper source was recovered.

Coverage independently froze `goal-coverage-a6/targeted-cleanup-gap-v1/` using
original CFG/bytes, bounded NOP prefixes, independently referenced following entries,
frozen function/symbol/data/flow/literal exclusions and every unaligned raw 32-bit
pointer-word candidate. No compiler/source/object/section-length/alignment input.
Functions remain byte-identical baseline SHA256
`82d76aac864d26e1a63b17341b43281aa316ce10c95f0d35474ebdba4d64c791`;
new gap SHA256 `742ab82f9b9ce8a13fc404202f8f7820d64cb119d6caa482295bcde0783867b6`.
349 supported regions include two old supported gaps and 347 new splits. Thirteen
remain refused: eight lack verified next-entry references, five have potential
pointer-word interior conflicts. All 1,383,530 gap bytes remain accounted for;
7,559 rows partitioned into 7,906. Unknown suffixes stay unknown. No seeded bodies/
gaps were spliced together and no original body was extended or trimmed.

Freeze receipt: `goal-coverage-a6/cleanup-gap-freeze-receipt.json`; independent
owner audit: `owner-original-gap-audit-a6/{audit.py,receipt.json,endpoints.json}`
and `source-membership-check.json`. Owner rechecked every supported original CFG,
endpoint/ref/raw-pointer exclusion and whole-gap partition (0.929s), then actual
source-byte/function-row identity and exact supported-set membership. Source worker
filtered all 13 refusals before new generation. Old 362-attempt evidence is frozen;
the new 349 component supersedes its two overlaps, with no double credit.

These are bounded static original-padding hypotheses, not original linker metadata
or complete original function certification. Unknown computed references remain
uncertain. Do not generalize the refined partition or silently repair other bounds;
new regions require their own original evidence and separately frozen inputs.

## Other boundaries and unchanged tools

A5 proves a 25-byte `__CIpow` wrapper identity at `0x7821b0`, not the full power
implementation/library exception. Original conversion helper `0x77f110` is not
stock VC98 `__ftol`: it conditionally loads `0x0e7f` at `0x7d8964` (truncation/
53-bit precision) without restoring it. Bind actual targets and preserve x87 order;
do not infer portable cast/FP-state equivalence. Math `0x4ba410` stays opaque.
Global/class/API/type/ABI/alias/lifetime/library identities remain qualified.
Opaque reference declarations recover no helper/data implementation. No native/
SDL/gameplay, pristine authenticity or YR claim follows.

Tracked COFF reader stays A5 indexed SHA256
`71a08ef7b773681db733dfae265d763056435a10012d01c735bcc04a812228e8`;
V4 verifier/composer unchanged. A5's 12 synthetic tests and old/new selector review
remain valid for unchanged code. Approved A3 private integrator read/hash cache
stays unchanged. A6's candidate indexed-reader substitution produced identical
artifacts but no measured saving (16.652s candidate / 15.564s control), so was not
adopted: `build/integrator-index-a6/final-evidence.json`. No optimization source
credit. Native code/proofs remain unchanged.

## Live state and next ready work

Both medium workers finished their frozen A6 assignments and report no active jobs.
Verify actual agents/command handles before reuse; never restart a genuinely live
command because an observation expires. No persistent supervisor/automation exists.

1. Current ranking: `owner-rank-a6/remaining-shapes-after-a6.jsonl`, SHA256
   `55d47f070ea1a99b6e705659bf641e0a1e7e3ae6b4a87bf5392598417b92e2c7`:
   197 groups filtered against 6,522 extents in 0.611s. Next substantial hypotheses
   include remaining 60 owned-buffer destructor variants / 4,380 body bytes
   (inspect A1 attempts and original tail/call evidence), 34 larger virtual-call
   loop routines / 4,318, and 52 constructor-like routines / 3,848. Baseline/seeded
   populations remain separate; sums are not additive source denominators. Inspect
   actual CFG/ABI/field/alias/reference evidence before ordinary C++ generation.
2. Preserve 13 A6 original-gap refusals and four copy size misses. A2's 41 FP,
   A3's seven loops, A4's 37 and A5's 18 misses stay explicit. Resize35 remains
   zero accepted across three source revisions/four standard and six owner option
   variants; keep original failed evidence, not a default retry assignment.
3. Improve classifications/signatures/types/ABI alongside broad source recovery,
   not as a whole-program prerequisite. Incomplete/shared-tail bodies and known
   non-return metadata contradictions require targeted original evidence; no
   compiler-derived bounds, masks, prefix acceptance or hidden library/asm buckets.
4. Review new manifests, freshly compile changed populations, compose with unchanged
   accepted state and compare every byte. Keep true population ownership; never
   compile a union as one candidate population. Overlay ledger; preserve earlier
   source/scripts/failures and record measured/unavailable costs.

Exact commands are in A1–A6 notes. Local reproduction and independent review stay
separate. Native arm64/SDL acceptance is later, not a source-batch gate. Routine
continuation authorizes no downloads, Windows actions/messages/transfers, global
system/tool/license changes, publication or other chat lifecycle changes. Do not
mark this goal complete at a batch, an empty queue or original-byte reassembly.

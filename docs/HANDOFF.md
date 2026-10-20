# Active handoff — original-target decompilation

The user activated this sustained goal after preparation commit `73b48f5`.
Batches A1–A9 advance it; **the full goal remains active and incomplete**.
Read [status](STATUS.md), [process/completion](ORIGINAL_TARGET_PROCESS.md),
[architecture](ARCHITECTURE.md), [evidence](RECOVERY.md), and
[build setup](ORIGINAL_TARGET_BUILD.md).

## Ownership and current accepted state

This chat (`01a1594a-44a8-7b41-ae16-ebf829044e71`) owns build, shared declarations,
acceptance/integration and canonical state. Use up to two medium source/review
workers in isolated private outputs/frozen inputs; owner also medium. Both workers
may recover source, rotating author-independent review through owner/peer. Native
work remains at `3b46136`. No other chat's goal changed/formal release claimed.

Latest [A9](ORIGINAL_TARGET_BATCH_20261020_A9.md): **6,705 nonoverlapping matched
source intervals /208,822 C++ body bytes /56,947 frozen NOP padding bytes**.
Adds24 append and20 live registry lookup/allocation intervals /4,540 body bytes.
Packaged all **4,485,392 supplied bytes** match SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Raw linker output differs; retained original headers/padding/overlay are explicit.
**3,504,036 logical `.text` bytes remain original scaffold**, not all code.
Intervals are not certified original functions or whole-game percentages. Most
source recovery and substantial classification/types/ABI work remain.

## Immutable evidence

Private root: `private/original-target-20261020/`.

- Final manifest: `build/goal-a9-fresh-composed/accepted.json`, SHA256
  `fb1066b858c2e00b64ee88631cad6d1ef04f3a8a7e8ec34e23236e82c2ac30b6`.
  Exact four-component union, composition38.584s; unchanged A8 plus fresh24/5/15.
- Parent fresh source/full-reference runs:
  `build/rebuild-1792518321077809000/` (append24,13.741s),
  `build/rebuild-1792518462795685000/` (registry5 from21-source attempt,13.764s),
  `build/rebuild-1792518645773993000/` (refined15,13.084s).
- Accepted source bodies independently reviewed by owner:
  `owner-review-a9/{append24-source-review.json,registry21-source-review.json}`,
  V4 provenance checks and refined15 source/body identity+membership receipt.
- Original registry gap freeze: `owner-original-registry-gap-a9/`; baseline
  functions unchanged; gapSHA
  `0f8a82bfa5e2e54019d4f8b45d9f5ceb890fdacadc4588ae674ba3627d879abb`.
  Other-worker independent original review:
  `goal-recovery-append24-a9/peer-registry-gap-review/receipt.json`, SHA256
  `240e04a273bff5bfbe3fffb8f8e8ffb0152989046578494933a9fec97653e830`.
  Twenty ready incl initial5,15 original splits,131-byte bodies unchanged,
 13 NOP each;41def0 remains refused. Unknown suffixes/computed refs stay uncertain.
- Final mappings/union/actual artifacts/ledger inspected in
  `goal-coverage-a9/REVIEW_A9_FINAL.md`, `HANDOFF_A9_FINAL.md` and JSON reports.
  All6,705 transferred sections/bindings, four linked payloads,3,127,748 zero-tail
  bytes and packaged file pass. Registry source author performed artifact/ledger
  checks; independent source review owner, original-gap owner+other-worker review
  are separate roles. Reviewer did not rerun compiler/linker; owner did.
- Ledger: `goal-coverage-a9/final-source-ledger-a9/partition.jsonl`, SHA256
  `dc068ca158bc71968dccdbf3bb1fec222e5e54036794f0b014d4e362922c08f8`:
  72,419 ranges cover every file byte. Existing8,245 archive-identity bytes remain
  scaffold, zero source credit/library exceptions;16 instruction/data-conflict
  and9 body-without-instruction bytes unresolved. Prior virtual/category evidence,
  A5 helper sidecar and A8 pow541text/12data classification-only sidecar remain.
- Failed lookup3: `goal-recovery-lookup3-a9/final-evidence.json`, SHA256
  `f79f076e197880178a1472451340b0ea4914b862cd462e416ab7d0f8c6b19b7f`.
  Two source attempts/24 variants/zero accepted, no more tuning; full208 size but
 57 differing best bytes. Initial registry16 misses preserved before new proof.
- `build/goal-a9-fresh-composed/checkpoint-cost-scope.json`:603.675s first source
  generation-completion UTC to composition receiptmtime UTC,4,540 body bytes.
  Includes concurrent development/reviews/repair/wait/integration; excludes earlier
  prep/final artifact review/docs. No whole-turn/compiler/token-efficiency claim.

Tracked COFF reader stays A5 indexed SHA256
`71a08ef7b773681db733dfae265d763056435a10012d01c735bcc04a812228e8`;
V4 verifier/composer unchanged. A5's 12 synthetic tests and old/new selector review
remain valid for unchanged code. Approved A3 private integrator read/hash cache
stays unchanged. A6's candidate indexed-reader substitution produced identical
artifacts but no measured saving (16.652s candidate / 15.564s control), so was not
adopted: `build/integrator-index-a6/final-evidence.json`. No optimization source
credit. Native code/proofs remain unchanged.

## Live state and next ready work

Both medium workers completed A9 and report no active jobs. Verify actual agents/
command handles; do not restart live commands due to observation expiry. No
supervisor/automation exists. User throughput adjustments in the process note:
prioritize likely accepted body bytes per elapsed effort, larger/less repetitive
source models alongside useful sweeps, rotating independent review, combine small
families and cap four completed pending components overall/two per worker.
Do not micro-optimize builds without a measured material bottleneck.

1. Larger scoped original opportunities: `owner-large-opportunities-a9/`.
   Frozen baseline200–1600-byte candidates, no FP/SEH in screen, bounded calls/
   branches;226 hypotheses, not acceptance or a source-completion denominator.
   Initial nonleaf field/call models:498a50(281),732ea0(548),4c2930(816).
   Inspect actual original CFG/ABI/refs/extents and old miss evidence, then ordinary
   C++ for ordered mixed-width stores plus real base/embedded initializer calls.
   Temporary names/types remain qualified; declared children earn no body credit.
   Learn reusable transforms and sweep related larger routines; keep repair bounded.
2. Missing-ref investigation `goal-coverage-a9/investigate_missing_refs.py` remains
   unfinished after EXTERNAL-address failure; seeded664998->6684f0 call is a verified
   lead only. Existing append61b640/6684f0 and15 lookup hypotheses remain held;
   do not fabricate refs or promote incomplete discovery into automatic eligibility.
3. Seeded factory72 bodies ending at allocator782017 are truncated by incorrect
   non-return metadata; no full source until independently versioned original
   CFG/body/gap repair and independent review. Complete refcount73 is a possible
   later sweep, lower priority than larger productive models. No source there yet.
4. Preserve registry41def0 refusal, A8 two constructor refusals, A7 five destructor
   refusals, A6 thirteen cleanup/four copy misses, A2 41 FP, A3 seven loops,
   A4 37 and A5 18 misses. Resize35 remains zero accepted across recorded recipes.
   No masks, prefix/tail acceptance, compiler-derived bounds or hidden exceptions.
5. Freshly compile changed populations, combine with unchanged accepted state and
   check every file byte. Preserve actual population ownership; never compile a
   union as one source population. Overlay ledger, retain failures and real costs.

Commands in A1–A9 notes. Native arm64/SDL adaptation is later. Routine continuation
allows no downloads, Windows actions/messages/transfers, global system/tool/license
changes, publication or other chat lifecycle changes. Do not mark the goal complete
at a batch, empty queue or original-byte reassembly.

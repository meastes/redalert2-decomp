# Original-target status

As of 2026-10-20: the user activated the sustained original-target recovery goal.
Batch A1 is accepted; the goal remains active. Full decompilation and the later
native port remain incomplete. This is the canonical concise recovery status; implementation
owners update it with accepted evidence, not every speculative inventory change.

| Scope | Verified starting point |
| --- | --- |
| Exact supplied input/output | 4,485,392 bytes; SHA256 `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f` |
| Accepted nonoverlapping source regions | 2,399; not independently verified original functions |
| C++-compiled matched body bytes | 55,509 |
| Separate frozen NOP padding | 18,428 bytes |
| Remaining original `.text` scaffold | 3,695,868 bytes; not all classified as code |
| Other original material | Data/resources; PE headers, file padding, overlay; implicit zero tail |
| Final source rebuild | Fresh eight-population compile/compare/link/package passed; 149.025 seconds |
| Library/game code split | Partial: 8,245 exact archive-section identity bytes; no blanket exclusion/source credit |
| Native phase | Preserved at `3b46136`; adaptation deferred |

[Batch A1](ORIGINAL_TARGET_BATCH_20261020_A1.md) identifies the latest accepted
manifest, fresh-source command, costs and independent review. The full-file ledger
accounts for every file byte while preserving unresolved categories.
[Build setup](ORIGINAL_TARGET_BUILD.md) retains the initial baseline and tools. [Handoff](HANDOFF.md) defines next work;
[process](ORIGINAL_TARGET_PROCESS.md) defines the completion boundary.

Inventory is not a source-completion denominator. Baseline Ghidra found 8,077
function hypotheses; the separately frozen seeded pass found 16,331, changed
2,257 earlier bodies and removed 550 earlier entries. It retains 2,764
noncontiguous bodies, 993,622 executable bytes outside bodies, nine body bytes
without instruction coverage and six failed C exports. Successful decompilation
does not verify a function, ABI, source match or gameplay behavior.

Future status updates must account separately for C/C++ body bytes, compiler
padding, original machine-code scaffold, justified original handwritten assembly,
identified library components, data/PE metadata and unresolved ranges. Preserve
exact input/tool/manifest identities and prior accepted receipts. A batch can be
accepted without completing the phase; do not call original-byte reassembly
source recovery or use a shrinking guessed function list to claim completion.

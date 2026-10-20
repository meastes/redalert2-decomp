# Original-target status

As of 2026-10-20: the original-target process is prepared; this documentation
update does not activate a goal. Full decompilation and the later native port
remain incomplete. This is the canonical concise recovery status; implementation
owners update it with accepted evidence, not every speculative inventory change.

| Scope | Verified starting point |
| --- | --- |
| Exact supplied input/output | 4,485,392 bytes; SHA256 `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f` |
| Accepted nonoverlapping source regions | 1,815; not independently verified original functions |
| C++-compiled matched body bytes | 23,970 |
| Separate frozen NOP padding | 14,594 bytes |
| Remaining original `.text` scaffold | 3,731,241 bytes; not all classified as code |
| Other original material | Data/resources; PE headers, file padding, overlay; implicit zero tail |
| Final source rebuild | Complete compile/compare/link/package passed; 73.545 seconds |
| Library/game code split | Unclassified; no whole-game percentage |
| Native phase | Preserved at `3b46136`; adaptation deferred |

[Build evidence](ORIGINAL_TARGET_BUILD.md) identifies the immutable union manifest,
component batches, receipts and command. [Handoff](HANDOFF.md) defines next work;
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

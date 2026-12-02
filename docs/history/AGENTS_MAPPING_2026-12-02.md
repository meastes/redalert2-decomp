# AGENTS.md restructure: mapping (2026-12-02)

Authority: the user, 2026-12-02 (via the review session): "Yes, let's rewrite git history and restructure
AGENTS.MD." Rules unchanged: paragraphs were moved, not reworded. Lane O279; quality review item 27.

Old line numbers refer to AGENTS.md at commit bf3345f96b. "Appendix" is
[AGENTS_SUPERSEDED.md](AGENTS_SUPERSEDED.md). A mechanical check (every sentence of the old file, whitespace
normalised, found in the new AGENTS.md or the appendix) passes except for the one touched sentence in each of rows
24 and 31 below and the old headings.

## New outline

1. Purpose
2. Constraints in force: Fixed constraints; Exceptions (index table E1-E11, then the full text of each)
3. Current phase (code matching complete, data as source, clean-up, native ports)
4. Ownership and decision policy: Ownership and workers; Decision policy; Controls
5. Status format
6. How to work; Readable source

## Mapping

| # | Old place (lines) | Rule or paragraph | New place | Changed? |
|---|---|---|---|---|
| 1 | Intro (3-5) | Purpose: reproduce the exact executable; exact output is the test | 1. Purpose | moved |
| 2 | Intro (7-12) | Reading list (HANDOFF, STATUS, PROCESS, BUILD, ARCHITECTURE, RECOVERY, VC6 notes, REFERENCES, history/) | 1. Purpose | moved |
| 3 | Fixed constraints, Target (16-18) | Size, SHA256, hash before using addresses, base RA2 only | 2. Fixed constraints, Target | moved; pointer "(The native Yuri's Revenge port: section 3.)" added |
| 4 | Fixed constraints, Target (18-25) | User decision 2026-11-15: native YR port, separate target, no credit, never edits `src/`; ports live in redalert2-modern, `yr/` pinned copies | 3. Current phase, Native ports | moved |
| 5 | Exact means exact (26-29) | Acceptance only on the complete independently bounded body | 2. Fixed constraints | moved |
| 6 | No fake source (30-32) | No instruction arrays or original inline asm; ledger categories | 2. Fixed constraints | moved; pointer sentence "The exceptions follow this list (table and full text)." added |
| 7 | No fake source (32-36) | Exception 2026-11-07: evidenced inline assembly | 2. Exceptions, table E1 and text E1 | moved |
| 8 | No fake source (36-40) | Exception 2026-11-24: revised, binary-derived lines | 2. Exceptions, E2 | moved |
| 9 | No fake source (40-50) | Exception 2026-11-24: flagged variation forms (four kinds; still refused; replacement by reference text) | 2. Exceptions, E3 | moved |
| 10 | No fake source (50-58) | Exception 2026-11-27: `[count-anchor]` | 2. Exceptions, E4 | moved |
| 11 | No fake source (58-64) | Exception 2026-11-29: `[evidenced-no-op]`, conditions (i)-(v) | 2. Exceptions, E5 | moved |
| 12 | No fake source (64-70) | Exception 2026-11-29: binary-derived inline `__asm`; first rows | 2. Exceptions, E6 | moved |
| 13 | No fake source (70-78) | Exception 2026-11-13: non-matching guarded drafts (`RA2_NON_MATCHING`) | 2. Exceptions, E7 | moved |
| 14 | No fake source (78-82) | Exception 2026-11-13: `??_R3` attributes bit 4 | 2. Exceptions, E8 | moved |
| 15 | Secondary goal: data as source (83-89) | Data as source, secondary goal (user 2026-12-02); imports/resources/headers from the executable | 2. Exceptions, E10 (bullet kept as is); 3. Current phase points to it | moved |
| 16 | Fidelity (90-91) | Widths, wrapping, signed division, FP stores, order | 2. Fixed constraints | moved |
| 17 | Private material (92-96) | What stays under `private/`/`build/`; what is tracked | 2. Fixed constraints | moved |
| 18 | External references (97-107) | Hypotheses only; adoption exception 2026-11-06/09 (later sources); standing pulls; no lifted runtime | 2. Fixed constraints (bullet whole); indexed as E11 | moved |
| 19 | One tree (108-122) | Layout move 2026-11-25; the tree's layout; one gate; frozen catalog; ports vendor the tree | 2. Fixed constraints | moved |
| 20 | Earlier decisions, heading note (123-124) | "(paths updated: `rebuild/` is now the repository root ...)" | Appendix (heading); copied as the lead-in of each in-force piece in 2 (Tree rules), 3 (Native ports) and 5 | moved and repeated |
| 21 | Earlier decisions (125) | No native/SDL/arm64/gameplay check per recovery batch | 3. Native ports | moved |
| 22 | Earlier decisions (126-127) | `historical/` removed 2026-11-17, tag `historical-final` | Appendix | moved |
| 23 | Earlier decisions (127-128) | The shipped game will be native arm64 with no Wine ... or original code | 3. Native ports | moved |
| 24 | Earlier decisions (129-137) | Native lane counts 2026-11-08/09; every lane may be native 2026-11-17 | Appendix | moved |
| 25 | Earlier decisions (137-140) | The rebuild as the standing matching effort 2026-11-17/18 | Appendix | moved |
| 26 | Earlier decisions (141-143) | The rebuild in its own folder 2026-11-19; rebuild-only commits publish at most hourly | Appendix | moved |
| 27 | Earlier decisions (144-154) | Tree of record 2026-11-22/24; src-final frozen; ports repository | Appendix (whole paragraph) | moved |
| 28 | Earlier decisions (148-151) | "The exceptions recorded above apply to the tree of record as they stand, including the 2026-11-24 flagged variation forms (...)" | 2. Exceptions, after E11 (also kept inside row 27's paragraph in the appendix) | copied; lead-in "From the 2026-11-22 tree-of-record decision (full paragraph in the appendix file):" added |
| 29 | Earlier decisions (155-158) | From every commit: one source per unit, one header and definition per class, no per-unit views or `RA2_` switches ...; acceptance is main's exact standard; no native-compile requirement | 2. Fixed constraints, Tree rules | moved; bullet label "Tree rules" added |
| 30 | Earlier decisions (158-162) | No separate assessment reports; checkpoints at 25%, 50%, parity or 500 KB parked; stall report | 5. Status format (last paragraph) | moved |
| 31 | Earlier decisions (162-165) | Native work carries unmatched functions as drafts or behaviour-written code, never stubs; no credit | 3. Native ports | moved |
| 32 | Earlier decisions (166-171) | User decision 2026-11-08: the native port may read data from the installed `game.exe`/`Ra2.tlb`; skips the CD check | 3. Native ports | moved |
| 33 | Earlier decisions (172-173) | User decision 2026-11-09: Bink tables from `BINKW32.DLL` | 3. Native ports | moved |
| 34 | How to work 1 (177-180) | Pick by unit or family; tail and twin map; src-final answer key | 6. How to work 1 | path touched (below) |
| 35 | How to work 2-5 (181-196) | Iterate; land in bulk; build periodically; record briefly | 6. How to work 2-5 | moved |
| 36 | Readable source (200-211) | RTTI names; naming; transliterated sources may be replaced | 6. Readable source | moved |
| 37 | Readable source (213-222) | Retired with src-final: rename lane, seed tools, compile_candidates, Ghidra types; rename order continues | 6. Readable source (in force, one sentence touched, below); the old text verbatim in the appendix | touched (below) |
| 38 | Ownership and workers (226-232) | One owner integrates; up to six workers; compiler lock; check HEAD | 4. Ownership and workers | moved |
| 39 | Decision policy (236-263) | Owner rulings; the test (a)-(e); precedents; second opinion; what goes to the user; decision log | 4. Decision policy | moved |
| 40 | Status format (267-290) | Status order 1-5; measures table; between statuses; summaries | 5. Status format | moved |
| 41 | Controls (294-298) | Goal text; pauses; what routine continuation does not authorize; DEVELOPER_DIR | 4. Controls | moved |
| 42 | (not in the old file) | One-row exceptions to `[evidenced-no-op]` condition (ii): List_Proc (closed) and Init_Control_Animation (in force) | 2. Exceptions, table E5a/E5b, pointer text to DECISIONS | added as index rows; the rules stay in DECISIONS |
| 43 | (not in the old file) | Copied or conditional headers for Init_Control_Animation (unused) | 2. Exceptions, table E9, pointer text to DECISIONS | added as an index row; the rule stays in DECISIONS |
| 44 | (not in the old file) | Current phase | 3. Current phase | added (state, not a rule; from HANDOFF.md, which wins) |
| 45 | (not in the old file) | Header pointing to the appendix and this mapping | Top of AGENTS.md | added |

## Touched sentences (old, new)

1. How to work 1 (row 34), path after the matching-phase tools moved to `tools/original_target/matching/`
   (lane O277, commit 5a17833907):
   - Old: "`tools/original_target/tail.py` and the twin map (`tools/original_target/twinmap.py`) rank parked
     functions; ..."
   - New: "`tools/original_target/matching/tail.py` and the twin map (`tools/original_target/twinmap.py`) rank
     parked functions; ..."
2. Readable source (row 37), the seed and rename tools deleted (quality review batch 5, items 19-20,
   user-approved 2026-12-02, commit eae62ff8c3):
   - Old: "(the seed and rename tools stay as text in `tools/original_target/`; they need the earlier tree from
     `src-final` to run)"
   - New: "(the seed and rename tools were deleted from `tools/original_target/` on 2026-12-02, quality-review
     batch 5, items 19-20, user-approved, commit eae62ff8c3; the tag `src-final` keeps them, and they need the
     earlier tree from `src-final` to run)"

Added text (no rule changed): the header lines; section headings 1-6; the Target pointer to section 3; the No fake
source pointer to the exceptions; the exceptions table and the bold labels E1-E11 before each verbatim text; the
pointer texts for E5a/E5b, E9 and E11; the "Tree rules" label and the "Kept from 'Earlier decisions, kept as
recorded'" lead-ins; the lead-in to the tree-of-record sentence; section 3.

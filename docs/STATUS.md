# Original-target status

Generated numbers below come from `tools/original_target/status.py --write`
(the tree's catalog `manifests/catalog`, `manifests/progress.csv`, and src-final's frozen catalog);
edit only the text outside the markers. Since the layout move of 2026-11-25 there is one tree at
the repository root (`src/`, `include/`, `asm/`; first column); the earlier tree is the tag
`src-final` (reference column; its full frozen table is in
[history/SRC_FINAL_STATUS.md](history/SRC_FINAL_STATUS.md)). The decompilation is not finished: the
table says how much of the original is reproduced from source and what is still taken from the
original. The native ports live in github.com/meastes/redalert2-modern. Per-batch evidence through
A15 is in [history/](history/); current work is in [HANDOFF.md](HANDOFF.md).

<!-- generated:status -->

| Tree (numbers side by side, never added) | this tree (`src/`, `include/`; last gated landing 2026-12-01T14:40Z) | src-final (the earlier tree, frozen 2026-11-24; tag src-final) |
| --- | ---: | ---: |
| Reproduced .text (both trees: C/C++ body + evidenced and binary-derived inline asm + frozen padding + linked library members + assembled handwritten asm, the seven lines below) | **99.55% whole-unit** (3,752,785 B) (99.55% function-level, 3,752,929 B) | 93.58% (3,527,731 B) |
| Fuzzy (best draft scores): ByteMatch's fuzzy match, in-scope C/C++ bytes with each function not exact counted at its best measured draft score against its image-derived bound, (body - differing) / body; no exact-match credit (bytematch_report.py; progress.csv fuzzy_best_draft) | fuzzy (best draft scores): **99.506%** | |
| Data reproduced from source, authored (of 607,960 B: the file-backed non-code bytes, headers, .rdata, raw .data, .rsrc, 711,662 B, less imports, resources and headers + debug directory, which the build takes from the supplied executable (user, 2026-12-01; the line below); equal to the original where a compiled unit's object or tracked assembly lays them; a report, not in Reproduced .text or acceptance; by kind in docs/DATA_AS_SOURCE.md) | **375,850 B, 61.8%** (gated landing 2026-12-01T14:40Z) | 151,518 B, 24.9% (lane D sizing, 2026-11-13) |
| Data reproduced from source, with generated modules (authored plus the blocks a tracked generator computes entry by entry from formulas, proven whole at their original addresses: the fastmath tables, .data 0x801DC4-0x827E04, 155,712 B; flagged constants: ATAN_STEP_BITS = 0x3CC7FE84 (fastmath_tables, derivation unknown); same denominator) | 531,562 B, 87.4% (gated landing 2026-12-01T14:40Z) | n/a |
| Taken from the supplied executable, not reproduced (imports: descriptors, IAT, ILT, names; resources, .rsrc; headers and the debug directory; outside the data measure, like bss; user decision 2026-12-01: "For "Imports, file headers, resources (icons, dialogs)" we should exclude it as we won't reproduce this. The build should take that from the supplied executable instead.") | 103,702 B | 103,702 B |
| C/C++ bodies matched (body bytes: no padding, no inline asm of either kind; the parity line) | **3,497,474 B, 92.78% whole-unit** (3,497,612 B, 92.78% function-level); gap to src-final -223.0 KB (-223.1 KB function-level) | 3,274,492 B, 86.86% |
| Evidenced inline assembly (cited TibSun `__asm`; not C/C++ credit) | 2,555 B in 8 rows (whole-unit) | 2,514 B |
| Binary-derived inline assembly (`__asm` with the image's instructions only inside a C++ function exact with it, where the image shows instructions VC6 does not emit from C; allowlisted, each block cited to its image range and those instructions; not C/C++ credit; user 2026-11-29) | 765 B in 2 rows (whole-unit) | 0 B |
| Frozen padding of accepted rows | 144,153 B whole-unit (144,159 B function-level) | 143,042 B |
| Linked library members (each tree's ledger: the tree's adds the 12 libcmt rows src-final took as C, lane O96 menu R1, and 4 CRT fragments; not linked, no real input reproduces them: 33 import thunks, 198 B (13 BINKW32, 1 COMCTL32, 19 WSOCK32)) | 89,282 B | 89,127 B |
| Assembled handwritten assembly (the same adopted TibSun .asm procedures in both builds) | 17,003 B | 17,003 B |
| Assembled handwritten assembly, revised (binary-derived lines: ra2-decomp src/ra2asm text revising a cited TibSun archive procedure, allowlisted and flagged; Reproduced .text only, never C/C++; user 2026-11-24) | 1,553 B | 1,553 B |
| C/C++ bodies, exact with no judgment call (each tree's judgment rows left out) | **3,084,244 B, 81.814% whole-unit** (3,084,382 B, 81.818% function-level) of .text; left out: judgment calls 195 rows / 413,230 B (of which header-form dependents 18 / 25,548 B), count-sensitive 0 rows / 0 B | 3,245,325 B, 86.09% |
| C/C++ bodies, exact with no soft judgment (only the judgment rows resting on a choice left out: in the rebuild kinds iii author idiom unreferenced at the line, iv-b looked-up local no reference has, vii other, the flagged variation forms and reference-borne forms; main's flags are all choices, so its figure is the line above) | **3,215,174 B, 85.288% whole-unit** (3,215,312 B, 85.291% function-level); left out: soft judgment rows 107 / 282,300 B (kinds iii, iv-b, vii, the variation forms, reference-borne and header-form dependents of such a form), count-sensitive 0 rows / 0 B | 3,245,325 B, 86.09% |
| Rebuild judgment calls by kind (function-level, rows/body bytes; i reference form chosen by caller evidence, ii sibling-image helper form, iii author idiom unreferenced at the line, iv-a twin or reference text at this or a sibling site, iv-b looked-up local no reference has, v image-derived or frozen bound, vi header-form dependent, joined two references joined at one site, vii other; helper, spelling, compiler-local, readability-alias, count-anchor, evidenced-no-op flagged variation forms; reference-borne a refused-if-coined form in adopted reference text; kinds tagged in provenance.csv and header_judgments.csv) | iii 1/747; iv-a 68/99988; iv-b 1/7752; v 7/6073; vi 19/25897; joined 5/12413; vii 2/1407; helper 15/45018; spelling 27/69524; compiler-local 23/90072; reference-borne 24/47914; count-anchor 2/4487; evidenced-no-op 1/1938 | |
| Judgment calls, one definition for both trees (main's: the manifest flags count_calibrated, split_declaration, declarations_only; in the rebuild, the accepted rows whose provenance.csv judgment note, or a header_judgments.csv form they depend on, names one of those flags; whole-unit, body bytes) | 0 rows / 0 B | 10 rows / 29,167 B |
| Judgment calls, each tree's own count (not comparable row for row: main counts the manifest flags above; the rebuild counts every provenance.csv judgment note, which includes twin-text forms and bounds, plus the rows listed as dependents of a flagged header form; body bytes) | 195 rows / 413,230 B | 10 rows / 29,167 B |
| Matched in src-final (main), not yet in the rebuild (main's accepted entries with no rebuild catalog row; body bytes; stays until it reaches zero) | 2 functions / 159 B | |
| Accepted | 18,014 functions in 444 units; function-level 18,015 functions | 17,910 regions |
| Provenance (docs/REBUILD.md; body plus padding) | adopted 17,065 fn / 3,118,687 B; reshaped from src/ 191 / 227,876 B; fresh 164 / 20,016 B; Windows workers 594 / 278,368 B | |
| Rebuild structure | duplicates 0, externs 6 landed / 6 all, address-suffixed 0; parked 4 functions / 15,887 B (>=1 KB: 2 / 15,728 B); judgment 177 rows / 387,682 B; count-sensitive 0 rows / 0 B | |
| Rebuild evidenced inline assembly reached through a file-static helper of its unit | 2 rows / 789 B | |
| Rebuild asm bytes not yet flagged (main flags them; header-template attribution to fix) | 0 rows / 0 B | |

Rebuild history (manifests/progress.csv; C/C++ body bytes whole-unit per gated landing that changed them, and per hour since the previous one):

| Landing (UTC) | Functions | C/C++ body bytes | +Body | +Body/hour |
| --- | ---: | ---: | ---: | ---: |
| 2026-11-29T08:15Z | 17,987 | 3,455,311 | +8,191 | 7,561 |
| 2026-11-29T09:01Z | 17,988 | 3,457,998 | +2,687 | 3,505 |
| 2026-11-29T09:48Z | 17,990 | 3,458,892 | +894 | 1,141 |
| 2026-11-29T21:15Z | 17,995 | 3,464,289 | +5,397 | 471 |
| 2026-11-29T22:39Z | 17,996 | 3,467,156 | +2,867 | 2,048 |
| 2026-11-30T12:47Z | 18,003 | 3,478,237 | +11,081 | 784 |
| 2026-11-30T15:00Z | 18,007 | 3,485,971 | +7,734 | 3,489 |
| 2026-11-30T18:07Z | 18,008 | 3,492,938 | +6,967 | 2,235 |
| 2026-12-01T01:46Z | 18,011 | 3,494,758 | +1,820 | 238 |
| 2026-12-01T05:46Z | 18,012 | 3,495,825 | +1,067 | 267 |
| 2026-12-01T06:43Z | 18,013 | 3,497,303 | +1,478 | 1,556 |
| 2026-12-01T10:30Z | 18,014 | 3,497,474 | +171 | 45 |

src-final (the earlier tree: `src/recovered`, `src/shared` and the catalog manifests/original_target/, frozen on 2026-11-24): its full table and commit history, which cannot change, are in [history/SRC_FINAL_STATUS.md](history/SRC_FINAL_STATUS.md).

Where the accepted text came from (tools/original_target/provenance_rollup.py over manifests/catalog; body bytes include evidenced inline asm):

| Source of the text | Functions | Body bytes | Share of body bytes | Of the functions: placed by the unit file's adopted origin |
| --- | ---: | ---: | ---: | ---: |
| mischa85 | 14,384 | 2,330,878 | 66.6% | 906 |
| ra2-decomp | 1,056 | 314,234 | 9.0% | 1 |
| tibsun | 758 | 68,554 | 2.0% | 1 |
| robin | 2 | 1,541 | 0.0% |  |
| renegade | 0 | 0 | 0.0% |  |
| generals | 3 | 2,097 | 0.1% |  |
| reshaped-from-main (this project's earlier tree) | 191 | 226,497 | 6.5% |  |
| fresh (written here from the seed and the class layout) | 164 | 18,653 | 0.5% |  |
| windows-workers (this project's own matching, done on its Windows machines) | 594 | 273,532 | 7.8% |  |
| mixed (template copies and header scans in files not adopted from one source) | 862 | 264,808 | 7.6% |  |
| total | 18,014 | 3,500,794 | 100.0% | 908 |

The sources build on one another (mischa85's on the TibSun reconstruction; the Yuri's Revenge and 1.001 projects on each other and on this one), so this records where each function's text was taken from, not who first wrote it.

<!-- /generated:status -->

## Notes that the numbers do not show

- **Target:** 4,485,392 bytes, SHA256
  `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`. The latest
  fresh complete build (`build/class-work/Owner/C1Ordinary-29c31b59-v1/landing/fresh-build/`)
  compiles all 12,971 accepted sources and reproduces every supplied byte; raw linker output
  differs and original PE metadata is retained explicitly.
- **Headline:** quote **Reproduced .text** (everything the build produces from real inputs) with
  **in-scope matched C/C++** (Westwood's C/C++ recovered). "Matched C/C++ body bytes" alone cannot reach
  100%: padding, the linked C runtime and handwritten assembly are never C/C++ source.
- **Not source credit:** linked library members (SP3 LIBCMT/COMSUPP) and evidenced inline assembly are
  their own ledgers; handwritten ranges not yet assembled from TibSun .asm (Iso_Blit_Asm1, Detect_MMX_Availability,
  RA2-only MMX code at 0x7989C1, blitters) and the unexplained CRT runs remain scaffold.
- **Inventory is not a denominator:** baseline Ghidra found 8,077 function
  hypotheses, the seeded pass 16,331; region counts are not verified functions.
- **Readability debt:** early accepted sources include register-transliterated
  leaf functions and per-address owner classes. Replace them with typed source
  during class sweeps when the replacement stays exact; the current directory
  and naming counts are in [RECOVERED_SOURCE_INDEX.md](RECOVERED_SOURCE_INDEX.md).
- **Rebuild "declared, never defined" 60 -> 31 (lane O14, 2026-11-21): 21 false listings and 8 real
  removals, reported apart** (review session's condition on the measure fix). *False listings (measure
  correction, no source change, 21):* 0f85b91f4 read 16 unqualified friend declarations as class members
  (DSAudio Audio_Available, Direct_Sound_Object, Direct_Sound_Primary_Buffer; Restore_Surface; _Graphic_Menu;
  GM_Read_Image_Item; Int Gcd, Generate_Prime; Modem_Guest_Dialog_Proc; ModemHostCallback, Modem_Host_Dialog_Proc;
  Phone_Dialog_Proc; Edit_Phone_Dialog_Proc; Com_Settings_Dialog_Proc; VocClass_From_Name, Voc_Name), 57 -> 41;
  b26573803 read 4 friends after an access label (Dropship_Screen, Recalc_House_Factories, Message_Input,
  Main_Loop) and one spaced template qualifier (PriorityQueueClass <T>::Remove_Matching), 41 -> 36. Tests for
  the three forms: `tests/test_declared_never_defined.py` (14 of its 15 fail on the tool before
  0f85b91f4). *Real removals (declarations with no RA2 body and no caller taken out of their headers, every
  includer unchanged, 8 list entries):* SmudgeTypeClass::Prep_For_Add, OverlayTypeClass::Prep_For_Add,
  HouseTypeClass::One_Time (60 -> 57); StripClass::Init_Clear and Init_IO, ShapeSet::Get_Size(int),
  WWMessageBox::_Process (its three overloads, with the six narrow Process forwarders that call them; the wide
  Process stays), WindowsVersionInfo::As_String (36 -> 31). CreditClass::Update stays listed: removing it flips
  wonline Encode_Game_Options by declaration count. Evidence: `manifests/b_log_o14.csv`.

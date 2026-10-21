# Original-target status

Generated numbers below come from `tools/original_target/status.py --write`
(canonical manifest plus its git history); edit only the text outside the
markers. Full decompilation and the later native port remain incomplete; most
original code is still scaffold. Per-batch evidence through A15 is in
[history/](history/); current work is in [HANDOFF.md](HANDOFF.md).

<!-- generated:status -->

| Measure | Value |
| --- | ---: |
| Accepted regions | 9,391 |
| Matched C/C++ body bytes | 409,993 (10.88% of .text) |
| Frozen padding bytes | 76,863 |
| Original .text scaffold bytes | 3,282,949 |
| Logical .text bytes | 3,769,805 |
| Compiler populations | 113 |

Manifest history (body bytes added per commit, and per hour since the previous commit):

| Commit | Time | Regions | Body bytes | +Body | +Body/hour |
| --- | --- | ---: | ---: | ---: | ---: |
| `d190902d` | 2026-10-20 13:39 -0500 | 6,763 | 215,781 | +0 |  |
| `d7358c51` | 2026-10-20 13:55 -0500 | 6,780 | 217,362 | +1,581 | 6,016 |
| `836edc7b` | 2026-10-20 14:35 -0500 | 6,780 | 217,362 | +0 | 0 |
| `f0f7e6f1` | 2026-10-20 14:49 -0500 | 6,780 | 217,362 | +0 | 0 |
| `b2719d35` | 2026-10-20 15:33 -0500 | 6,799 | 219,720 | +2,358 | 3,240 |
| `6663b848` | 2026-10-20 15:57 -0500 | 6,806 | 220,115 | +395 | 989 |
| `b0278f4a` | 2026-10-20 16:49 -0500 | 6,823 | 222,182 | +2,067 | 2,352 |
| `2fab41ad` | 2026-10-20 17:30 -0500 | 6,834 | 222,597 | +415 | 616 |
| `dcf425b5` | 2026-10-20 19:35 -0500 | 6,862 | 223,218 | +621 | 298 |
| `e1213604` | 2026-10-20 20:58 -0500 | 7,199 | 235,303 | +12,085 | 8,693 |
| `187f802c` | 2026-10-20 21:22 -0500 | 7,254 | 237,333 | +2,030 | 5,136 |
| `9d733348` | 2026-10-20 21:25 -0500 | 7,254 | 237,333 | +0 | 0 |
| `dbf699de` | 2026-10-20 21:39 -0500 | 7,254 | 237,333 | +0 | 0 |
| `d18cabe4` | 2026-10-20 21:44 -0500 | 7,377 | 241,610 | +4,277 | 60,145 |
| `65583dfb` | 2026-10-20 21:47 -0500 | 7,377 | 241,610 | +0 | 0 |
| `6c40be4a` | 2026-10-20 21:51 -0500 | 7,377 | 241,610 | +0 | 0 |
| `4cf175c8` | 2026-10-20 22:04 -0500 | 7,383 | 242,123 | +513 | 2,332 |
| `57909998` | 2026-10-20 22:32 -0500 | 7,389 | 243,551 | +1,428 | 3,033 |
| `7612578c` | 2026-10-20 22:49 -0500 | 7,399 | 246,026 | +2,475 | 8,804 |
| `d95eb5bf` | 2026-10-20 23:07 -0500 | 7,404 | 246,336 | +310 | 1,017 |
| `4580f4cc` | 2026-10-20 23:13 -0500 | 7,408 | 246,801 | +465 | 5,264 |
| `85f9025f` | 2026-10-20 23:15 -0500 | 7,418 | 247,296 | +495 | 11,208 |
| `9e5ac425` | 2026-10-20 23:20 -0500 | 7,422 | 247,687 | +391 | 5,393 |
| `0a5b2876` | 2026-10-20 23:24 -0500 | 7,424 | 247,910 | +223 | 2,867 |
| `5a114bb5` | 2026-10-20 23:26 -0500 | 7,452 | 249,040 | +1,130 | 47,302 |
| `5cca2651` | 2026-10-20 23:28 -0500 | 7,456 | 249,206 | +166 | 4,208 |
| `a35fc6ec` | 2026-10-20 23:35 -0500 | 7,457 | 249,246 | +40 | 337 |
| `65aebb75` | 2026-10-20 23:53 -0500 | 7,468 | 250,441 | +1,195 | 3,972 |
| `44241b66` | 2026-10-20 23:58 -0500 | 7,773 | 259,703 | +9,262 | 133,373 |
| `79af1050` | 2026-10-21 00:08 -0500 | 7,780 | 260,022 | +319 | 1,876 |
| `6682b883` | 2026-10-21 00:14 -0500 | 7,785 | 260,325 | +303 | 2,972 |
| `d76493d7` | 2026-10-21 00:52 -0500 | 7,821 | 266,958 | +6,633 | 10,418 |
| `018c92fa` | 2026-10-21 02:11 -0500 | 8,152 | 320,686 | +53,728 | 41,040 |
| `936080b1` | 2026-10-21 02:36 -0500 | 8,180 | 324,224 | +3,538 | 8,418 |
| `8a5a33e3` | 2026-10-21 03:02 -0500 | 8,205 | 327,618 | +3,394 | 7,919 |
| `76ccacd0` | 2026-10-21 03:14 -0500 | 8,714 | 337,925 | +10,307 | 51,392 |
| `6149997b` | 2026-10-21 03:28 -0500 | 8,714 | 337,925 | +0 | 0 |
| `4a437520` | 2026-10-21 04:21 -0500 | 8,715 | 338,363 | +438 | 496 |
| `0827c550` | 2026-10-21 04:50 -0500 | 8,914 | 352,652 | +14,289 | 29,907 |
| `33a2ba5c` | 2026-10-21 05:04 -0500 | 8,957 | 360,863 | +8,211 | 34,133 |
| `a5590df0` | 2026-10-21 05:35 -0500 | 9,001 | 367,151 | +6,288 | 11,971 |
| `e1e85080` | 2026-10-21 05:41 -0500 | 9,110 | 372,926 | +5,775 | 59,570 |
| `597623b0` | 2026-10-21 06:00 -0500 | 9,113 | 373,927 | +1,001 | 3,218 |
| `dfdf7b74` | 2026-10-21 06:38 -0500 | 9,167 | 383,078 | +9,151 | 14,342 |
| `452ad1e3` | 2026-10-21 06:47 -0500 | 9,228 | 384,605 | +1,527 | 10,592 |
| `63658ec6` | 2026-10-21 07:06 -0500 | 9,240 | 386,488 | +1,883 | 5,804 |
| `db83372a` | 2026-10-21 07:25 -0500 | 9,256 | 388,554 | +2,066 | 6,635 |
| `33a65999` | 2026-10-21 07:42 -0500 | 9,265 | 390,420 | +1,866 | 6,560 |
| `c002ae63` | 2026-10-21 07:50 -0500 | 9,283 | 393,199 | +2,779 | 22,085 |
| `f5184674` | 2026-10-21 07:51 -0500 | 9,307 | 396,794 | +3,595 | 147,068 |
| `5d9524ef` | 2026-10-21 07:57 -0500 | 9,307 | 396,794 | +0 | 0 |
| `4e6db4d8` | 2026-10-21 08:21 -0500 | 9,341 | 398,363 | +1,569 | 4,043 |
| `902a2564` | 2026-10-21 08:52 -0500 | 9,358 | 403,906 | +5,543 | 10,688 |
| `8407b496` | 2026-10-21 09:06 -0500 | 9,358 | 403,906 | +0 | 0 |
| `11b32cff` | 2026-10-21 09:15 -0500 | 9,367 | 405,481 | +1,575 | 10,539 |

<!-- /generated:status -->

## Notes that the numbers do not show

- **Target:** 4,485,392 bytes, SHA256
  `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`. The latest
  fresh complete build (A15, `build/recovery-a15-fresh/`) compiles all accepted
  sources and reproduces every supplied byte; raw linker output differs and
  original PE metadata is retained explicitly.
- **Not source credit:** 8,245 exact archive-identity (library) bytes remain
  scaffold with zero library exceptions; 16 instruction/data-conflict bytes and
  9 body-without-instruction bytes are unresolved in the A15 ledger.
- **Inventory is not a denominator:** baseline Ghidra found 8,077 function
  hypotheses, the seeded pass 16,331; region counts are not verified functions.
- **Readability debt:** most early accepted sources are register-transliterated
  leaf functions with per-address owner classes; 823 have descriptive names
  (see [RECOVERED_SOURCE_INDEX.md](RECOVERED_SOURCE_INDEX.md)). Replace them
  with typed source during class sweeps when the replacement stays exact.

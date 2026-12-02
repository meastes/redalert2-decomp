# Pinned Yuri's Revenge source (native YR port, lane Y1)

User decision (2026-11-15, AGENTS.md): the native Yuri's Revenge port is built from
ra2-decomp's tree, pinned here and never edited. Native-only changes lived in `native/yr/` (since 2026-11-25 in github.com/meastes/redalert2-modern)
(text fixups applied to generated copies, glue, the SDK layer); `src/` and the RA2 exact build
are untouched.

| Copy | Source | Commit | Licence |
| --- | --- | --- | --- |
| `ra2-decomp/` | gibbo101/ra2-decomp (local clone `private/reference/ra2-decomp`) | `e6d7bf2bf5739863a9d14d08c6d606805f0934fc` (2026-12-02, upstream complete; moved from `5d9f1c00` by ports lane P91, earlier `cb43f59e` by P90, `ac45ee9e` by P81 and `8719494` by P64) | `src/`, `include/`: GPL-3.0-or-later (`ra2-decomp/COPYING.md`), EA's section 7 terms on files that carry EA or OpenTS material; `data/` (the function map, manifest and names used by the native pipeline): MIT (`ra2-decomp/LICENSE`) |
| `tibsun/` | OpenTS-Developers/TibSun (local clone `private/reference/TibSun`), headers only (`code/**/*.h`), which ra2-decomp's build falls back on | `dbfbfbfaac40364ce7e1cd8fad7bcade5c6fb0d4` (2026-08-27; ra2-decomp's pinned `TIBSUN_COMMIT`) | GPL-3.0-or-later with EA's section 7 terms (`tibsun/LICENSE.md`) |

Copied with `git archive` at those commits; nothing was downloaded. To move the pin, archive the
new commit over these folders in one change and record it here and in `THIRD_PARTY.md`.

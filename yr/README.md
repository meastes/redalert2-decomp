# Pinned Yuri's Revenge source (native YR port, lane Y1)

User decision (2026-11-15, AGENTS.md): the native Yuri's Revenge port is built from
ra2-decomp's tree, pinned here and never edited. Native-only changes lived in `native/yr/` (since 2026-11-25 in github.com/meastes/redalert2-modern)
(text fixups applied to generated copies, glue, the SDK layer); `src/` and the RA2 exact build
are untouched.

| Copy | Source | Commit | Licence |
| --- | --- | --- | --- |
| `ra2-decomp/` | gibbo101/ra2-decomp (local clone `private/reference/ra2-decomp`) | `5d9f1c00ea36c1940f561b749f33e3e930092176` (2026-12-01; moved from `cb43f59e` by ports lane P90, earlier `ac45ee9e` by P81 and `8719494` by P64) | `src/`, `include/`: GPL-3.0-or-later (`ra2-decomp/COPYING.md`), EA's section 7 terms on files that carry EA or OpenTS material; `data/` (the function map, manifest and names used by the native pipeline): MIT (`ra2-decomp/LICENSE`) |
| `tibsun/` | OpenTS-Developers/TibSun (local clone `private/reference/TibSun`), headers only (`code/**/*.h`), which ra2-decomp's build falls back on | `dbfbfbfaac40364ce7e1cd8fad7bcade5c6fb0d4` (2026-08-27; ra2-decomp's pinned `TIBSUN_COMMIT`) | GPL-3.0-or-later with EA's section 7 terms (`tibsun/LICENSE.md`) |

Copied with `git archive` at those commits; nothing was downloaded. To move the pin, archive the
new commit over these folders in one change and record it here and in `THIRD_PARTY.md`.

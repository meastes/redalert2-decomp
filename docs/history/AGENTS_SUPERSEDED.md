# AGENTS.md: superseded decisions

Moved out of AGENTS.md on 2026-12-02 (lane O279; user, 2026-12-02, via the review session: "Yes, let's rewrite git
history and restructure AGENTS.MD."). Kept word for word with their dates, as the record. None of these govern work
today; where a sentence of one of these paragraphs is still in force, AGENTS.md carries it too and the mapping
([AGENTS_MAPPING_2026-12-02.md](AGENTS_MAPPING_2026-12-02.md)) says where.

## From "Earlier decisions, kept as recorded" (AGENTS.md "Fixed constraints", up to 2026-12-02)

The bullet's own heading note, which applies to every paragraph below:

**Earlier decisions, kept as recorded** (paths updated: `rebuild/` is now the repository root and the
exact tree is `src/` + `include/`; `native/` is in redalert2-modern):

### historical/ removed (2026-11-17)

`historical/` was removed on 2026-11-17 at the user's request (confirmed by the user
2026-11-17); tag `historical-final`.

### Native lanes (2026-11-08, 2026-11-09, 2026-11-17)

User decision (2026-11-08): one dedicated native lane runs alongside the exact
lanes; at five or six lanes, two native lanes, provided they work on separate parts of
`native/` (each brief names its area, one lands at a time, neither edits `src/`); otherwise
the extra lane is an exact lane (user, 2026-11-09). User decision (2026-11-17): while
the ports are being finished (Red Alert 2 on Mac, iPhone and Windows; full Yuri's
Revenge; real campaign wins left to the user), every lane may be a native lane, each on a
separate part of `native/`, one landing at a time, none editing `src/`. Exact-match and
structure work has no lanes for now; this is not a goal change, main keeps every matched
byte, and the work can resume.

### The rebuild as the standing matching effort (2026-11-17, amended 2026-11-18)

User decision (2026-11-17, amended 2026-11-18): the
rebuild is the standing matching effort (one Mac lane plus the Windows workers; structure
checks are landing gates): a tree from the Tiberian Sun layout, mischa85's matched modules
as the unit map, main's accepted source as the answer key, text adopted with attribution.

### Two trees on main (2026-11-19)

User decision (2026-11-19): The rebuild lives on main in its own folder (then `rebuild/`, now the
root) beside the earlier `src/`, built and gated separately (superseded by the one gate above).
Rebuild-only commits publish at most hourly.

### Tree of record (2026-11-22, brought into force 2026-11-24)

User decision (2026-11-22; brought into force by the user, 2026-11-24, in the owner session:
the rebuild is the tree of record from today): the rebuild is the exact-match tree of record.
Acceptance, STATUS, ByteMatch and the public snapshot follow it. The earlier `src/` and main's catalog
(`manifests/original_target/`) are frozen at the tag `src-final`: read-only, never edited, kept as
reference text and as evidence the rebuild's rows cite. The exceptions recorded above apply to the
tree of record as they stand,
including the 2026-11-24 flagged variation forms (each flagged by kind, counted on the judgment line
and the STATUS kinds line, replaced whenever matching reference text appears). The native ports keep
building from `src/` until a separate ports repository consumes the rebuild at a pinned commit;
creating or publishing that repository is the user's decision (done: redalert2-modern consumes this
tree at a pinned commit).

(The sentence "The exceptions recorded above apply to the tree of record as they stand, including the 2026-11-24
flagged variation forms (...)" is still in force; AGENTS.md section 2 carries it after the exceptions.)

## From "Readable source" (AGENTS.md, up to 2026-12-02): the retired tools paragraph as it stood

AGENTS.md section 6 keeps this paragraph, because its last sentence (the rename order) is still in force, with the
parenthesis about the seed and rename tools updated for their deletion on 2026-12-02. The text as it stood:

Retired with the earlier `src/` tree (at the tag `src-final`; kept here as the record of how it was built): the
standing rename lane (user, 2026-11-09: one lane, counted within the lane total, renames toward
Westwood/TibSun names first, then ra2-decomp, then mischa85 names.csv, then RTTI names, order
changed by the user 2026-11-15; YRpp-only names stay until better evidenced; one class per round;
no source-shape change; whole-file exact build gates every round), the seed tools
(`seed_candidate.py`, `sweep_seeds.py`, `class_inventory.py`, `regenerate_seeds.py` and the
`seed-generated` marker), `compile_candidates.py` acceptance into `src/recovered/`, and Ghidra type
names from `src/shared/ghidra_types.hpp` (the seed and rename tools stay as text in
`tools/original_target/`; they need the earlier tree from `src-final` to run). Renames toward those
sources continue in the tree under the same order.

# Red Alert 2 original-target decompilation

Rules in force are sections 1-6. Decisions that no longer govern work are kept word for word, with their dates,
in [docs/history/AGENTS_SUPERSEDED.md](docs/history/AGENTS_SUPERSEDED.md). Where each paragraph of the
earlier layout went: [docs/history/AGENTS_MAPPING_2026-12-02.md](docs/history/AGENTS_MAPPING_2026-12-02.md).

## 1. Purpose

Reproduce the exact supplied base RA2 executable from recovered C/C++, replacing
original machine-code scaffolding function by function. Exact compiler output is
the acceptance test; everything else exists to raise matched bytes per hour.

Read `docs/HANDOFF.md` (current work), `docs/STATUS.md` (generated numbers) and
`docs/ORIGINAL_TARGET_PROCESS.md` (workflow and completion criteria). Use
`docs/ORIGINAL_TARGET_BUILD.md` for tools/commands, `docs/ARCHITECTURE.md` and
`docs/RECOVERY.md` for build layers and evidence reuse, `docs/VC6_MATCHING_NOTES.md`
for source-shape rules that reproduce VC6 output, `docs/REFERENCES.md` for
external material. `docs/history/` holds per-batch records: consult, don't reload.

## 2. Constraints in force

### Fixed constraints

- **Target:** 4,485,392 bytes, SHA256
  `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`. Hash before
  using addresses. The exact decompilation is base RA2 only. (The native Yuri's Revenge port: section 3.)
- **Exact means exact:** a region is accepted only when the fresh VC6 object
  reproduces the complete independently bounded original body, references and
  frozen padding. No masks, prefix/tail trimming or candidate-derived bounds.
  Unknown extents, references or constants refuse acceptance.
- **No fake source:** no instruction arrays or original inline assembly in C
  candidates. Original-byte scaffolding, original data, identified library code
  and evidenced handwritten assembly are separate ledger categories. The exceptions follow this list
  (table and full text).
- **Fidelity:** preserve widths, wrapping, signed division, FP stores, layouts and
  ordered reads/writes/calls. Type/ABI/class hypotheses stay explicit until evidenced.
- **Private material:** executables, assets, compiler/media, extracted data,
  dumps, disassembly, Ghidra exports, scaffolding, experiments and build outputs
  stay ignored under `private/` or `build/`; never stage them. Original
  installations and `outpost2-native` are read-only. Tracked: accepted source in
  `src/`, `include/` and `asm/`, authored tools/tests, byte-free manifests, docs.
- **External references:** public/recomp/YRpp material supplies hypotheses only;
  verify on the exact target and check licenses (`THIRD_PARTY.md`). Exception
  (user, 2026-11-06; extended 2026-11-09): text from ra2-decomp, the TibSun archive,
  mischa85/RedAlert2, electronicarts/CnC_Renegade, (2026-11-23) Generals' GameText.cpp and (2026-11-25)
  RobinDigitalPro/ra2-1001-decomp (repack baseline; text partly shared with mischa85's and ours, so not independent
  evidence there) may be adopted with attribution
  (`THIRD_PARTY.md`);
  acceptance is unchanged. Standing pulls (user, 2026-11-09): at each landing
  point pull `private/reference/ra2-decomp` and `private/reference/mischa85-RedAlert2`
  (at most hourly) and report functions they match that we have not accepted.
  Do not adopt a lifted runtime or OpenRA gameplay.
- **One tree (user decision 2026-11-24/25: layout move at port parity).** When the new ports in
  github.com/meastes/redalert2-modern reached parity (the Windows recheck passed on the real PC on
  2026-11-24; the user's Mac/LAN checks are not a gate), the repository made one layout move
  (2026-11-25, lane O88): the earlier `src/` tree was deleted (the tag `src-final` keeps it), `native/`
  (the old ports) was deleted, and the rebuild was promoted to the root. The exact-match tree is now:
  one source per original translation unit in `src/`, one header per class in `include/`,
  handwritten assembly in `asm/`, the catalog `manifests/catalog/` with the tree's other manifests
  beside it in `manifests/`, the tools in `tools/original_target/`, the tests in `tests/`. There is no
  tree switch (`RA2_TREE` is gone) and one gate: catalog, structure gate (census), whole-file build.
  The earlier tree's catalog `manifests/original_target/` stays, read-only and never edited, as the
  evidence the catalog rows cite (bounds, hashes, `bound_population`) and for its library ledger; its
  source is read from the tag `src-final` where a tool needs it. Acceptance, STATUS, ByteMatch and the
  public snapshot follow this tree. The native ports, the YR port and every native lane live in
  redalert2-modern, which vendors `src/`, `include/`, `LICENSE.md` and `manifests/adopted.csv` at a pinned
  commit (its `tools/update_rebuild.sh`).
- **Tree rules** (kept from "Earlier decisions, kept as recorded"; paths updated there: `rebuild/` is now the
  repository root and the exact tree is `src/` + `include/`; `native/` is in redalert2-modern):
  From every commit: one source file per original unit, one header and one definition
  per class, no per-unit views or `RA2_` switches, members as members, address-suffixed names
  minimal and never growing silently, no tool data inside sources. Acceptance is main's exact
  standard; no native-compile requirement.

### Exceptions

Each exception is the user's. The table is an index; the full text below it is the rule. Precedent rows cited are
in [docs/DECISIONS.md](docs/DECISIONS.md) (named by their pattern title).

| # | Kind | Date | User's words or decision | Manifest flag | STATUS line |
|---|---|---|---|---|---|
| E1 | Evidenced inline assembly | 2026-11-07 | User decision. Extensions: file-static helpers, 2026-11-20 ("I'm ok with assembly in cases like this"); header explicit specializations, 2026-11-22 (DECISIONS row "Evidenced inline assembly inside a unit's file-static helper") | `inline_asm: evidenced` (with a citation per block) | "Evidenced inline assembly" |
| E2 | Revised, binary-derived lines (MASM) | 2026-11-24 | "I'm ok with widening the assembly rule" (owner session; DECISIONS row "Handwritten asm revised from the archive: binary-derived lines") | `revised: binary-derived` (with the cited archive parent); per-source allowlist | "Assembled handwritten assembly, revised" |
| E3 | Flagged variation forms: helper, spelling, compiler-local, readability-alias | 2026-11-24 | User decision (owner session) | `[helper]`, `[spelling]`, `[compiler-local]`, `[readability-alias]` in provenance.csv notes | Judgment lines and "Rebuild judgment calls by kind" (the kinds line) |
| E4 | `[count-anchor]` | 2026-11-27 | User decision, agreeing with the review session (DECISIONS rows "Evidenced header text that shifts total-count rows"; "Count anchors when a landing changes the header state of an already anchored unit"; "Count-anchor pool when a unit has several total-count rows") | `[count-anchor]` | Judgment line and the kinds line |
| E5 | `[evidenced-no-op]` | 2026-11-29 | User decision, proposed by the review session (DECISIONS row "One statement the compiler deletes, closing a residue both games share") | `[evidenced-no-op]` | Judgment line and the kinds line |
| E5a | One-row: OwnerDraw::List_Proc 0x5F6690, condition (ii) unmet | 2026-12-02 | "Let's land it flagged." (DECISIONS row "An [evidenced-no-op] statement whose sister-image twin takes the same statement but is not exact there") | `[evidenced-no-op]` | as E5. Closed the same day: condition (ii) met (ra2-decomp e6d7bf2b), now an ordinary E5 row |
| E5b | One-row: OwnerDraw::Init_Control_Animation 0x5E8130 with Control_Animation_Loops 0x5E1490, condition (ii) unmet | 2026-12-02 | "Agreed. Let's land it flagged and post the update." (via the review session; DECISIONS row "A same-outcome test in an inlined helper that sets its caller's register allocation") | `[evidenced-no-op]`, counted on the helper's row and the caller's | as E5. In force (one row only, not a relaxation of the kind) |
| E6 | Binary-derived inline `__asm` in C++ | 2026-11-29 | User decision (owner session) | `inline_asm: binary-derived` (with a citation per block); per-row allowlist | "Binary-derived inline assembly" |
| E7 | Non-matching guarded drafts (`RA2_NON_MATCHING`) | 2026-11-13 | "Let's go with option 2 then" (confirmed in the owner session; DECISIONS row "Non-exact drafts in source") | `non_exact` with score | Their own category ("Non-exact drafts in source", DECISIONS row "Non-exact drafts in source") |
| E8 | `??_R3` attributes bit 4 | 2026-11-13 | User decision, confirmed in the owner session (DECISIONS row "Class hierarchy descriptor ambiguous bit") | recorded by the audit (`rtti_known_differences`); no credit | STATUS counts the affected descriptors |
| E9 | Copied or conditional headers for Init_Control_Animation | 2026-12-02 | "If we absolutely have to, we can use conditional or copied headers for this case. Generally we avoid that, but it may be a useful starting point." (to the review session; DECISIONS row "Copied or conditional headers for Init_Control_Animation") | would be its own kind, wording put to the user first | none. Unused: the function landed under E5b; recorded in DECISIONS only |
| E10 | Data as source, secondary goal | 2026-12-02 | "Let's make it a secondary goal so you don't mistake it as not worth doing later due to being report only." (DECISIONS row "Data as source becomes a standing secondary goal") | none (data earns no .text credit) | "Data reproduced from source, authored" |
| E11 | Adopted reference text | 2026-11-06, 2026-11-09 (later sources dated in the text) | User decisions (DECISIONS: "A matching function in a third-party decomp...") | provenance (adoption attribution) | Provenance table |

**E1. Evidenced inline assembly.** Exception
(user, 2026-11-07): "evidenced inline assembly" — an `__asm` block only where
the TibSun archive shows the author's own `__asm` at that point (cited), with the
archive's instructions only, flagged `inline_asm: evidenced` in the manifest,
enforced by the strict audit and reported as its own category.

**E2. Revised, binary-derived lines.** Exception (user, 2026-11-24,
in the owner session): "revised, binary-derived lines" — a MASM procedure whose TibSun archive parent
is cited, carrying RA2's revisions of it as derived from the binary (ra2-decomp `src/ra2asm`, attributed,
shown as a diff against the archive), is credited to Reproduced .text only, never C/C++; its own STATUS
sub-line, strict-audit flag and per-source allowlist; both trees' ledgers.

**E3. Flagged variation forms.** Exception (user,
2026-11-24, in the owner session): flagged variation forms land in the rebuild, each flagged by kind and
counted on the judgment line and the STATUS kinds line: inline helpers where the image's expansion depth
shows a helper existed; alternative statement or condition spellings; named locals chosen for the
compiler; readability aliases (a copy with a more meaningful name or type than what it copies, one copy
per value used from then on in place of the original, no copy of a copy). Still refused: any header form
under which another function stops being exact; copies with an equivalent or meaningless name, several
copies of one value, or a once-used copy where the original reads the same; dummy variables, dead code,
pass-through wrappers and second names for an existing function. Every line does real work; matching
reference text replaces a flagged form whenever it appears; acceptance is unchanged (one definition,
whole-file exact, no other function stops matching).

**E4. Count-anchor.** Exception (user, 2026-11-27, in the owner session,
agreeing with the review session): a fifth flagged kind, `[count-anchor]`, only for rows that count their unit's
total declarations (bis.py) and whose flip is a scheduling tie. Only existing unit-local file-scope declarations
move, inside their own .cpp, each directly ahead of its first user; no new text, removals, header edits or
include changes for the count; the set is fixed by rule (fewest moves reaching the window, first in file order
among equals), with window, weight moved and header state in the note. An evidenced header form lands in one
landing with the anchors it needs (whole-file exact, no row lost); counted on the judgment line and the STATUS
kinds line; replaced when reference text shows the unit's order. Dead text kept only for its count comes out in
that landing unless a reference carries it.

**E5. Evidenced no-op.** Exception (user, 2026-11-29, in the owner session, proposed by
the review session): a sixth flagged kind, `[evidenced-no-op]`: one statement the compiler deletes, only where
(i) the function is exact with it and its notes record the forms measured without it; (ii) the sister image's
twin shows the same residue and is exact with the same statement; (iii) it fits the function's own idiom;
(iv) one statement, smallest form, no second one; (v) the note says what the image cannot recover (which
constant, which variable). Counted on the judgment line and the STATUS kinds line; replaced when reference text
shows the real statement. Dead code otherwise stays refused.

**E5a, E5b. One-row exceptions to condition (ii).** Recorded in DECISIONS (rows "An [evidenced-no-op] statement whose sister-image twin takes the same statement but is not exact there"; "A same-outcome test in an inlined helper that sets its caller's register allocation"), not restated here:
List_Proc (closed the same day, now an ordinary E5 row) and Init_Control_Animation with Control_Animation_Loops
(in force).

**E6. Binary-derived inline `__asm`.** Exception (user, 2026-11-29, in the owner
session): binary-derived inline `__asm`, the image's instructions only, inside a C++ function where the image
shows instructions VC6 does not emit from C (zero hits among matched C rows) and the whole function, prologue
and spills included, is exact from C++ with the block; each site names the instruction; flagged
`inline_asm: binary-derived`, counted on its own STATUS line beside evidenced inline assembly. First rows:
BlitTransLucent50<unsigned short>::BlitForward 0x487080 and CellClass::Draw_Shroud_Or_Fog_Shape 0x474260
(lane O140).

**E7. Non-matching guarded drafts.** Exception
(user, 2026-11-13, "Let's go with option 2 then", confirmed in the owner
session): exact matching on the unmatched tail stops; the best drafts of
unmatched functions are tracked in their unit's source under a non-matching
guard (`RA2_NON_MATCHING`), each labelled not exact with its score; the exact
build never compiles them and keeps the original bytes; flagged `non_exact`
with score in the manifest, no .text credit, refused by the strict audit if they
claim acceptance or contain instruction arrays or inline asm, and reported as
their own category.

**E8. `??_R3` bit.** Exception (user, 2026-11-13, confirmed in the owner
session): bit 4 of the attributes field of each class hierarchy descriptor
(`??_R3`) is accepted as a recorded known difference, because VC6 SP3 fills it
from uninitialised memory per compile; every other byte is still compared,
nothing is credited for it, and STATUS counts the affected descriptors.

**E9. Copied or conditional headers for Init_Control_Animation.** Recorded in DECISIONS (row "Copied or conditional headers for Init_Control_Animation"), not restated
here; unused.

**E10. Data as source.**
- **Secondary goal: data as source** (user, 2026-12-02, in the owner session: "Let's make it a secondary goal so you
  don't mistake it as not worth doing later due to being report only."). Reproducing the image's file-backed data
  (strings, constant tables, vtables/RTTI, initialised globals) from real source in its owning unit, measured by
  the STATUS line "Data reproduced from source, authored" (`tools/original_target/data_measure.py`), is a standing
  secondary goal: it gets workers whenever the code tail leaves capacity, and is never dropped as "report only".
  Acceptance, Reproduced .text and the exact-match completion criteria are unchanged (data earns no .text credit);
  imports, resources and headers stay taken from the supplied executable (user, 2026-12-01). Real source only.

**E11. Adopted reference text.** The text is in the External references bullet above.

From the 2026-11-22 tree-of-record decision (full paragraph in the appendix file): The exceptions recorded above
apply to the
tree of record as they stand,
including the 2026-11-24 flagged variation forms (each flagged by kind, counted on the judgment line
and the STATUS kinds line, replaced whenever matching reference text appears).

## 3. Current phase

State as of 2026-12-02; [docs/HANDOFF.md](docs/HANDOFF.md) is the more current record of state; the rules here govern.

- **Code matching is complete (2026-12-02).** Every code function is matched (parked 0); the last two landed on
  the user's word under E5 and E5b.
- **Data as source** is the secondary goal (E10).
- **Clean-up:** the 2026-12-02 quality review's batches, each change byte-neutral and gated by the whole-file build.
- **Native ports** live in github.com/meastes/redalert2-modern and earn no exact-match credit. Kept in force:
  - User decision (2026-11-15):
    a native Yuri's Revenge port proceeds as a separate native target built from
    ra2-decomp's tree (GPL-3.0-or-later, pinned, notices kept, `THIRD_PARTY.md`), sharing
    our native platform layer, staged per `docs/history/YR_PORT_SIZING.md` (plan 1, a unified
    menu with per-game match logic as the later target); it earns no exact-match credit
    and never edits `src/`. (Since the layout move of 2026-11-25 the native ports, the YR port among
    them, live in github.com/meastes/redalert2-modern; this repository keeps only the pinned `yr/` copies
    that repository vendors.)
  - Kept from "Earlier decisions, kept as recorded" (paths updated there: `rebuild/` is now the repository root
    and the exact tree is `src/` + `include/`; `native/` is in redalert2-modern):
    No native/SDL/arm64/gameplay check per recovery batch.
    The shipped game will be
    native arm64 with no Wine/CrossOver, Rosetta, VM, emulation or original code.
    Native work (now in
    redalert2-modern) carries unmatched functions as their best
    parked draft (flagged non-exact with its score) or a behaviour-written
    implementation, never empty stubs. Native work earns no exact-match credit.
    User decision (2026-11-08): the native port may read data the original stores
    (file names, dialog templates, tables, COM class ids) from the user's installed
    `game.exe` and `Ra2.tlb` at run time, like other game files; never copied into
    the repo or shipped. The port reads either the rebuilt target game.exe or the
    user's installed game.exe (a different build: locate data per build, e.g. by
    signature or a per-build address map), and skips the CD check (user, 2026-11-08).
    User decision (2026-11-09): the port may also read the Bink tables from the user's
    installed `BINKW32.DLL` at run time on the same terms (never copied or shipped).

## 4. Ownership and decision policy

### Ownership and workers

One owner session integrates: canonical manifest, shared headers, build logic,
`STATUS.md`/`HANDOFF.md`, commits. Workers (up to six, raised from two by the user on 2026-10-21; when the user starts the
recovery goal) take a class or sweep slice, iterate in private scratch
directories and hand back exact candidates plus best-score misses. Serialize
only the compiler/linker bottle (`shared/compiler.lock`, handled by the tools);
analysis and seeding run concurrently. Before shared writes check HEAD/status
and preserve unexpected changes rather than overwriting them.

### Decision policy (user, 2026-11-09)

- Technical rulings belong to the owner: whether a source form is acceptable, which landing option
  to take, whether to revert a row. Decide, record, report; never ask the user these.
- The test, in order: (a) could one real codebase contain this? (b) does every line do real work? No
  dummy variables, dead code or pass-through aliases (renames of existing names). A row whose named
  values fail this is reverted to its clean form and only the dependents that then fail are reverted
  (Is_At); real computed or looked-up values are kept and flagged, with the dependents that fail under
  the natural form recorded in the flag note, whoever the values help ("caller-tuning" alone decides
  nothing); (c) evidence first: TibSun, YR, ra2-decomp twins and real inline helpers before any
  calibration; (d) mark what cannot be proven with a manifest flag the strict audit and STATUS count;
  (e) when a ruling costs bytes, take the option that removes the objection and keeps everything still
  legitimate. In doubt between flagging and parking with no second opinion at hand: park.
- Precedents first: match each case to `docs/DECISIONS.md` (pattern, ruling, reason, example row) and
  decide; a large cost under a fitting precedent is still the owner's call.
- Second opinion (user, 2026-11-09): only when no precedent fits or the case changes the build or
  acceptance model. Send such cases to the Recovery process review session at the next status or
  landing point, bundled with anything else queued (not one at a time; about one message per three
  hours at most; a result that decides several lanes' next work may go at once), each with evidence
  paths and a recommendation; hold the status quo for a queued row
  (no landing, no revert) while lanes work other rows; add each answer to `docs/DECISIONS.md`. Show
  the "Weekly · Fable" usage in each status; above about 15% in a week, tell the user and send only
  build-model cases until the reset.
- Only these go to the user, in plain words with what each answer costs, never blocking work:
  downloads, licences, reading or adopting third-party files; publishing or messaging anyone; usage
  beyond the pacing plan, worker counts or Windows worker spend; changes to the goal, the fixed
  constraints or this policy; anything irreversible.
- Every status carries a plain decision log (one line per ruling since the last status: what, cost or
  gain, reviewed or not) and the judgment-call bytes from STATUS beside Reproduced .text. Every ruling
  stays reversible (drafts kept, flags set). Every lane hand-back states "Calibration used: yes/no".

### Controls

The prepared goal text lives in `docs/ORIGINAL_TARGET_GOAL.md`; do not create,
start, resume or change a goal or automation unless the user asks. Honor
pauses. Routine continuation does not authorize downloads, publication,
messages, system/Xcode/DRM changes, license acceptance or global tool changes.
Honor `DEVELOPER_DIR`; use the existing local toolchain and Wine host (see the build doc).

## 5. Status format (user, 2026-11-09)

Every status (each landing and lane hand-back) uses this order, in plain words, with a
function's name rather than its address where it has one:
1. What happened since the last status.
2. Measures table (user, 2026-11-22), this tree first, src-final as the frozen reference column:
   Reproduced .text % (like for like); C/C++ bodies matched, padding separate
   (bytes, %, gap to main in KB: the parity line, kept until "matched in src-final, not yet in
   the rebuild" is zero); exact with no judgment call (bytes, %);
   judgment calls (rows, bytes, one named definition for both trees); tail (parked functions and
   bytes, count and bytes of those >= 1 KB; variations held for the user's list, rows and bytes);
   since the last status (+rows/+bytes split by Fable lanes, Opus lanes, Windows workers;
   lane-hours; KB per Fable lane-hour); structure (duplicates, externs, address-suffixed, one
   line, any rise flagged); usage (all models % and Fable % with reading time, projected day of
   the Fable stop; Codex credits against the 5,000 floor); disk free and swap only when past a
   guard; the Public snapshot line. Main's in-scope C/C++ % and provenance a/b/c appear in
   checkpoints only. Any figure compared across the two trees names its measure once in STATUS;
   a measure change is a marked series break in progress.csv, never a silent one.
3. Decision log: one line per ruling, with cost or gain and reviewed or not.
4. Lanes running, one line each; Windows deliveries pending.
5. Anything that needs the user, last and numbered.

Between statuses, write to the conversation only when something significant happens: a failure
that changes the plan, a ruling, or something that needs the user. No running commentary on
commands or tool steps. When the conversation is summarized, copy
the latest full status into the summary word for word.

Kept from "Earlier decisions, kept as recorded": No separate assessment reports: the normal status
carries a checkpoint (rate by provenance, structure line, parked tail, lane-hours, a
continue/change recommendation) at 25%, 50% and parity of main's matched bytes, or when
parked large functions pass 500 KB; the owner reports a stall unasked (two consecutive days
where parked bytes grow faster than matched bytes outside adopted text).

## 6. How to work

1. **Pick by unit or family, not by single function.** `tools/original_target/matching/tail.py` and the
   twin map (`tools/original_target/twinmap.py`) rank parked functions; the earlier tree at the tag
   `src-final` is the answer key. A class's layout lives once in its header under `include/` (one
   header per class); sweep its unit with those types.
2. **Iterate.** Edit the unit in `src/<unit>.cpp` and run `tools/original_target/rebuild.py
   check <unit>`, which compiles it with the real compiler and compares every row.
   Iterating on near misses (statement order, temporaries, types, expression shape, inline
   splits, option variant) is the normal work, not a forbidden "steering". A
   miss is never "closed": record its best score and move on when the time box
   (about 30 minutes per KB of body, capped at four hours) runs out; anyone may resume it.
3. **Land in bulk.** Exact units go through the landing: `rebuild.py check` /
   `catalog` (the structure gate), then the owner's landing script (house format, catalog,
   whole-file build, progress.csv). No separate reviewer is required for source, tools or
   build changes; the catalog audit and the exact whole-file build are the checks.
4. **Build periodically.** Run the full `./build.command` before each commit that changes
   accepted source or build logic, not for every candidate.
5. **Record briefly.** Commit accepted source with a short message. Regenerate
   numbers with `tools/original_target/status.py --write`; update `HANDOFF.md`
   with what is in flight and the next target. No per-batch cost receipts, hash
   tables or prose ledgers; the manifest and git history are the record.

### Readable source

The executable carries MSVC RTTI: original class names and inheritance for
every polymorphic class (`docs/CLASS_HIERARCHY.md`, `manifests/rtti_classes.json`).
Sources live one per original unit in `src/`, one header per class in
`include/`; use the original class names for shared layouts and members.

Name understood operations, parameters and fields as you match them, with the
original address as a suffix; keep honest `unknown_0xNN` names for the rest.
Prefer real shared types over per-function owner classes and register-named
locals. Existing transliterated sources (`unsigned int ecx = ...`) may be
replaced whenever a class sweep touches them, provided the replacement still
matches exactly. Formatting and renaming earn no matched-byte credit but are
welcome. Canonical source in `src/` and `include/` is authoritative.

Retired with the earlier `src/` tree (at the tag `src-final`; kept here as the record of how it was built): the
standing rename lane (user, 2026-11-09: one lane, counted within the lane total, renames toward
Westwood/TibSun names first, then ra2-decomp, then mischa85 names.csv, then RTTI names, order
changed by the user 2026-11-15; YRpp-only names stay until better evidenced; one class per round;
no source-shape change; whole-file exact build gates every round), the seed tools
(`seed_candidate.py`, `sweep_seeds.py`, `class_inventory.py`, `regenerate_seeds.py` and the
`seed-generated` marker), `compile_candidates.py` acceptance into `src/recovered/`, and Ghidra type
names from `src/shared/ghidra_types.hpp` (the seed and rename tools were deleted from `tools/original_target/`
on 2026-12-02, quality-review batch 5, items 19-20, user-approved, commit eae62ff8c3; the tag `src-final` keeps
them, and they need the earlier tree from `src-final` to run). Renames toward those
sources continue in the tree under the same order.

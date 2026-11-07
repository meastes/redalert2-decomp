# Handoff — original-target decompilation

Current state only (2026-11-05 05:09Z). Numbers: [STATUS.md](STATUS.md). Workflow:
[process](ORIGINAL_TARGET_PROCESS.md). Commands: [build](ORIGINAL_TARGET_BUILD.md). Matching rules:
[VC6 notes](VC6_MATCHING_NOTES.md). Open misses and debt: [OPEN_MISSES.md](OPEN_MISSES.md).
Earlier owner periods are in [history/](history/).

## Owner state (2026-11-04 01:30Z): start here

- **Numbers.** 80.68% matched .text (see STATUS.md), up from 67.38% at the account switch below. The queue is empty; [STATUS.md](STATUS.md) has current figures.
- **Host rules learned 2026-11-03.** `RA2_REMOTE_COMPILE` must be set (runq.sh and build/owner-watch/fullbuild.sh default it on); scoring stays in local Wine, one compile at a time. Full builds are serialized by private/tools/fullbuild_lock.sh. Keep two Mac lanes; memory stop rule is `memory_pressure` free under 15%, disk alert 25 GiB. A refused round must leave the queue head before any rerun.
- **User decisions 2026-11-06 (ra2-decomp and TibSun).** Their source may be adopted into `src/` with attribution (SPDX and copyright lines kept, THIRD_PARTY.md entry, "from ra2-decomp <YR address>" / "from TibSun <file>" in the subject); acceptance unchanged. The 97 YR twins in build/ra2decomp/twins-unaccepted.md are adopted directly (Scout803 rows of 900 B or more, Windows fallback 0b the rest). Tier 0: a tool compiling the TibSun archive unchanged and searching our .text, yield measured before any acceptance (Scout805). Upstream PR (user request): Scout804 stopped before any public step. Their checker needs VC6 SP3 (C2.DLL 12.00.8447, TNSB9908.iso); we have RTM 8168 only, the user authorised the SP3 download and following their attribution rules (no AI trailer, noreply author) on 2026-11-06; Scout804 opened gibbo101/ra2-decomp PR 94 (4 Map functions, 4,481 B, their checker MATCH; claim on issue 19). PR 95 (Load_MFCI, Load_MSCI, 1,849 B) , PR 96 (Techno link-line 0x007049C0, 1,151 B) , PR 97 (voc static save 0x00751620, 233 B) and PR 98 (WorldDom territory lookup 0x007B0390, 150 B, with an rc_ptr::operator-> header form and a Set_Text compatibility edit in dk8827's WDTSel range) opened 2026-11-06; upstream merged #93 at d074f09; PR 98 deferred (maintainer refuses the empty rc_ptr null check; revisit after our recovery), Upstream merged PRs 94, 95, 96 and 97 (at 6e6f6a1, clone refreshed 2026-11-07; PR 98 deferred). PR 96 cast fix requested; PR 94 review fixed (Cell(...) conversions, 152a18c); Save_Game and four voc rows do not port (COM smart pointer, volatile counter); MapGen and wonline candidates do not carry over (false twin, callers claimed, file-context register swaps); remaining checked candidates Save_Game 0x0067CEF0, voc, GraphicMenu::Run, Trackball, Safety_Point, PaletteName::Load; then MapGen 0x58C800 group, wonline. Toolchain 1.4 GB there. Retail gamemd.exe matches 18,854 of their 18,858 functions (only CD-check code differs), so it can replace the Steam copy. Most reciprocity modules are claimed upstream by dk8827 (Scout804/claims.txt); rebuild the list against upstream ca9b8ad before porting. Their CLAUDE.md forbids AI attribution trailers and their guard needs a noreply author. Clones: private/reference/ra2-decomp 4453ab030, private/reference/TibSun dbfbfbfaa. Playbook section 10 has the record.
- **Compiler is VC6 SP3 (user decision 2026-11-06).** toolchain.json pins SP3 C1/C1XX/C2 (8447); private configs point at private/compiler-vc6sp3-8447 (RTM backups *.rtm-20261106); remote URL adds `&compiler=C:/ra2/remote-sp3` (runq.sh, fullbuild.sh, LANE_BRIEF). Full build with the cache off was whole-file exact. Evidence in OPEN_MISSES (Scout812, Scout816). Parked rows that plateaued on register or scheduling ties under RTM deserve a rescore under SP3; Plan_Route 0x707F60 (Scout812 hold/) lands first.
- **ra2-decomp twins (user decision 2026-11-06):** 18/97 landed (20.5 KB of 46 KB); pool exhausted; remaining rows in the near-miss queue with twin source as brief (build/ra2decomp/twins-remaining.json, near-twins.md). No dedicated twin lanes after Scout809 (Scout810 told to wrap up). Watch the 408 unaccepted functions (94,756 B) with identical YR twins neither project has matched: a landing on either side transfers. ra2-decomp guide techniques folded into VC6_MATCHING_NOTES as hypotheses.
- **Real SDK headers (future project).** Some rows depend on how many declarations precede a class in the unit (Scout857 GetObstacle; possibly other counter-fragile rows). The original units included windows.h and the full SDK; our tree cannot (com_api.hpp's GUID clashes). Making units able to include the real VC98 SDK headers, as the original did, may close such rows naturally. Checked 2026-11-07: neither the Mac nor the Windows host has the VC98 Include tree (only the Westwood WWFLAT32/VQ WINDOWS.H stubs); starting this needs the VC6 media headers, which is a download for the user to authorize.
- **Evidenced-assembly ledger (future unit).** About 15-20 KB of the remaining .text is handwritten assembly or C with Westwood `_asm` (list in OPEN_MISSES Scout845/848). The Rich header shows 48 Masm613 build-7299 objects. A unit should set up MASM 6.13 and an acceptance category for evidenced .asm sources before these can count.
- **Mac lanes (now THREE total; user direction 2026-11-07 03:00Z).** Usage reading 02:55Z: weekly 34%, Fable 8% (review session), about 2.2%/h with four lanes. Plan Ultra to last to Sun 14:00Z (account 1 returns then): needed rate (97 - weekly%) / hours to Sun 14:00Z = 1.8%/h = three lanes (0.5 + 3 x 0.45). Re-derive every two hours; record '5h +N / weekly X% / Fable Y% at HH:MMZ, n lanes' at each landing; a Fable lane counts as at least one Opus lane. Running at 03:00Z: Scout882 (Occupy_List loops), Scout883 (Grow_Water structural), Scout884 (Dropship clock), Scout885 (vector IL study); do not replace the next one that finishes. Next lane number Scout886.
- **Fable cost (review session, 2026-11-07).** 04:54Z 5h 17% / weekly 37% / Fable 10%; 05:24Z 5h 23% / weekly 39% / Fable 12%. One Fable lane costs about 2%/h on the all-models card (two to four Opus lane-equivalents; three Opus lanes alone about 1.5%/h). Budget to Sun 14:00Z at 05:24Z: (97-39)/32.5 h = 1.78%/h. While a Fable lane runs, the total is the Fable lane plus TWO Opus lanes; restore the third Opus lane when it closes. Keep rule for rung 2: a Fable lane-hour must return about 3 KB exact to qualify. Rung 2 so far: Scout896 AnimClass AI 0 B (valid measurement, parked); Scout897 Bounce running.
- **Usage 2026-11-07 06:44Z:** 5h 31% / weekly 41% / Fable 13%, three Opus lanes; 1.5%/h since 05:24Z against a budget of (97-41)/31.3 h = 1.79%/h to Sun 2026-11-08 14:00Z (an earlier 55.3 h count used Monday by mistake and briefly cut to two lanes). OWNER DECISION: three Opus lanes; four if a clean two-hour reading at three lanes is under 1.5%/h; compute hours from `date -u` each time.
- **Usage 2026-11-07 10:53Z:** 5h 23% / weekly 49% / Fable 13%, three Opus lanes; about 2.1%/h since 08:30Z (44%) against (97-49)/27.1 h = 1.77%/h to Sun 2026-11-08 14:00Z. OWNER DECISION: two Opus lanes until a two-hour reading is back under budget; re-derive at about 13:00Z.
- **Usage 2026-11-07 11:37Z:** 5h 26% / weekly 50% / Fable 14%, two Opus lanes ran about 1.4%/h since 10:53Z; budget (97-50)/26.4 h = 1.78%/h. Two lanes would leave about 10 points unspent, three ran about 2.1%/h. OWNER DECISION: back to three Opus lanes; re-derive at about 13:40Z and alternate two/three to land near 97% at Sun 14:00Z.
- **Usage 2026-11-07 12:49Z:** 5h 1% (reset) / weekly 51% / Fable 14%; 10:53Z->12:49Z ran about 1.0%/h at two-three lanes against (97-51)/25.2 h = 1.83%/h. CORRECTED (review session): the window mixed two and three lanes and read 49% -> 52% by 12:52Z (1.5%/h); the ten-hour average since 02:55Z is 1.80%/h at three lanes against 1.79%/h. OWNER DECISION: back to THREE (the next lane to finish is not replaced). Rule: change the count only on a window of at least two hours at a constant lane count whose rate differs from the budget by more than 0.3%/h; never size from a window with a lane change or idle lanes; check against the all-session average. Re-derive at 14:50Z.
- **Usage 2026-11-07 14:55Z:** 5h 14% / weekly 55% / Fable 14%. Clean window 12:52Z (52%) -> 14:55Z (55%) at constant three lanes: 1.46%/h vs budget (97-55)/23.1 h = 1.82%/h (differs by 0.36 > 0.3); all-session average 1.75%/h. Three lanes would end near 89%. OWNER DECISION: four Opus lanes for the next clean two-hour window, then re-derive (about 17:00Z); drop back to three if four runs above 1.9%/h.
- **Usage-reading refinement (review session, 2026-11-07):** the weekly card moves in whole points, so a two-hour window resolves only to about ±0.25%/h. Use the 5-hour card (about 3.7 five-hour points per weekly point) to sharpen the short window; when the short window and the all-session average disagree about which side of the band the rate is on, the average wins and the count holds; change only when both agree.
- **Usage 2026-11-07 15:55Z:** 5h 22% / weekly 57% / Fable 14%. Four lanes since 14:55Z: weekly +2 and 5h +8 (about 2.2 weekly points) in one hour, about 2.1%/h vs budget (97-57)/22.1 h = 1.81%/h; all-session average 1.77%/h. OWNER DECISION: back to three (Scout968's slot not refilled); both readings agree four is over budget. Re-derive at about 18:00Z on a clean three-lane window.
- **Pilot (user approved 2026-11-07): escalation ladder on parked 99+ rows.** Rung 1: Opus HIGH effort, one lane per row from its recorded best draft, one-hour box, at most three at a time inside the three-lane total. Rows: 0x421710 AnimClass AI 99.61, 0x555A60 99.75, 0x569320 99.49, 0x593870 99.22, 0x5E9410 99.79, 0x4E9660 AI_Building 99.42, 0x63A050 Create_Reinforcement 99.55, 0x4370E0 Bounce 99.77 (0x67E210 is codex2's Sidebar: excluded; screen out rows stalled on a ruling). Rung 2: unmoved rows to Fable 5.1 lanes, same brief. Record per rung (rows, exact, bytes, lane tokens, all-models and Fable card deltas, new mechanisms) in OPEN_MISSES; keep a rung only if its exact bytes per card point are within 2x of a fresh-unit Opus lane (about 2.9 KB per run). Stop early if the projection crosses Sun 14:00Z.
- **Four-lane usage reading (user direction 2026-11-06).** Baseline 20:08Z: weekly all-models 18%, Fable 7% (the review session's share), 5h 19%; four lanes on full units (Scout832-835) started 20:00Z. Take the second reading at about 22:10Z and record "5h +N / weekly X% at HH:MMZ, four lanes, Y%/h" net of the Fable share. At about 2.3%/h keep four (Ultra runs out about Sun 06:00Z, account 1 returns Sun 14:00Z); at 1.3%/h or less four is the steady state on both accounts and the two-lane standard of 2026-10-30 is retired. No short burn passes and no stepping down as the reset nears. Reading 21:46Z: 5h +0.84% (81.99 to 82.83) / weekly 22% at 21:46Z (Fable 7%, unchanged), four lanes, about 2.4%/h over 1.6 h. Rule outcome: about 2.3%/h, so keep four lanes; Ultra runs out about Sun 06:00Z and account 1 returns Sun 14:00Z; no stepping down near the reset.
- **Windows workers.** Rule 5a in WORKER.md: goals are never ended or blocked, fallback items come from assignments/fallback.md, only capacity errors need the user. codex1 Fly then Dropship; codex2 BuildingClass; codex3 UnitClass near misses and Shrapnel; codex4 pass-7 rows at 0x700000 and up plus fallback.
- **Windows to Mac draft handoff (2026-11-04).** Workers record parked drafts at 90+ (or 80+ over 2 KB) with path, score, diff class and missing mechanism (WORKER.md); the owner copies them to OPEN_MISSES with the Mac mirror path. Mac lanes promote them under LANE_BRIEF's standing queue, one time-boxed attempt each, crediting the worker as `codexN rM draft`. Windows fallback.md item 6 runs the same list the other way; the first claim on BOARD.md takes the row.
- **Deferred owner items.** r945 closed-policy migration; Make_Base_Nodes 2-arg ctor option; merge UnknownCoord434820 with Coord; drop the `#else` of RA2_ABSTRACT_FLAGS_UNNAMED in abstract_class.hpp; main_loop.hpp `min` to always.hpp; bogus row 0x68633A; 0x7053F0; retype Process to boolean across overrides (RA2_PROCESS_COM_BOOLEAN, 12 rows).

## Account switch (2026-11-03 01:10Z): earlier state

The Claude owner on the Ultra account hands integration to the other account. State at the switch:
- **Numbers.** 67.38% matched .text (2,540,262 B), up from 63.82% at 10:00Z on 2026-11-02. HEAD is the commit that adds this section. The landing queue `private/tools/landing-queue.txt` is empty, and the working tree is clean.
- **Mac lanes.** None are running. All handbacks are landed, and their misses are in OPEN_MISSES (bottom entries Scout516 through Scout584) with resume points in build/class-work/<Lane>/NOTES.md.
- **Pacing (user correction, 2026-11-02 22:40Z).** Size the lanes to the measured rate and leave them running across a weekly reset; no burn passes or special final hour. A few unspent points are acceptable. The standard is two Mac lanes.
- **Inventory pass 7.** Every lane and worker sets RA2_INVENTORY_PASSES=private/original-target-20261020/inventory/seeded-pass7-bounds (97 re-bounded rows; WORKER.md has the Windows path).
  - Scout582's build/class-work/Scout582/RANK.md lists 46 workable rows (134 KB) outside the holds.
  - Next fresh rows: 0x60B670, 0x60C050, 0x535BF0, then Motion_Capture 0x53F490 (97.63), the ParticleClass ctor 0x608440 (94.69) and Skirmish_Message_497 0x683FC0 (97.43).
  - The Ghidra re-export for full seeds (build/pool-cleanup/pass7-repairs.json) has not been run.
- **Windows workers.** All four are running.
  - codex1: ownrdraw.cpp window procedures (assignments/codex1-next.md).
  - codex2: TAction, then Bullet, then House.
  - codex3: its pools; it just landed Print_CRCs, 11,223 B.
  - codex4: redirected at 01:00Z to the pass-7 rows at 0x700000 and up (messages/2026-11-03T0100Z), after 2.5 h without a landing. Check that it lands by about 03:00Z.
  - Watch the deliveries folder at every landing; the monitors lapse silently (memory watch-worker-health).
- **Suggested next Mac lanes.**
  - (a) The pass-7 RANK rows above.
  - (b) The PlanMgr.cpp rest (Scout583 NOTES):
    - Rect family: the IPW(Rect const &, int, int) inline helper fixes the register diff, but the inline split still needs a helper IL-size lever.
    - 0x616070's true extent is 207 B; the 0x616132 row is bogus.
    - 0x6130B0 is at 78.61.
  - Queue.CPP is paused after three lanes (Process_Receive_Packet 87.67, Queue_AI exact but waiting on QAM 84.67).
- **Open owner items.**
  - 0x68633A is covered: accepted Commit_Deform_Grid 0x685AC0 contains it (Scout934); inventory rows inside accepted extents are not counted as unaccepted, so no retire is needed.
  - 0x7053F0..0x706A03 is a function missing from every pass.
  - Planning_House_Index and unknown_delete_all_a76648 declarations need to move to planning.hpp; main_loop.hpp holds a copy (Scout583).
- **Today's matching rules** are at the end of VC6_MATCHING_NOTES:
  - /Ob2 budget levers, including IL-adding byte-identical rewrites;
  - coupled and near-tied registers, which initialisation order can break;
  - one-use float and field copies;
  - rebuilt temporaries;
  - frame slots and dead 3D temporaries;
  - guarded statics;
  - the rehead take-over lesson: bind with @ref instead of taking rows from small donors.
- **Per-worker bytes/day** (throughput.py): 2026-11-02 codex1 29,329 / codex2 12,056 / codex3 15,271 / codex4 13,559 / Mac 128,250 (total 198,465).

## Owner, lanes and pacing

Claude (Mac) owns integration; a Codex session on the Mac may take over as standby owner using this
file, BOARD.md on Windows and git. Usage rules (2026-10-28 review, Pro plan):
- At most four Mac lanes. Each lane gets one class unit or family sharing one recovered layout (one lane per
  large sibling family when a class exceeds a few KB), runs the whole unit, delivers every 1-3 KB, and the next
  unit gets a fresh lane (brief: `build/class-work/LANE_BRIEF.md`, "Scope and budget"). Revised 2026-10-28:
  one-function lanes landed 300-900 B each at about 3x the tokens per KB of unit-sized lanes.
- Stop a lane past about 150 output tokens per landed byte or after two zero-byte handbacks;
  record its best score and draft in its NOTES.
- Near misses in a unit belong to whoever holds the unit (BOARD.md); Windows workers hold units like Mac lanes.
- Opus for class lanes with recovered layouts; Sonnet for mechanical loops.
- Lanes hand back at about 200 tool calls or 200K context, whichever first; the owner continues the unit in a
  fresh lane from NOTES. Mac lanes ran 2026-10-30 evening and stopped at 94% weekly usage (see "Account switch" above); the owner lands Windows deliveries (a Monitor on deliveries/ wakes it; re-arm every 30 min), keeps assignments/BOARD current and steers codex1-4; no new Mac lanes; when the Claude week runs out, hand over to the
  Codex standby owner (commit, HANDOFF refresh, board message, one owner at a time).

Ghidra pass 6 trial (2026-10-30, review-session request): build/pass6-trial/REPORT.md. ApplyKnowledge.java (tracked, landed in f2f511a3 with codex2 r2753) applied 9,190 accepted signatures and flat HouseClass/BuildingClass layouts to a pass5 copy; 20-function seed scores flat on average (6 up, 4 down, mean -0.1; 0x4E8990 27.5->43.7), readability much better (named fields, typed callees). User approved both (2026-10-30 midday): reference pass 6a EXISTS at inventory/seeded-pass6a (pass5 + 9,194 demangled accepted signatures, no re-analysis, 19,140 decompiles; read-only, seeds still use pass5; LANE_BRIEF and WORKER.md tell workers to read it; recipe in ORIGINAL_TARGET_BUILD.md). Pass 6b (layouts in seeds) is queued for codex4 after its House chain: seed_candidate must compile typed seeds against real shared headers (assignments/codex4-next.md, trial material in owner-reference/pass6-trial); Pass 6b DONE 2026-10-30: codex4's typed-seed tooling landed (e9d80f58, r21); inventory/seeded-pass6b holds 324 typed member functions (97 flat layouts rendered by build/pass6b/render_layouts.py from clang's MSVC layouts, sizes verified; members = unique vtable slots + pass5 __thiscall functions inside one class's accepted span). Select it with RA2_INVENTORY_PASSES. Sweep on 314 entries: typed 109 compiled / 2 byte-exact (0x73A090, 0x765AC0 -> codex2) / mean 31.0 vs pass5 262 / 0 / 29.7. codex4's seed tooling is capped (user, 2026-10-30): its r24 (landed) already carried the pass5 fallback and a typed compile-rate repair (109->153 of 314 compile); no further seed-tool work, House.CPP bytes. Raising the typed compile rate (typed-compile-regressions.txt, 154 entries) is backlog for any worker between units, no owner time. Mac lanes 2026-10-30 evening (user via review session, hard stop 95% weekly): STOPPED at 94%, none running. Lanes 320-334 and their results: Aircraft321/329 (5.7 KB, AircraftClass), OwnrDraw326/330 (4.3 KB), Team327 (1.9 KB) and Team331 (bool rename), Init328 (3.2 KB + rename), Radar334 (1.9 KB), Overlay324 (588 B), Particle325 (390 B); zero: Techno320, Bullet322, Anim323, Light332, Vein333 (Anim/BuildingLight/Veinhole parked). Every lane's misses are in OPEN_MISSES (bottom entries) and build/class-work/<Lane>/NOTES.md. Open owner decisions recorded there: coord.hpp out-of-line CoordStruct ctor/Length (blocks Particle 0x60C7C0, BuildingLight), Aircraft Fire_At direction type, RadarClass +0x1244 as Rect, map_view.hpp Unknown_005680A0 for Veinhole AI (codex3 header). LANDING QUEUE: rounds not yet landed when this owner stopped are listed in private/tools/landing-queue.txt (one line each: `P dir plan msg` or `R spec msg`, in order); run private/tools/runq.sh private/tools/landing-queue.txt (lands sequentially, stops at the first failure, moves done lines to .done). Team331/d/r1 is an unfinished draft: never land it. Landed 2026-10-30: Hdr306 (audit now names the refused row and first differing offset; 0x549C50 Sight_From 1,208 B; type-count rule in VC6_MATCHING_NOTES), Foot305 r2 (3,657 B with the 0x4CB110 bool rename), Map303 r1 (2,219 B), Foot304 r3 (5,255 B, slots 78/93, 0x4CCA40), Foot302 r2 (1,432 B, slots 54/77), Map298 r5 (10,138 B + 0x54F7C0 bool rename), Cell301 r1 (1,403 B + Init_Drawer rename), Tactical300 r1 (1,071 B; owner dropped its file-local Point2D operator+, now a rect.hpp member). Next lane candidates: Tactical rest (Tactical300 NOTES), Cell rest (Cell301 NOTES), Techno.CPP, TeamClass, Sidebar. Terrain160 landed
slots 86/67 (TerrainClass complete but two near misses); Types161 landed UnitTypeClass slot 32 0x70A9D0;
Anim162 zero bytes (AnimClass ctor 95.68); Left163
landed Smudge slot 71 0x687750; Team159 landed 11 TeamClass functions (6.6 KB) with the
Remove/Coordinate_Regroup rename; House164 landed Suggested_New_Team 0x4E5CF0 and 0x4EF6F0 (AI at 99.32);
Team165 landed 7 more TeamClass functions (4.3 KB) with the Fire_Sw Cell const & rename;
Queue166 landed 19 Queue.CPP/Event functions (3.5 KB) with the EventClass byte-type rename;
Techno167 landed TechnoClass Unlimbo 0x6C4610 and What_Action 0x6CC5D0; Conquer169 landed
Special_Dialog 0x481850; Queue168 landed 8 Queue.CPP functions (4.7 KB); TAction172
landed 12 trigger actions (CDTimerClass::Value now tests Started unsigned, as FTIMER.H); Init174 landed 29 Init.CPP
functions (19 CommandClass Execute slots, 3.6 KB); Session173 landed
9 Session.CPP functions (2.3 KB) with a rename; Scenario177 landed Set_Defaults 0x65B830;
Null175 landed 17 null-modem functions (11.3 KB); House171 landed 14
House.CPP functions (4.1 KB) with the Flag_To_Win/Lose rename; Init176 landed 7 Init.CPP
functions (3.4 KB) with the variadic 0x496460 rename; CampScor180 landed
12 CampScor.cpp functions (3.8 KB; unit complete but two near misses); Netshare179 landed
40 netshare.cpp functions (6.4 KB); Init181 landed 6 Init.CPP functions (4.6 KB); Modem182 landed 41 ModemHst.cpp functions (4.4 KB, new ModemHost layout); PlanMgr178 landed 12 PlanMgr.cpp functions (1.9 KB); Netshare183 landed 21 netshare.cpp functions (4.9 KB) and took over population-292's initializers; Netdlg184 landed 17 netdlg2.cpp functions (6.1 KB) with the Set_Bridge rename; PlanMgr186 landed Planning_Copy_Members 0x6167F0 and stopped on the token rule (PlanMgr.cpp parked: inline-split misses, see OPEN_MISSES); Modem185 landed ModemGst.cpp (ModemGuest, 8.1 KB) and ModemHost Process_Messages/Send_Preview (2.3 KB); Netshare187 landed 4 netshare.cpp functions (2.4 KB) with the Select_Scenario bool rename; Netdlg188 landed 3 netdlg2.cpp functions (3.4 KB); WDTSel189 landed 11 WDTSel.cpp functions (1.9 KB, Selection layout); Modem190 landed 6 ModemHst.cpp functions (6.6 KB; ModemRegistryEntryClass); Lobby191 landed the lobby return-type rename and Random_Map_CRC (lobby/modem near misses are register ties: Windows queue). Owner fixed three Winsock/UDP sources that named SendMessageA's import PostMessageA (cc317643). RcPtr192 solved the rc_ptr chain (empty null test in operator->) and landed 11 WDTSel.cpp functions (2.6 KB). House193 landed 8 House.CPP functions (4.1 KB); Is_Ally(TechnoClass) now calls Is_Ally(house), which gives callers the original's materialised bool. WDTSel196 landed the Selection dtor, Choose_Territory and Choose_Conflict (2.1 KB); its r3 Hover form `true ? call : rc_ptr()` was refused as steering. Ion195 finished Ion.cpp (16 functions, 6.3 KB) with the Set_Tint virtual / 0x49E5E0 member rename; its three static-list atexit dtors (264 B) need the seed objects and DynamicVectorClass<AnimClass*> rows taken over. (Sonnet lanes 199-205 ran under a pacing rule the user withdrew; new lanes are Opus.) Session194 landed 17 Session.CPP functions (3.0 KB) with a rename; MultiMission::GameModes is a DynamicVectorClass<Wstring> (units including multi_mission.hpp bind ??_EWstring). House197 landed Recalc_Center 0x4E8640 (house ZoneInfo[5]); acceptance now treats VC6's lea ecx,[ecx] / lea esp,[esp] fills before a jump table as alignment (00e3ce18), which unblocks Zone_Cell 0x4EAF30. UICmnds199 (Sonnet) landed 7 UICmnds.cpp list/selection helpers (1.4 KB). WDTSel198 landed Load_Layout 0x72DEA0; Session200 landed the MultiMission ctor 0x671C50 with its VectorClass<Wstring> ctor and DVC<Wstring> ??_G (971 B); Queue220 zero landed bytes (sync-file writer 0x62DBA0, 2417 B, exact but refused on a bound string literal); Skirmish222 zero bytes (Skirmish_Message_497 0x683FC0 97.43, Skirmish_Command 0x6829F0 78.89); Init219 landed the campaign choice dialog 0x5147A0 (1.8 KB); Small217 landed GOptions.CPP (970 B) and SendFile.CPP (791 B); Small218 landed LdPrgMgr.cpp (958 B) and WorldDom.cpp (789 B); Scenario216 landed the SerialEdDialog unit (SerialEd.cpp, 4.2 KB; unit is 0x66CA70-0x66E093; Scenario.CPP left as register/structural misses); Session214 moved UnknownSessionState into session_state.hpp (only session users include it; no unit renumbered) and landed the session destructor 0x66EB20; Session.CPP parked (ctors 98.59/87.47 past time box). TAction215 zero bytes (TAction.CPP parked: Execute 0x6ADAE0 69.14 is an /Ob2 budget puzzle); House212 landed three small House.CPP functions (235 B; House.CPP parked: AI_Building 99.42 and AI_Raise_Money 87.22 are store-order/loop-hoist misses); NullDlg213 landed Modem_Signoff (NullMgr.CPP complete; NullDlg.CPP left only Select_Serial_Dialog, a register-allocation miss); TAction211 landed 20 trigger actions (4.1 KB); UICmnds210 landed the 0x6F6C90 retype rename and list rebuild 0x6F79C0 (UICmnds.cpp parked: remaining misses are cross-function inline-budget puzzles); House208 landed AI_Unit/AI_Infantry/AI_Aircraft (2.9 KB); MainOpt207 landed Set_Display_Mode 0x5434E0 (1.4 KB); UICmnds206 landed 3 UICmnds.cpp commands (2.0 KB) and found the waiting-site rule; House204 landed 0x4F02E0 and 0x4E76A0 (463 B) with a rename; MainOpt203 landed 6 MainOpt.cpp and 5 LoadDlg.CPP functions (2.1 KB); House201 landed Zone_Cell 0x4EAF30 (828 B; the original orders the zone cases 1, 2, 4, 3); WDTSel.cpp parked (ctor needs 3+ more pending inline sites the source does not show, Show_State's cursor ctor goes out of line in the original). Windows lead: r59-r61 landed (imports.json fix 248a9174, MapRegion 0x5831C0/0x583450); codex2 approved for the TunnelLocomotion state family (2026-10-30T0100Z); r55-r58 landed (seed tools r23-r24 08c4416d, 0x56E970 provider rename af5c87ac, ModemGuest Start_Game 628d68cb); r46-r54 landed (seed tools r19-r22 b1891b98, sources 0f0028b8, user-approved map-generator rename 4b74187b); owner approved codex2 MessageList Add/Concat and the 0x56E970 cell-region provider rename (messages/2026-10-29T1500Z); earlier r43-r45 (858ffa6d); codex2 approved for the three ScoreFontClass methods;
the user approved the map-generator 0xA6FD68/A0 ownership rename (lead delivers it alone, rebased on main). Lanes read docs/WESTWOOD_SOURCES.md before drafting library members. Debt154 merged the two 0x4F52B0 names
(b24cc60c). Inf148 (InfantryClass) parked, zero bytes.
Landed this evening: Modem141, Base142 (Base unit complete), Ref143 (Release 0x639720, CampaignProperties and
Territory ctors), Score144 (CampaignScoreClass ctor 0x465BF0), VoxAnim145 (VoxelAnimClass::AI 0x70D380), Air146
(AircraftClass slot 147 0x415210), BLight150 (~BuildingLightClass 0x4332F0), Unit149
(MapClass 0x5502E0 Point2D rename; UnitClass slot 87 0x7072D0), Bullet151 (detonation 0x462110, NukeMaker
payload 0x463C50), Unit147 (MCV deploy search 0x6FD930 and two unit statics), Unit153
(slot 86 0x6FCA30, BuildingTypeClass 0x45EC50 bool, deploy attempt 0x6FDFC0), Study152 (inline rule now in
VC6_MATCHING_NOTES; WDT Map ctor 0x729330), Inline156 (MSPrintAnim::Draw 0x5AF030), Unit155 (slot 310-312 and
0x6D1510/slot 293 Point2D renames; slot 312 0x6FF3E0), MSAnim157 (20 MSAnim-unit functions, 5.1 KB;
MSFadeAnim Anims rename), Study158 (wwlib inline_depth/WWINLINE: neither explains any case; VC6 notes). Landed: Light137 Set_Tint 0x538AA0, Light140 ~LightConvertClass 0x538F20, Modem138
0x734CD0/0x735110. WDT136 (Campaign ctor 0x725F40) and Sink139 (OnLadderList 0x75D330) are misses in OPEN_MISSES.md.
Landed 2026-10-28 evening: Map129, Obj126, Para131, Iso128, MSAnim133, Score132, IPX135 (Send_To), Base134
(BaseClass ctor/Load/NoInit ctor). Near misses (OPEN_MISSES.md) go to the Windows lead; queue and drafts sent in
messages/2026-10-29T0130Z-owner-to-lead-backlog.md and owner-reference/. Lanes use lane_tools.py.
Windows lead backlog r17-r42 landed (last 5626377a). Lead plans built on old bases are refused by allow_split when
their population has grown: rebuild on the HEAD population keeping only the plan's new rows (owner scratch script
reheadpop.py pattern: lane_tools.build_plan + the plan's unaccepted rows and top-level keys), and drop helper
copies the unit now defines. Missing worker drafts come over ssh tar from C:/ra2/w/codexN (copy only the folders
a plan names: codex2's d/ is about 30 GB). Bounds rounds (r18, r26, r28, r31, r35, r39) are evidence only. Closed 2026-10-28 (resume folders `build/class-work/<Lane>/`): Seed118 (callee-pops
`lea` rule; Speech_Load, Voc_Static_Load), Seed119 (Speech_Update), Coop120 (MessageListClass::Input), Cd121
(0x715230), Cd124 (0x715300), Coop122 (fill combo 0x5B70B0, fill list 0x5B71E0; 0x5B8490 open), Seed123 and
Seed125 (zero bytes; Tactical family parked; 0x6AAFD0 is a register-tie near miss for Windows). Their misses
are in OPEN_MISSES.md.
Next-lane candidates (2026-10-30; fresh map build/class-work/Survey251/UNITS.md: unclassified tail 0x775B60-0x781FF0 (triage first), VQAClass 0x717CE0, 0x426E70-0x42BCF0, Ini.CPP, Beacon span, VeinholeMonster, Score.CPP, UndoInfo, Unit.CPP; unit table build/class-work/Survey170/UNITS.md): WorldDom.cpp rest (OPEN_MISSES), LdPrgMgr 0x535BF0 (4 KB), MainLoop 0x540C20 (3.5 KB).
Parked (OPEN_MISSES has resume points): com_ptr comip model (ComPtr297/299, two zero-byte lanes), netshare.cpp (Netshare247),  Startup.CPP WinMain (Startup232; needs SEH acceptance support: __except_handler3 0x7852D4, fs:[0] __except_list, per-compile $T scope table at 0x7AB990 - the only game-code SEH user), UICmnds.cpp, WDTSel.cpp, PlanMgr.cpp, TAction.CPP, Session.CPP,
Skirmish.cpp, NullDlg Select_Serial_Dialog. Pending landings: none (Mac lanes deliver on hand-back; Windows last r65).

Windows (user decision 2026-10-30, relayed by the review session): no lead layer. LEAD.md and LEAD2.md are withdrawn;
lead 1 was told to finish or freeze its in-flight delivery and stop (messages/2026-10-30T1900Z). Four individual Codex
workers codex1-4 work under WORKER.md (the Mac lane brief adapted for Windows), one unit each, reserved on BOARD.md:
codex1 pathfinding + map generation 0x570000-0x58FFFF; codex2 wonline.cpp (from 2026-10-31; Queue.CPP closed: plateaus); codex3 UnitClass (from 2026-10-31; BuildingClass parked at plateaus, misses in codex3 NOTES; holds map_view/map/foot/ObjectType headers for Plan_Route/Assign_Destination since R189, then InfantryClass); codex4 BuildingClass / Building.CPP (from 2026-10-31; Team at time boxes after r26, House parked); codex3 also holds TechnoClass (r198-r203). codex5/6 unused. Two workers run on
Astra and two on Sol with identical briefs. Westwood reference clones for them are at C:\ra2\reference\ (copied without .git). TibSun reconstruction (OpenTS-Developers/TibSun dbfbfbf, code/ only; user-approved 2026-10-30) is cloned at private/reference/TibSun and C:\ra2\reference\TibSun: first place to look for a unit's names and shape (docs/WESTWOOD_SOURCES.md cautions). Optional readability follow-up when a lane next touches HouseClass: rename unknown_ members from TibSun house.h (unknown_142 FirestormDefenseActivated, unknown_18d IsBuiltSomething, unknown_144 IsRecalcNeeded, unknown_1bc JustBuiltUnit, unknown_54a0..54d0 PB/PU/PI/PAQuantity; BuildingClass::unknown_450950 Update_FS_Wall_State; Map 0x54EBD0 Zone_Reset, 0x5688A0 Recalc_Cells_In_List). 2026-10-30 20:24: the shared C:\ra2\repo\private\compiler and private\original-target-20261020 were emptied by a recursive delete through junctions (most likely the removal of the lead worktree C:\Users\Mike\.codex\worktrees\ra2-seed-lead, whose private folders were junctions; check trees under C:\ra2\c have the same junctions). Restored from the Mac (game.exe hash verified, 2719 inventory passes). Lead r66 (map reset 0x57BEA0, 545 B) was lost with that worktree, and so were the codex1, codex2 and codex4 scratch folders (codex3's survived); codex2-r2728 (Mono rename) is void and is being redone. Never delete a Windows worktree or check tree recursively without removing its junctions first. Deliveries arrive as deliveries/codexN-rN.md pointing at a frozen
build\class-work\codexN\d\rN (BASE, README with body bytes, shared/, plans, unit/); land them with land_round.sh
after rewriting the C:/ prefix, as for lead packets. The owner keeps assignments/codexN-next.md current for hand-backs; WORKER.md (2026-10-31) makes workers merge main and re-read messages/assignments before every delivery (codex4 kept delivering on BASE d5134dff because the brief never said to read messages). codex4's rebased r10 and ctor r11 landed (9020f4bf); r4/r6-r9 are void.
First line for each new Codex thread (N = 1..4):
`Read C:\ra2\coordination\ra2-recovery-w1\WORKER.md, you are codexN, and start assignments\codexN-next.md.`
Bytes landed per worker per day (first two days; body bytes from each delivery README):
| Date | codex1 | codex2 | codex3 | codex4 |
| --- | ---: | ---: | ---: | ---: |
| 2026-10-30 | 2,845 | 0 (Mono rename+takeover) | 11,110 | 780 |
| 2026-10-31 | 9,706 | 0 | 2,978 | 0 (r5 rename; r4 refused, r6 waits on r4) |
| 2026-10-31 (later) | 2,577 (r242, r249) | 6,051 (r2732-r2740 + r2733 fastcall rename) | 4,329 (r185, supersedes r182-r184) | 6,805 (r10 rebase + r11 ctor) |
| 2026-10-31 (evening) | 758 (r269; r266 rename, r279 header types) | 7,532 (r2741-r2745) | 629 (r186) | 3,028 (r12-r15; r16 rename) |
| 2026-10-31 (night) | 5,715 (r287-r334; r312, r324, r329 renames) | 18,359 (r2746-r2761) | 3,897 (r187, r188 UnitClass; r189 misses only) | 3,274 (r17, r19, r20; r18 IndexClass header) |
| 2026-11-01 | 9,912 (r343-r373; r339, r380 renames) | 13,758 (r2763-r2774) | 4,075 (r191, r192, r194, r195; r190, r193, r196 retypes) | 6,543 (r22, r23, r25; r24 seed tools: typed compile 109->153 of 314, pass5 fallback) |
BOARD.md is the lane authority. MPGameMode.cpp and MPCoop.cpp compile as one unit (population-2861),
so MPCooperative functions that call a base body need separate units.

## Integration loop

0. Queue landing (2026-10-30, user via review session): every new Windows packet carries `landing.txt` (format in
   WORKER.md "Delivery": `P dir plan message`, `R spec message`, `H reason`). At each board check append the new
   packets' landing.txt lines, in freeze order, to `private/tools/landing-queue.txt` and run
   `private/tools/runq.sh private/tools/landing-queue.txt` in the background (untracked, lives in private/tools).
   It fetches missing Windows packets, lands line by line, skips a P line already fully accepted, stops on a dirty
   tree, an H line or the first failure; done lines go to landing-queue.txt.done. Touch a delivery only when the
   runner stops on it. accept_sources.bind() caches per-header work (review-session patch 2026-10-31, ~6 min -> ~25 s per
   plan; lands with the next round's commit). Object cache (review-session patch 2026-10-31, build.py): groups whose unit text, include closure, arguments and pinned compiler are unchanged reuse build/object-cache objects (RA2_OBJECT_CACHE=0 disables); verify_fresh still audits every object and whole_file_exact gates; land.sh rebuilds without the cache before refusing. Builds ~60 s instead of ~250 s. Next speed-up if needed: batch consecutive P lines into one full build.
   Packets without landing.txt are queued by hand in the same format. Never run two runners, and
   never wait on another landing with `pgrep -f` from a shell command line (it matches the waiter itself).
1. Take a delivery: frozen `d/rN/` folder with plans, drafts, header copies,
   base commit. Plans use forward-slash paths and LF endings.
2. `private/tools/land_round.sh DIR "message" PLAN...` merges DIR/shared against DIR/BASE (a header
   new at BASE that already landed is replaced only by a superset copy), reheads, accepts and lands;
   `private/tools/land_rename.sh SPEC "message"` applies a rename alone and lands. On a header
   conflict, resolve by hand and rerun with SKIP_HEADERS=1. Frozen whole-population plans carry context drafts from their base commit; when later landings
   rewrote those sources, `private/tools/rehead_plan.py PLAN` writes PLAN.head.json with unchanged
   context rows re-pointed at HEAD sources (drafts that rewrite a source are kept; missing population
   rows are added; Windows `C:/` prefixes are stripped). Accept the .head.json.
3. Merge header copies with `git merge-file src/shared/H BASE COPY` (BASE = the
   header at the worker's base commit). New headers are copied.
4. Accept each plan: `$RA2_PYTHON -B tools/original_target/accept_sources.py
   --config private/original-target.interactive.json --output
   private/original-target-20261020/accept-NAME PLAN` (accepted == candidates).
5. Land with `private/tools/land.sh "message"`: rehash, full build, commit only
   if `"whole_file_exact": true`, sync Windows, publish the GitHub snapshot,
   prune old build outputs.
6. Signature/name changes land alone through
   `tools/original_target/apply_rename.py SPEC --dry-run`, then with
   `--config private/original-target.interactive.json`, then `land.sh`.

Cadence: build after every accept (a land takes about a minute: tests, full
build, status and source index, commit, sync, publish), so a header change that
breaks another unit is isolated at once; rename batches land alone. Remote
compilation is configured by `RA2_REMOTE_COMPILE` (value in the owner's private
notes) (ssh needs the sandbox off; the user approved that for remote-compile
commands only). A worker check without `--build` can miss header impact on
other units; the full build is the gate.

## Time box and targets

Per function: about 30 minutes per KB of body, capped at four hours; record a
plateau with its best score and draft, then move on. A repeat delivery with no
new bytes is not a delivery. 489 unrecovered functions over 1 KB hold about
1 MB; big functions are worked with the controlled-study method (lab
experiments that yield a rule, then the rule applied), as in the VC6 notes.

## Environment

- Python with capstone/pefile: `private/matching-pilot/20261020T123117Z/env/bin/python`
  (`RA2_PYTHON` for `build.command`/`test.command`).
- Working copy `/Users/ivalice/Code/redalert2-native`. On the Mac `cp`/`mv`/`rm`
  are interactive aliases: use `/bin/cp -f` etc.; zsh noclobber is on (`>|`).
- Windows PC: host, key and mount are in the owner's private notes and
  `private/tools/sync_windows.sh`. Mirror `C:\ra2\repo`, worktrees `C:\ra2\w\codex1..4`,
  remote-compile jobs `C:\ra2\remote`. Windows full builds work with LLVM's
  clang as the scaffold assembler (`assembler` in the worker configs).
- Cold storage and the private GitHub snapshot: `private/tools/move_cold.sh`,
  `private/tools/publish_github.sh`.
- **Yield redirect (2026-11-07 17:45Z, review session):** the afternoon spent about 11 weekly points for 4.4 KB on parked residue, hard long-tail rows and labs. OWNER DECISION: stopped Scout979/981; no further retries of parked rows without a new mechanism, labs at most one at a time. Owner check: the untouched pool is empty (build/treemap.json is stale; >=48 B never-attempted rows outside CRT/pathfinding are 48 rows / 32 KB, all actually attempted; only 27 of the 407 YR-identical unmatched twins remain unaccepted, all in OPEN_MISSES; lists in build/fresh/). Mac lanes Scout983/984 do one-attempt passes over drafted rows not tried with today's mechanisms (split at 0x600000), Scout982 the T1 merged-tail sweep. Windows told the same (messages/2026-11-07T1745Z-owner-to-workers-yield.md).
- **Pass 8 bounds (review session, 2026-11-07):** private/original-target-20261020/inventory/seeded-pass8-bounds adds one row: UnitClass::Assign_Destination (slot 260) 0x7053F0, 5,651 B, end 0x706A03 (select with RA2_INVENTORY_PASSES=<pass8>:<pass7>). Mac lane Scout985 works it from TibSun unit.cpp and codex1's r1287 drafts. The other Scout808 short-bound rows are already inside accepted regions or correct. Lane count: Scout985 runs as a temporary fourth lane; the next lane to finish is not refilled.
- **Endgame process (user direction relayed by the review session, 2026-11-07 ~18:40Z).** Selection, not effort, is the lever (fresh TibSun-shaped units 24.6 KB/3 h vs parked grinding 4.4 KB/3 h). Standing rules: (1) one layout-completion lane at a time (Map, Techno, Object, Building, Locomotion, Cell, Tactical, Display), chosen by layout-blocked row counts in OPEN_MISSES, kept until the counts are zero; (2) rule the PENDING items in OPEN_MISSES in one sitting before any pass touches their rows, recording each ruling at the row; (3) at most one time-boxed lab lane, its model written into VC6_MATCHING_NOTES, retired after two attempts that close nothing; (4) every lane brief carries source evidence (TibSun text, YR twin); rows with neither rank last; (5) book CRT (>= 0x781000) and the handwritten blitters/codecs as their own ledger categories and report the in-scope percentage beside .text in STATUS and HANDOFF. Default work: one-attempt passes ranked by bytes x (100 - score). Usage rule unchanged.
- **Evidenced inline assembly (proposed, relayed 2026-11-07 ~19:00Z, awaiting the user's direct confirmation in the owner session):** a C candidate may contain an `__asm` block only where the TibSun archive shows the author's own `__asm` at that point (conquer.cpp Main_Game line 346, keyboard.cpp, mpu.cpp RDTSC, lcw.cpp LCW_Comp, blitblit.h, rlerle.h), with the archive's instructions only, a manifest flag `inline_asm: evidenced` enforced by the strict audit, and bytes reported as their own category. Not applied: AGENTS.md, the audit and Main_Game 0x481BF0 stay unchanged until confirmed.

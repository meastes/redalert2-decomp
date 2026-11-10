# Open misses and debt

Resumable near misses, plateaus and type/name debt, with the lane folder (`build/class-work/<Lane>/`, ignored) that holds the draft. Moved out of HANDOFF.md 2026-10-28; edit freely as items close.

- CounterClass: HouseClass::~HouseClass calls 0x491C20, which is accepted as the
  `template class VectorClass<int>` destructor; an out-of-line ~CounterClass matches House
  but makes the VectorClass<int> unit emit an extra destructor (Clean45 spec/counter2.json).
- Duplicates left (Clean45 d/globals/README.md): unknown_a40d13 vs unknown_flag_a40d13 (same
  bool), class-typed globals declared in several headers (MainWindow, Houses, Infantry,
  TeamTypes, IsoTileTypes, ...), unknown_object_index_abff58 typed UnknownIndexClass in
  building.hpp but IndexClass elsewhere.
- RulesClass Sides 0x64BC10 needs DynamicVectorClass::ID with `Count()`, which makes
  142 explicit-instantiation units emit an unaccounted Count COMDAT.
- Display chain parked on register tie-breaks (Disp52 NOTES): RTacticalClass::Action 0x62FE30
  97.18, DisplayClass slot 48 0x49BB20 78.29 (needs a slot 46/48 + 0x6D8F60 rename and header
  moves listed there), 0x4991D0 49.4.
- Write_Scenario_INI 0x65F980 uses an inline accessor on PreviewClass (YRpp name; its member is
  `DSurface *ImageSurface`); no plain member form comes close (21-43), so the accessor stays as an
  inline split (AGENTS.md lists inline splits as normal iteration).
- Near misses of 96 or more, ranked with drafts and the remaining difference:
  `build/class-work/Close64/queue.md` (Close64 closed only Sidebar Draw_It; the rest are
  register/scheduling tie-breaks, negative results in its FINDINGS.md). Bound fixes found there:
  Clear_Scenario 0x65D370 body 1140, WideString Trim_Trailing 0x770230 body 246 (inventory 103).
  RulesClass::Process 0x6433A0 returns void (rename pending; HEAD says bool).
- UnitClass (Unit62 NOTES): Read_INI 0x706AE0 99.44, death 0x6FD3A0 99.33, damage 98.08;
  the 0x704A80 leaf replacement is approved.
- Units60 (NOTES): progress Draw_Player 0x61FC20 41.06 (the original keeps Draw_Name out of
  line), Shape/Flag/Text_Offset ~89.9, WinModem Read_From_Serial_Port 0x734B30 77.97,
  Wait_For_Serial_Write 71.07; Get_Modem_Result 0x734CD0 and 0x735110 not drafted.
- InfantryClass (Inf65 NOTES): 0x507170 99.37, 0x504BC0 98.41, 0x4FFB70 82.95; FootClass slot 54
  0x4C8220 86.96. Uncovered template members: DynamicVectorClass<PlanningNodeClass*> Delete
  0x61B350/0x61B390, DynamicVectorClass<TechnoTypeClass*>::Delete 0x6DFA70.
- ObjectClass leaves (Leaf67 NOTES): Bullet Draw 0x4610D0 98.91, Terrain slot67 0x6E3990 95.56,
  slot63 88.79, Overlay Write_INI 0x5DBA30 86.91, Veinhole 0x711E60 86.51 / 0x711D20 85.71,
  VoxelAnim ctor 85.64; BuildingLight slot67 0x433380 and AI 0x433970 have short inventory bounds.
- Handwritten assembly (not C; ledger category): XSurface::Fill_Rect(clip, rect, color) 0x7743C0,
  BlitTrans<uchar>::BlitForward 0x775980 (Surf66).
- Promo69 (NOTES) closed the recorded-exact list; still blocked: Audio_Stream_Open 0x407A90 99.69
  (64-bit max compare jb/ja order), Planning_Close_Loop 0x6164E0 98.46, MSEngine slots 4/5,
  VectorClass ctor 0x727040 (needs the WorldDominationTour::Campaign ctor 0x725F40 emitted).
- TechnoClass/FootClass (Foot68 NOTES): ctor 0x6C0CD0 99.66, 0x6C16F0 97.41, slot 220 0x6C9AF0
  97.65, 0x6C5270 96.38, slot 234 0x6C89C0 90.31 (int -> void with BuildingClass 0x44FB50),
  Foot slot 77 0x4C69F0 65.32 (body 1312 with jump and byte tables).
- Coord stand-ins (Study72 FINDINGS): UnknownVector3 0x41B630 is CoordStruct(int,int,int);
  CoordStruct::Set_00434820 is the UnknownCoord434820 forwarding constructor.
- Surfaces (Surf71, Surf77 NOTES; parked on register tie-breaks): Plot_Line 0x773F00 99.44,
  Draw_Shaded_Line 0x4AE9C0 66.71, slot 16 0x4ADE00 67.11 (fully decoded), slots 13-15 share its
  skeleton, Draw_Ellipse 22.71; Intersect lives in rect_intersect.hpp because xsurface.cpp must not
  see it (Draw_Line 0x773980 calls 0x41FDF0).
- Debt73 NOTES: slot 234 0x6C89C0 89.83 (budget), Clear_Scenario 94.63, Coord stand-in renames
  blocked until the Aircraft/BuildingLight callers that keep them out of line are recovered.
- Tiny74 NOTES: guarded class-static lists (88 B atexits) renumber other units' `_$E` symbols when
  the static is declared in a shared header (convert.hpp); the Map global 0x40D060 needs MouseClass's
  ctor out of line and dtor inline; Mark_All_Occupation_Bits (Mech/Teleport/Walk) 92.00.
- Big75 plateaus (NOTES): Set_Video_Mode 0x5434E0 93.32 (Set_Cursor zero stores), Allocate_Surfaces
  0x519500 68.2, TeamClass 0x6BA1A0 78.32, OwnerDraw 0x5DEFB0 66.4; Create_Units' callee 0x660B60 32.
- Seed76/Seed78 NOTES: WorldDom Faction_Name 0x7685A0 needs its four atexit thunks
  (0x768690-0x7686CF) as inventory rows; Temporal 0x6E2500/0x6E2610 need BuildingClass 0x44D380;
  misses Skirmish_Dialog 0x683BF0 98.72, RadBeam Start_Pass 0x635BA0 98.15, RadSite 0x637A80/0x637DC0
  ~96.9 (stack slot swap), LineTrail ctor 94.55. Guarded static lists live in holder structs in
  headers only their unit includes (a shared-header static renumbers other units' `_$E`).
- MapClass 0x55CEF0-0x562450 (Big86 NOTES/FINDINGS): 0x55DEF0 78.69 and its X/Y twin 0x55E410 76.67;
  two operator+ Cell constructors stay out of line on budget, and `else return changed;` folds to a
  constant where the original reloads the local. The other 11 family members wait for that rule.
- Plans can retire accepted regions they fully cover (`"retire": ["004d0020"]`, Tools91; used
  for 0x4CFFB0). 0xA3FA98 has two names (unknown_lobby_slots_a3fa98, unknown_player_slots_a3fa98).
  UICmnds 0x6F5B10 stays 98.55 after the slot 200 retype.
- Leaf92 (Leaf67 NOTES): VoxelAnim slot67 0x70CFC0 91.57 (draft Leaf67/w/va67k3.cpp, overlay hv/);
  BuildingLight slot67 0x433380 is 1510 B (ret 8 at 0x433963), AI 0x433970 is 1818 B; Trigger action
  0x6B2040 99.31 (one lea operand order, Seed90 w/t2/j1.cpp).
- Below 0x500000 (Seed110/Seed105/Seed104 NOTES): EventClass type-5 ctor 0x4B61F0 97.67, VQ audio
  close 0x411A60 92.41, 0x4763D0 94.0, Fly 0x4BCA00 86.96, BulletClass::Detach 0x461520 75.21 (Cell ctor
  0x42AD30 stays out of line in the original); not started: CCToolTip 0x46DFC0/0x46E250, 0x467A20,
  COM QueryInterface 0x49F710/0x4A6460, Aircraft 0x4141C0/0x418840.
- Symbol debt: manifests/symbols.json names 0x783810 `__strnicmp`, but it is strncmp; the real
  _strnicmp is 0x7858D0 (Coop108 evidence). Fixing it needs CDFileClass Set_Search_Drives 0x46FE70 to call
  strncmp and its population re-accepted with the new binding (a symbols-only edit fails the reference
  audit). FoggedObjectClass(BuildingClass *, bool) 0x4C0670 90.66 (Index109 w/f4c0670c.cpp).
- Best misses by lane: WarheadType Read_INI 0x7204E0 99.80, Sidebar Draw_It
  0x67CF80 99.43, TechnoType Load 0x6DE260 98.19 (cached-zero register),
  command registration 0x5173C0 76.7 (holds 47 destructors).
- MultiplayerGameMode/MessageListClass (Coop115 NOTES): Concat_Message 0x5B51C0 99.49, Add_Message
  0x5B4DA0 98.18, Input 0x5B56F0 81.55 (needs an inline Restack_Messages), INI getter 0x5B7840 43, fill
  combo 0x5B70B0/0x5B71E0 58.89 and register 0x5B8490 (inline budget keeps VectorClass ctor 0x5B98E0
  out of line in the original); 0x5B7CE0 blocked on CounterClass.
- Tactical projection family parked (Seed113, Seed114, Seed123 NOTES): 0x6A2870 82.14 and 0x6A27A0 73.24
  hinge on a dead store of the projected X at the lowest frame slot that no `int[2]`/struct layout reproduces
  (VC6 keeps only the highest element's store). The same shape blocks 0x6A29D0, 0x6A66B0, 0x6AA180, 0x6AA300,
  0x6AADD0, 0x6A92A0, 0x6A8560 (Seed125: X/256 dead store to the CellClass* slot at 0x6A8813). Untried: a references signature for 0x6A6800, an in-place TacticalProjection/Point2D member.
- Voc_Static_Save 0x714A90 74.12 (Seed118 w/voc2/save.cpp): register allocation only (-1 index in esi, node
  and result registers swapped); the callee-pops `lea` rule that fixed the loads does not apply.
- CD unit (Cd121, Cd124): Find_Disk_Drive 0x715090 85.61 (Cd121 dr/w_0_1.cpp, `i` wrongly at function scope);
  better-shaped Cd124 dr/x1.cpp 80.00 (shape 98.18, exact inner loop). Left: root/i/API-pointer register
  allocation (original esi/edi/ebx/ebp, GetDiskFreeSpaceA hoisted) and a `test al,al; setne al` tail after
  `CD().Force_Available` (untested: the virtual returns a 1-byte non-bool, a cd.hpp change touching its users).
  It inlines Drive_Info yet precedes it in population-2880; check emission order. Inventory debt: the function
  list splits 0x715230 at 0x715244 and 0x715300 at 0x715463 (last FindClose bytes; accepted with body_bytes
  201 and 369); the sweep/seed lists should drop 0x715244 and 0x715463.
- Tactical 0x6AAFD0 82.94 (Seed125 w/best_6aafd0.cpp, plan pl/t.json in population-2856, header overlays in
  hdr/shared: tactical.hpp declaration, rect.hpp Point2D::Unknown_006AC850 in-place difference): selected
  buildings' dashed target lines. Register/schedule ties only (b4/b0 load order, ctor X push register, a
  folded `lea` for `to += area; +2`, phase/vtable registers in the three draw calls), so Windows near-miss work.
- MultiplayerGameMode 0x5B8490 (1838 B) 61.28 (Coop122 w/r8490.cpp with hdr/; needs
  VECTOR_IMPLEMENT_DYNAMIC_INSERT_AFTER in the modes() 0x5B6C30 source). Shape is right: without the unit's
  LIST/INDEX_DECLARE_CONSTRUCTOR it is 71.06 at 100% shape, only stack slots differ, but ctor 0x5B6CD0 then
  drops to 74.15 (its `new CCINIClass` must call the List/Index ctors out of line while 0x5B8490's
  `INIClass ini;` inlines them), the same unit inline-budget problem as 0x5B7840. ABI debt: the draft
  const_casts to call non-const Create through a const & parameter (fix: const Create, 6 rows, or a non-const
  parameter, which renames register used by init_modes).
- TechnoClass slot 43 0x6C1830 (576 B) 98.30, 176/176 instructions (Techno127 w/best_6c1830.cpp, plan pl/t.json in
  population-2648): fire coordinate through Matrix3D. One scheduling tie: the original stores/fild's the turret
  int after `shr ecx,1; and ecx,0x1F` with its fmul after the second store. Untried: an inline TechnoClass member
  for the turret angle, another FacingClass accessor for +0x2E0. Windows near-miss work.
- ObjectClass slot 72 0x5D3060 98.29 (Obj126 misses/slot72_005d3060_98.29.cpp; signature `Rect unknown_slot72()`
  already right): register tie in the last overlap test (`add edi, edx` vs `add edx, edi`). Windows near-miss work.
- ObjectClass slot 73 0x5D31C0 32.41 (Obj126 misses/slot73_005d31c0_32.41.cpp): logic recovered; inline budget,
  the original calls Rect ctor 0x42BCD0 out of line inside all three Get_Frame_Rect expansions while Get_Frame,
  Is_Valid and the return Rect stay inline. Next: build the frame rects through a deeper header helper.
- CCToolTip::Show 0x46DFC0 98.95 (Tip130 best_show_0046dfc0.cpp, --symbol '?Show@CCToolTip'): two loads swapped
  (area X before Width in the no-tip branch). Windows near-miss work. CCToolTip::Debug_Print 0x46E250 60.92
  (best_debug_print_0046e250.cpp): register/stack-slot allocation in the text-box section.
- ParasiteClass::AI 0x606F50 98.10 (Para131 drafts/ParasiteClass_AI_00606f50.miss.cpp, inc/shared): needs the
  TechnoClass slot 223 rename to `int (CoordStruct const *, float)` (5 populations) first, then one scheduling
  tie (`add ebx,-0x3FFF` before the Random2Class call). Windows near-miss work.
- MSPrintAnim::Draw 0x5AF030 (MSAnim133 drafts/MSPrintAnim_Draw_005af030.cpp): byte-exact alone, but in
  population-2658 it expands Intersect inline because MSBinkAnim::Draw includes rect_intersect.hpp earlier in
  the unit; the original calls 0x41FDF0 out of line at 0x5ACC73, 0x5AD2D3, 0x5AD777, 0x5AF04D, 0x5AF50D while
  other sites expand an inline (Rect ctor 0x42BCD0 calls). Needs a rect.hpp/rect_intersect.hpp design (the
  expanding sites likely use a different inline). Symbol ?Draw@MSPrintAnim@@UAEXPAVSurface@@PBVRect@@@Z.
- Stale 0x4F52B0 manglings left in reference tables after Debt154 (harmless, no source user): two truncated @ref
  lines `?Unknown_004F52B0@HouseClass@@` in BuildingClass 0x443BA0 and 0x4519D0, and `?unknown_func_4f52b0@
  HouseClass@@QAEHXZ` (int return) rows.
- ScoreFontClass Print_Char 0x667B60 98.89, Print 0x667C70 99.11, Char_Pixel_Width 0x667AA0 98.28 (Score132
  misses/): one shared blocker, the char-index clamp's first test is `add eax,-0x21; test eax,eax; ja` (unsigned)
  where every draft gives `jg`; unsigned casts break the reuse of `ch - '!'`. Untried: OEM output char types, an
  inline helper taking unsigned, option variants. Windows near-miss work.
- IPXGlobalConnClass slot 17 0x524870 98.50 (IPX135 drafts/IPXGlobalConnClass_unknown_slot17_00524870.miss.cpp
  with drafts/ipx_global_conn.slot17.hpp): really `void unknown_slot17(unsigned long age)` (rename spec needed),
  one swapped load pair at +0x95 (original reads rec->ReceiveTime before age). Windows near-miss work. The
  `memset(&header->unknown_08, ...)` rule that fixed Send_To may lift IPXConnClass::Send_To 0x523D90 (52.7).
- CNetUtilEventSink::OnLadderList 0x75D330 (2195 B) 87.38, shape 99.67, 610/610 (Sink139 v/best.cpp; header overlay
  inc/shared/wol_sink.hpp built by mkhdr.py adds codex3 r14 declarations HEAD lacks; scores need --symbol and
  --include). Only the opening differs (original keeps the normalized list pointer in ebx). The structurally
  closer v/a1.cpp (74.53) swaps ebx/ebp (list vs cached SendMessageA) throughout. Windows near-miss work.
- WorldDominationTour::Campaign ctor 0x725F40 (914 B; not WDTState) 77.30 on HEAD headers (WDT136 v/c.cpp,
  --include inc); 84.47 (v/F_q.cpp, --include incopF) only with rc_ptr::operator-> written as a null-checked
  conditional and a WDTState Territory_List() accessor, a header change every rc_ptr user must be checked
  against. Left: the original does not fold properties->TheWDTState-> in the conflict loop, and an edi/ebp swap
  in the INI tail. VectorClass<rc_ptr<Conflict>> ctor 0x727040 is exact when emitted from the ctor's source and
  lands with it (check its ??_E COMDAT across the population).
- CampaignScoreClass::Presentation 0x466A50 (1956 B) 98.98, shape 100, 586/586 (Score144
  misses/CampaignScoreClass_Presentation_00466a50.cpp with misses/shared/campaign_score.hpp; symbol and include in
  Score144 NOTES): only the aborted (0x24) branch swaps the cached GetDlgItem/EnableWindow registers (edi/esi).
  Untried: the player-removal loop as a helper, an inline 0x24 branch, for(;;)/do-while main loop. Windows
  near-miss work. CampaignEndScoreClass 0x467A20 not started.
- WorldDominationTour::Map ctor 0x729330 (real extent 179 B, inventory cuts at a noreturn call) 74.00 (Ref143
  miss/map_ctor_729330.cpp with miss/wdt_map.hpp): the original calls VectorClass<rc_ptr<Territory>> ctor
  0x72BB10 out of line; VC6 inlines it here (like the Campaign ctor's vector), probably the unit's inline budget.
  Needs rows 0x729330 and 0x72BB10, body_bytes 179, and an @ref for ":" at 0x83C55C.
- VoxelAnimClass (VoxAnim145; the rest of the unit is recovered): slot 67 0x70CFC0 92.37 (w/s67_e.cpp with hv/:
  virtual unknown_slot67(int, int), unknown_f4 HouseClass*), raised.Z recomputed from esi in the original vs an
  `inc eax` reuse here; ctor 0x70C800 85.37 (w/c_0.cpp), cached-zero ebx kept through the meteor path (Study37
  pattern). Random_Pick (id_source.hpp) is worth trying wherever the original adds a random range result last.
- AircraftClass (Air146 best/, hdr/shared overlay; NOTES has the symbols): 0x418F10 99.21 (dest.Y load order),
  0x41B6E0 97.14 (pitch helper, 2-byte non-POD direction return; lands only with slot 221 0x415790, not started),
  radio slot 95 0x418840 93.01 (case 18 slot116 vptr register), render slot 67 0x4141C0 90.30 (Head_To_Coord copy).
  Not started: 0x416C20 (Air63 85.93), 0x4178A0, 0x4185B0, 0x4198B0, 0x416010 (no inventory row; tail jump of
  0x415FF0). Rule: an identical tail written in both the branch and after the if/else is merged by VC6 and gives
  the original's registers (slot 147).
- InfantryClass own members parked (Inf148, zero bytes; score drafts inside the whole unit, standalone scores
  mislead because the unit inlines later helpers): slot 87 0x504120 65.59 (Inf65 w/504120_a.cpp; constant 1 kept
  in edi/ebp only on part of the function), slot 86 0x4FFB70 83.76 (w/f2.cpp; the original places the post code
  between the NotHuman block and the switch), slot 67 0x500550 62.78 (w/p0.cpp, still has dead Map_Cell_At calls),
  slot 260 0x501CE0 70.74 (Cell ctor 0x42AD30 out of line: inline budget spent earlier), slot 101 0x503190 77.82,
  slot 93 0x500AA0 drafts stale. Needs a controlled study of partial-function constant registers first.
- BuildingLightClass (BLight150 best/, NOTES): ctor 0x432FC0 73.59 (96.54 with UnknownCoord434820 forced out of
  line: /Ob2 budget inlines the first 0x434820 site, every natural extra cost pushes the second out instead);
  slot 67 0x433380 54.51 fully decoded (inline pattern of operator- 0x4348F0 / 0x41B630 per site in NOTES, and
  an aligned frame from the `double angle` local); AI 0x433970 not started. COMDAT CoordStruct::operator-
  0x4348F0 lands with whichever of slot 67/AI first calls it out of line.
- UnitClass group 2 (Unit149 w/, NOTES): slot 28 What_Action 0x703BD0 56.84 (block layout: the DeploysInto==0
  block sits after the 4F52B0/action==7 body; needs shared declarations for 0x40DBD0 and 0x614B50, now local to
  Infantry 0x505390), slot 182 0x704730 59.71 (this/facing edi/ebp swap, frame 0x38 vs 0x34). Not drafted:
  slot 131 Mission_Harvest 0x7025A0 (seed s7025a0.cpp), slot 101 0x703040, slot 137 0x701580, 0x707F60.
  Slot 87's ad0488/ad04c0/ad0588 externs and the 0x79B628/0x79B630 facing constants still want a shared header.
- BulletClass shrapnel 0x462C50 (2757+11 B, ret at 0x463714; plan needs body_bytes) 49.25 (Bullet151
  best/s462c50_49.25.cpp with hdr2/ inline BulletVelocity API; codex1 66.76): the targeted loop calls the four
  Length helpers out of line, the later random loop expands all but XY().Length; waits on Study152. AI 0x45F710
  not started. Score Bullet drafts inside the whole unit (Bullet151 mkwhole.py).
- UnitClass group 1 (Unit147 w/, NOTES): slot 86 0x6FCA30 98.08 (crate 0x5502E0 call registers; retry with the
  new Point2D(1, 1) argument), idle 0x6FBF40 96.02 (cell sum operand order), slot 67 Draw_It 0x700E70 84.52
  (frame overlap; needs slot 310/311 `void (int, int, Rect, int)` and TechnoClass::unknown_6cc020), slot 312
  0x6FF3E0 66.67 (needs a rename spec), slot 93 0x6FE610 codex4 draft does not compile and has a comma-expression
  steering construct. Not drafted: 0x6FDFC0, 0x6FF690, 0x7005B0, 0x6FAA30. Cell::unknown_42add0 is an inline
  member standing for 0x42ADD0 (naming hypothesis). Unit statics 0xAD0488/0xAD04C0/0xAD057C are the header
  statics unknown_geometry_k/_l/_j.
- UnitClass remainder (Unit153 NOTES): 0x707F60's 1598 B inventory bound is wrong (the body jumps to 0x708AF0,
  0x709536, 0x70955C; ~11 fragments to 0x709790, about 6 KB): fix the bound before drafting (seed/00707f60).
  Tube walk 0x6FAA30 (1730 B) layout and math recovered, blocked on typing 0x4348F0/0x41B780/0x41B630 as
  CoordStruct helpers (HEAD has UnknownVector3). Slots 310 0x6FF690 and 311 0x7005B0 wait on the 310/311/312
  signature rename (Unit147 hdr/).
- Inline-budget cases after Study152 (rule now in VC6_MATCHING_NOTES): BuildingLight ctor 0x432FC0 gets the
  original call pattern by typing unknown_a0/unknown_ac as UnknownCoord434820 (Coord_Along_Facing building one;
  0x4341D0 stays exact) but the init-list copies then put zero in eax not edi (37.69): find the init-list
  spelling. MultiplayerGameMode 0x5B6CD0/0x5B8490/0x5B7840: `{ Invalidate_Message_Digest(); }` in the CCINIClass
  ctor reproduces the pattern but breaks other units (DIR32 operand boundary), so not the original spelling.
  MSPrintAnim::Draw 0x5AF030: one more pending inline site later in Draw, or a depth-3 Intersect, gives the
  original call; untested a two-level Rect::Intersect member chain (rect.hpp, whole-tree check). The Campaign ctor
  0x725F40 is not an inlining problem (folding/registers, WDT136).
- After Inline156 (NOTES, drafts in build/class-work/Inline156/): MSPrintAnim::Draw landed. Bullet shrapnel 0x462C50
  53.52 (bul/v/best_53.52.cpp with bul/inc2): the inline call pattern is solved by routing Coord copies through an
  inline by-value accessor (lab: free Coord_Of_462c50; really an ObjectClass member) and the random loop's cell
  through Map_Cell(cell); left is the count prefix (esi spill, Coord copied before Owner->Center_Coord) and a frame
  8 bytes too big, Windows near-miss work. BuildingLight ctor 0x432FC0: with a UnknownCoord434820 local in
  0x4341D0 (bl/v/f2.cpp, stays exact) the ctor reaches 87.01 but keeps owner in edi instead of rereading [ebp+8].
  The other out-of-line 0x41FDF0 call at 0x5AF50D is in an unrecovered MSPrintAnim function 0x5AF210-0x5AF790.
- UnitClass drawing family (Unit155 drafts/, NOTES): slot 311 0x7005B0 87.08 (slot311_7005b0.cpp with hdr311/:
  needs an inline UnknownObjectPair::Is_Loaded() in object_type.hpp and `Matrix3D __fastcall
  unknown_voxel_matrix_717f90()`; left are load scheduling and a zero kept in ebx into slot 246's zero args);
  Draw_It 0x700E70 85.75 (draw_it_700e70.cpp: frame 0x48 vs 0x40, the original shares one slot between the
  angle double and the projected CoordStruct; still carries `int const &direction`/`ColorScheme *const &scheme`
  steering to replace); slot 310 0x6FF690 not drafted (seed does not compile; reuse slot 311's idioms).
- MSAnim unit (MSAnim157 NOTES): MSPrintAnim::Set_Rect 0x5AE7E0 (439 B) is byte-exact in the unit but refused
  ("Unsupported independent bound": Ghidra splits it at 0x5AE806 around a phantom 0x5AE808); needs a bounds row
  0x5AE7E0-0x5AE996 (caller 0x5AE752), then one row (src1/MSPrintAnim_Set_Rect_005ae7e0.cpp,
  ?Set_Rect@MSPrintAnim@@QAEXABVRect@@@Z). MSShapeAnim slot 4 0x5AC850 81.74 (v/s4_a.cpp; v/s4_y2.cpp 80.70 has
  the right inline pattern), register allocation only: compare with the exact MSFadeAnim slot 4. 0x5AF430 sits in
  seed population-88. Rule: VC6 defers code generation to the end of the unit under /Ob2, so inlines defined
  later in the unit expand into earlier functions.
- TerrainClass unit complete except (Terrain160 w/miss/, NOTES): slot 63 0x6E4430 88.79 (Offset_Rect/Rects_Overlap
  form; register allocation after the slot73 call), Read_INI 0x6E4260 80.21 (the original copies the cell into
  the shared local inside each branch from different registers; ours merges the store after the join). Both
  Windows near-miss work. Rules: an if/else on a file-level inline predicate keeps a flags ternary from being
  if-converted (slot 67); a by-value inline accessor gives one hoisted Coord copy per use (slot 86).
- Type-class readers (Types161 dr/, NOTES): WarheadTypeClass::Read_INI 0x7204E0 99.80 (Verses loop: the shared
  fstp [ebx] sits after the two strtok pushes in the original), TechnoTypeClass::Load 0x6DE260 99.64 (palette at
  point of use: shape 100, cached zero in ebx vs ebp), UnitTypeClass::Read_INI 0x70AB40 50.00 (shape 93.4, register
  assignment of this/ini/ID/art section differs throughout). Windows near-miss work.
- AnimClass unit (Anim162, zero bytes; NOTES, drafts/, overlays hv/ hy/): ctor 0x420110 95.68 (531/533 insns, frame
  right; Center_Coord inline in the ctor; 0x436DC0 is `void (CoordStruct const &, double, double, double,
  Vector3 const &, double)`; a free operator+ gives 98.40 but breaks accepted 0x420D90 at 77.67), landing spot
  0x4237B0 73.22 (stack slots, x/y in edi/ebx). Not started: AI 0x421710, draw 0x420E50, 0x423120 (codex1 drafts
  72.36/81.82/84.50 need porting). 0x42007B, 0x420A8E, 0x42151B are inventory fragments inside accepted regions.
- Left163 (NOTES, miss/): CellClass::Load 0x478CB0 91.12 in the population composite (plan pl/cell-t1.json 86/87;
  needs the VectorClass<FoggedObjectClass*> ctor specialization under auto_inline(off), an inline DVC ctor
  specialization, and the accepted noinit ctor 0x470680 rewritten as an init list (owner decision, still exact);
  left: the original keeps a second null test on the deleted map-table cell). CellClass ctor 0x470F10 72.45.
  HouseClass::AI is one function 0x4E4110..0x4E4EE7 (3536 B; inventory rows 0x4E4110 + 0x4E414C), a class-lane
  target of its own (raw seed 24.45). Inventory artifacts: TEventClass 0x6E6D9D is 3 NOPs before the accepted
  ??_G 0x6E6DA0; DynamicVectorClass<FoggedObjectClass *> lists 0x478CB0 as a vptr writer.
- TeamClass after Team165 (v/, v159/, NOTES; score with HD=hr and the 0x6BAA60 EXTRA in its sc.sh): GatherAtEnemy
  0x6BDAA0 95.67 (stack slots), 0x6BD240 93.13 (x87 add order), 0x6BCBB0 88.06 (coord copy during argument
  evaluation; needs HouseClass::unknown_4eec70), TMission_Load 0x6BB5F0 85.10 (transport register), 0x6BE010 76.32
  and 0x6BE440 65.81 (0x6BDD80 still inlined: one inline call short after the leader pick). Not drafted:
  0x6B88B0, Calc_Center 0x6B9610 (the original calls UnknownVector3::Length 0x41B780 in one loop and inlines it in
  the other: Length is inline in RA2, a header change touching EMPulse 0x4B4E30 and BuildingClass 0x445620),
  AI 0x6B7AD0. Type hypotheses in landed source: 0x6BC7B0 casts 0x6BCF70's result to ObjectClass *; 0x6B91C0 reads
  the stand-in Infantry elements as FootClass *. Inventory rows 0x6BBEE1 and 0x6BC565 are mid-function.
- HouseClass::AI 0x4E4110 (body 3544 B, not 3536: the two inventory rows miss 8 bytes) 99.32, shape 100, 1034/1034
  (House164 miss/HouseClass_AI_004e4110_99.32.cpp with miss/inc/; NOTES has the whole-unit scoring commands): two
  variables get ebp where the original has ebx (flag-home damage-loop counter, capacity local in the money check).
  Landing it needs a rename (TeamTypeClass::Create_One_Of 0x6BEC80 const), about eight HouseClass helper
  declarations, IUnknownHouseAI for +0x56CC, map_view members, and resolving ownership of 0x4F6F30/0x4F7CD0
  (accepted today under other sources; AI makes the House unit emit them). Windows near-miss work.
- Queue.CPP (population-466, 0x622FB0-0x62EAF0) and Event.cpp (population-2590) after Queue166 (NOTES, w/, hv/):
  Queue_AI 0x623770 91.78 (the original calls QueueClass<EventClass,128>::Next 0x62E9E0 out of line, accepted
  as seed FUN_0062e9e0 in population-42, so a plan must retire it; defining Next late pushes Clean_DoList inline
  instead), EventClass type-5 ctor 0x4B61F0 97.67. Not started: Compute_Game_CRC 0x629FA0 (924 B, maps onto Red
  Alert's), the unit statics 0x623210/0x623230/0x6232D0/0x623320/0x623370 (need data definitions and retiring five
  seeds), EventClass::Execute 0x4B65C0 (4994 B), Queue_AI_Multiplayer, Wait_For_Players, Execute_DoList,
  Send_Packets, Build_Send_Packet, Print_CRCs (917-5519 B), dialog code 0x626FE0, 0x626CB0, 0x627350.
- TechnoClass (Techno167 w/, NOTES): ctor 0x6C0CD0 99.66 (mov eax,0xa scheduled early), slot 220 Assign_Target
  0x6C9AF0 98.82 (mov ebp,esi early; inline Target_Legal), NoInit ctor 0x6C1F10 66.06 (exact only with four more
  pending inline sites after the vectors: no natural source yet), helper 0x6C3950 69.29, slot 65 0x6C3B30 28.57
  (decoded; inline budget). Not started: Take_Damage 0x6CDC40, AI 0x6C74C0, slot 66 0x6C2C40.
- Conquer.CPP (population-2425; little of Red Alert's CONQUER.CPP survives here): 0x481BF0 (780 B, the game-session
  loop) stores ESP/EBP and a code label (`lea eax,[0x481cd8]`) into 0x865C14/1C/18 -- evidenced handwritten
  assembly, a separate ledger category, not C. 0x482110 Service_Network_Handshake (2438 B, seed 22.78) needs the
  0xA40978 manager members, Unknown84E8D0 methods, session/packet layouts and retiring seed 0x482AA0 (atexit
  destructor of the function-static timer at 0x850D94): a layout-recovery lane.
- Queue.CPP after Queue168 (u-misses/, NOTES; hv/shared is ahead of main: rebase before resuming): 0x6279D0 83.46
  (save kept in cl and tested twice), 0x629220 82.05 (loop tail jg/jmp and shared epilogue), Process_Receive_Packet
  0x6265C0 66.27 (packet/net registers, one more local), response-time bars 0x626CB0 46.93 (registers). Not started:
  Add_Compressed_Events 0x627B60, Extract_Compressed_Events 0x6282D0, Execute_DoList 0x628880, 0x629290,
  Queue_AI_Multiplayer 0x623B00, Wait_For_Players 0x624C10, Print_CRCs 0x62A360 (11 KB), 0x62CF40, 0x62DBA0, the
  templates 0x62EA00/0x62EA40, Queue_AI 0x623770. Unit rules: ms_engine.hpp adds an initializer (use map.hpp's
  unknown_481fb0), display.hpp must precede map_view.hpp.
- TAction.CPP after TAction172 (w/, NOTES): show text 0x6B0440 92.86 (Rules pointer register), reveal zone 0x6B0840
  62.39 (needs map_view Unknown_0055AA50/0055A910; coordinate temporaries scheduling), reveal some 0x6B0670 43.97
  (original keeps a Cell(half, half) temporary slot), 0x6AFD80 not drafted (Seed90 58; needs the 0x41B630 chain),
  Execute 0x6ADAE0 (7.3 KB switch) not started. Stale inventory starts here: 0x6AFD46 is 0x6AFD50, 0x6B01A2 is
  0x6B01A0, 0x6B02F0 is two functions (0x6B02F0, 0x6B0360), 0x6B03D0/0x6B05FD/0x6B082B/0x6B0A59 are tails or padding.
- Init.CPP (population-2752) after Init174 (NOTES, w/; score drafts as w/pre.txt + draft): PlanningMode slot 5
  0x51B9B0 42.86 (the original returns a full-register 0/1; bool forms give setne), 0x516E70 97.62 (push 0 / xor cl,cl
  order in the inlined 0x517370 call), 0x513290 needs LoadOptionsClass::Unknown_0053C5C0 (Windows-owned class).
  Not started: 0x5127F0, 0x514EE0, 0x516900, 0x51A690, 0x515710, 0x51A330, 0x519500, 0x519E70, 0x515110, 0x5173C0,
  INIClass/CCINIClass ctors 0x51AD50/0x51ADE0 (emitted only with their callers). About 20 inventory extents in this
  range are wrong (0x5116A0 is about 4.4 KB); Init174's ext.py checks them.
- Session.CPP (population-329, 0x66E0A0-~0x674FFF, RA SESSION.CPP order; Session173 open/, NOTES): Create_Connections
  0x66EE50 99.09 (two cmp al,bl vs test al,al; needs open/owner_talk.hpp), Free_Scenario_Descriptions 0x6714B0 exact
  in the unit but needs a DynamicVectorClass<Wstring> GameModes member at MultiMission +0x1A4, which makes a
  multi_mission.hpp header-user population emit unaccounted COMDATs. 0x66FF90 + 0x670061 are one function split by
  the inventory (bound decision). Not started: ctor 0x66E380, dtor 0x66EB20, Read_MultiPlayer_Settings 0x66F3A0,
  0x6707D0, Read_Scenario_Descriptions 0x670C50, 0x671670, MultiMission ctor 0x671C50, 0x66E330. Lesson: acceptance
  binds references per candidate, so a draft needs @ref lines for what other drafts inline into it.
- Scenario.CPP (population-2709, 0x65B2C0-~0x663440; Scenario177 open/, NOTES): Wait_For_Players 0x65C520 90.40
  (shape 100; drop-loop register permutation), Multiplayer_Start_Waypoints 0x65FFF0 66.67, Scan_Place_Object 0x660B60
  51.74 (RA shape with file-static Clip_Move/Clip_Scatter; shape 91.97), NoInit ctor 0x65B780 64.00 (TTimerClass
  needs an empty NoInit ctor; TypeList DVC ctors must stay out of line: inline budget), Clear_Scenario 0x65D370 99.32,
  Fill_In_Data 0x65CDD0 93.73 (needs a RadarClass/Tactical slot 52 CoordStruct rename). 0x65D7EA and 0x661408 are
  tail chunks of accepted functions.
- NullDlg.CPP (population-293) / NullMgr.CPP (population-2691) after Null175 (NOTES): the serial dialog main loop
  0x5CDF00 (2567 B + jump table at 0x5CE904; the inventory start 0x5CDEFA is padding) needs stack dialog class
  layouts (PhoneEd 0x60D970, ModemGst 0x598E10/0x596010, SerialEd 0x66CA70) and helpers 0x5FF610/0x600120, and
  inlines TTimerClass::Time at some sites while calling 0x5CFDB0 (31 B, lands with it) at others. Init_Null_Modem
  0x5CEA30 is accepted in population-2402 under a stand-in class but belongs to population-293 (debt).
- House.CPP after House171 (miss/, NOTES; score inside the unit): 0x4F3F40 95.45 (index+base operand order),
  0x4E67A0 84.06 (inlined Is_Ally result kept as 0/1 in al; 0x4EB360 has the same pattern), House_Facing_Score
  0x4F02E0 81.82, Spend_Money 0x4E5280 76.61, All_Prerequisites_Available 0x4EF740 39.07. Not drafted: Flag_Attach
  0x4E76A0 (needs +0x5308 and Flag_Remove as AbstractClass *), 0x4F1E50/0x4F1FF0/0x4F2190 (return a DVC by value;
  VectorClass ctor 0x4F8900 is accepted under a seed name), 0x4E64F0, 0x4EAF30, 0x4EA1B0, 0x4EA4D0, the >800 B rest.
  Is_Human_Control is now the mode==0-first inline: recheck House164's AI draft with it. Type debt: Sell_Wall casts
  `(int)this` into building-type slot 33 (Cost_Of(HouseClass *) declared int); unknown_max_ahead_a3d560 is a
  file-level extern (ipx_manager.hpp has the other declaration; unknown_globals.hpp is the better home).
- Init.CPP after Init176 (w/, NOTES with true extents): Init_Bulk_Data 0x516900 82.35, best selected object 0x51A690
  60.34 (bit0 bool stored to a stack byte), Init_Theater 0x519E70 78.06, Allocate_Surfaces 0x519500 76.84; 0x514EE0
  writes session globals at widths that conflict with their declarations. Not started: 0x5134C0, 0x513080,
  0x516C40, 0x516F00, 0x5171D0, 0x515E70, 0x516560, 0x51A880, 0x5129C0, 0x5147A0, 0x5135F0, 0x5116A0, 0x5173C0.
  Rules: a parameterless function called with this-style object setup matches as __fastcall (as __cdecl VC6
  schedules the object-address lea/mov ecx after the pushes); a unit doing CCINIClass new/delete emits ??_GCCINIClass
  and ??_GGenericNode, which need ArtINI_init_0040de40.cpp's @ref block; queue.hpp's include chain ahead of 0x515710
  grows Delete_All_Objects by 64 bytes.
- CampScor.cpp (population-423) after CampScor180 (misses/, NOTES): end-screen dialog proc 0x467330 93.49 (shape
  99.20; ebp pushed right after the dialog-handler early return in the original), Presentation 0x466A50 98.98 (now as
  a whole-unit TU: misses/tu_...; use unknown_session_a3d298.Scores/.ScoreCount and controls_7d1484[i][5]; the
  ctor draft must also define DYNAMIC_DELETE_OBJECT, DYNAMIC_DELETE_INDEX and VECTOR_CLEAR to land it). Inventory
  rows 0x465D01, 0x465F96, 0x46622A, 0x466754, 0x4669E8, 0x46743A, 0x4676CF, 0x467963 are false entries.
- netshare.cpp (populations 2763/2769) after Netshare179 (misses/, NOTES; score with sc.sh -a against the whole
  unit): 0x5C67C0 91.87 (dialog handle register copy), 0x5CA540 56.30 (strength-reduced second loop), 0x5CB170
  52.86, 0x5CAE00 ~30. Blocked: 0x5CC700 inlines accepted 0x5C9950 (population-955; owner approved moving it into
  2763), 0x5CC890 reads an int at 0xA3D2B0 that the headers declare as UnknownLobbyState/UnknownBlock_a3d2b0 (type
  decision), 0x5CA000 not drafted. About 20 larger functions and the unit start 0x5C2BA0-0x5C3D90 not started.
- Init.CPP after Init181 (w/, NOTES): Load_Title_Page 0x516560 99.63 (pop edi one instruction early inside the
  64-bit Audio_Now()+5000 store), 0x516F00 95.15 (score as pre.txt + draft + w/e/tail.txt; the original puts the
  memset else-branch after the epilogue), Init_Rules 0x5129C0 45.98 (VectorClass<CCINIClass*> ctor 0x51E710 out of
  line with the Dynamic part inline; out-of-line INIClass ctor 0x51AD50 is unaccepted and needs its own row).
  Not started: 0x5147A0 (1842), 0x5135F0 (4356), 0x5116A0 (4420), 0x5173C0 (7807).
- ModemHst.cpp after Modem182 (build/class-work/Modem182/NOTES.md): undrafted. 0x59B090 SelectMultiMap and
  0x59B2C0 use the result of 0x5C6960 (accepted as void Open_Lobby_Dialog_005c6960: needs a rename to int with
  0x7359E0's return type); 0x59BC90 Send_Options needs the command 0x65 bitfield packet layout; large bodies
  0x599920, 0x598FA0 (jump table), 0x59B690, 0x59C290, 0x59C8B0, 0x59CBA0, 0x59CD00. ModemGst.cpp (16) untouched.
- PlanMgr.cpp after PlanMgr178 (build/class-work/PlanMgr178/v, NOTES): 0x615ED0 Can_Add 92.00 (__fastcall, count/added
  registers swapped), 0x6171E0 81.58, 0x616A50 77.83 (js vs test/jl), 0x616B40 75.76 (kind -1 in ebp), 0x616960 60.10
  (Next inlined), Rect family 0x615D30 56.69/0x616140 65.41/0x616070/0x617900 (one extra frame Rect), 0x615A80 39.38;
  0x615C00 exact only with Pick_Drawn inline. Twelve undrafted (list in NOTES); inventory bounds wrong, ext.py.
- netshare.cpp after Netshare183 (build/class-work/Netshare183/misses, NOTES): 0x5C34F0 97.37 (mov esi,eax before
  the pushes), 0x5CB560 Clear_Observer_Slots 98.97 (tail-call arguments before the pops), 0x5C2DA0 56.09 (registers),
  0x5C67C0 91.06 (needs pop-67 seed 0x5C67A0 in the unit). Blocked: 0x5C3C60/0x5C3D90 (packet type past 0x1C7),
  0x5C6310 (WOL hash table), 0x5C8420/0x5C84E0 (random-map CRC). 0x5C5EC0 is inside 0x5C3FF0.
- netdlg2.cpp after Netdlg184 (build/class-work/Netdlg184/misses, NOTES): 0x5BCCF0 Set_Slot_Country_Color 87.73 (name in
  ebp, country spilled across the slot loop), 0x5BC940 Build_Game_Options 86.47 (register rotation after
  description.Get()); 0x5BC460 Init_Network exact (w_hold_abc460.cpp) now that Set_Bridge has landed. Undrafted:
  0x5BBDD0 (WolLadderListCell hash table), 0x5BD070 (4915), 0x5BE6B0, 0x5BEFE0, 0x5C01D0 (three local timer statics,
  atexit dtors are pop-67 seeds), 0x5C08A0 (6798), 0x5C2330.
- PlanMgr.cpp after PlanMgr186 (build/class-work/PlanMgr186/v, NOTES; parked): nearly every miss is an inline split
  where the original expands less. 0x616350 Path_Add exact except relocations with Close_Loop inline, but Close_Loop's
  only out-of-line caller is 0x614BA0 Execute (65.84): land the three together (~1.17 KB). 0x617AF0 90.00 (Member_Event(0)
  and second Planning_Help(4) out of line), 0x617680 64.31 (Rect family), 0x614850 37.75 (first 612b50 inline, second
  called; needs 0x610770 and 0x613310 taken over from pops 1640/42), 0x6155E0 56.43, 0x615480 40.15, 0x6165A0 49.28.
  Exact supporting rewrites in v/ (0x611E20, 0x613A80, 0x611310, 0x61A8B0 operator== returning bool, 0x615FB0).
- Modem units after Modem185 (build/class-work/Modem185/w, NOTES): guest Init_Dialog 0x596540 66.11 (this/GetDlgItem
  pointer ebx/ebp swapped), guest Start_Game 0x5986F0 98.50 (TechLevel store eax/edx swapped), host Send_Options 0x59BC90
  93.30 (last IsOfficial store load order). Host Dialog_Proc 0x598FA0 needs the chat chain form (Show_Chat leaf <-
  Send_Chat(text) <- Send_Chat()); accepted host 0x59A880/0x59BFA0 are hand-expanded and may need rewriting.
- netshare.cpp after Netshare187 (build/class-work/Netshare187/misses, NOTES): 0x5C71F0 87.67 (lobby HWND through eax;
  needs 0x75CA30 unknown_dialog_c2_call -> bool(int,bool,bool) rename), 0x5C67C0 91.87 (same eax copy), 0x5C7570 80.45
  (CCFileClass temporary overlaps case buffers), 0x5C7EF0 73.91 (needs a wol_chat.hpp with IChat slot 15 and
  unknown_identifier_a71b18; owner: allowed as a new header), 0x5CCA30 73.63. 0x5C8420/0x5C84E0 use MapSeedClass (now
  free: the map-generator rename landed). 0x5C5FF0/0x5C6310 WideString hash-set template family.
- netdlg2.cpp after Netdlg188 (build/class-work/Netdlg188, NOTES): 0x5C01D0 Send_Join_Queries 98.94 (Games[curgame]
  vector before index; then take 0x5C05C0/D0/E0 atexit rows from pop-67), 0x5BEFE0 Host_Dialog_Proc 95.68
  (message/lparam ebx/edi swap; needs Open_Lobby_Dialog_005c6960 int and Is_Host_005c86a0 bool rename, and
  Send_Slot_Names via Session.Handle). Undrafted 0x5BBDD0 (hash container from 0x5C5FF0/0x5C6310), 0x5BD070, 0x5C08A0.
  The scorer never reports byte-exact for switch-table functions: check with Netdlg188/t/tdiff.py.
- WDTSel.cpp after WDTSel189 (build/class-work/WDTSel189, NOTES): blocked on two-level rc_ptr chains
  (TheCampaign->TheHistory->Get_State(): original `add eax,8; mov ecx,[eax+4]`, ours folds to [eax+0xC]); 25 operator->
  spellings tried. 0x72DEA0 96.15, 0x72F180/0x72F200 92.54 (dead lea), 0x72F6E0 82.14, 0x72FCD0 76.19, 0x72FF30 76.36,
  0x72F540 73.68, 0x72F430 58.50, 0x72E650 41.18; ctor 0x72D560, dtor 0x72D990 and ~5.5 KB wait on the chain.
- ModemHst.cpp after Modem190 (build/class-work/Modem190/w, NOTES): Dialog_Proc 0x598FA0 88.36 (case bodies in the
  original's jump-table order; /Ob2 cap is size; WM_DESTROY delete preview must call ??_GUnknownPreview 0x59CB80; land
  with the exact chat-chain rewrites w/sc880.cpp, w/scfa0.cpp), Send_Options 0x59BC90 93.30, guest Init_Dialog
  0x596540 85.97 (w/gi1.cpp, this/GetDlgItem ebx/ebp), guest Start_Game 0x5986F0 98.50. 0x59B090/0x59B2C0 now
  unblocked by the Lobby191 rename (f0fafc38).
- Lobby after Lobby191 (build/class-work/Lobby191/misses, NOTES): Make_Random_Map 0x5C84E0 99.18 (mov edi,eax after push
  0x1bc; inventory body 120, real 379), Send_Join_Queries 98.94, Host_Dialog_Proc 95.68 (tool-tip block), 0x5C67C0 91.87
  and 0x5C71F0 87.67 (HWND through eax; the rename did not move them). Undrafted: 0x5CB8D0, 0x5CA6C0, 0x5CBF20,
  0x5C69E0, 0x5C3FF0, 0x5BD070, 0x5C08A0, 0x5C7EF0.
- House.CPP after House193 (build/class-work/House193/w, NOTES): 0x4F2CC0 power recount 94.21 (was_low stack slot),
  0x4F3910 super-weapon AI 79.71 (original frame 4 bytes larger: two inlined Cell locals in separate slots).
  Begin_Production 0x4E5E30 analysed (e5e30.dis). 0x4F1E50/0x4F1FF0/0x4F2190 need VectorClass ctor 0x4F8900 taken over;
  Flag_Attach 0x4E76A0 needs a retype rename. True extents: 0x4EECB0 2276 B, 0x4F1190 3264 B.
- WDTSel.cpp after WDTSel196 (build/class-work/WDTSel196, NOTES): Select_Territory 0x72ED80 90.55 (mov eax,2 preload
  for Voices::Say kind; needs a Conflict::Is_Territory inline), Click 0x72E430 62.14 (original calls Get_Territory out
  of line; keep Click under auto_inline(off) or Choose_Territory stops matching), Hover 0x72E650 exact only as
  `true ? TheMap->Get_Territory(x) : rc_ptr<Territory>()` (refused as steering; the original zeroes a temporary-
  construction flag and copies the result: find a natural form). Undrafted: ctor 0x72D560, Show_State 0x72E780.
- Session.CPP after Session194 (build/class-work/Session194, NOTES): Create_Connections 0x66EE50 99.09; Set_Official
  0x6720AF (inventory starts on a nop; real entry 0x6720B0: needs a bound decision); MultiMission ctor 0x671C50 (body
  runs to 0x671F00; emits the DVC<Wstring> vtable so 0x674850/0x674AF0 join the unit; 0x671670 depends on it).
  Undrafted: 0x672440, 0x673090, ctor 0x66E380, dtor 0x66EB20, 0x66F3A0, 0x6707D0, 0x670C50, 0x66FF90(+0x670061).
- House.CPP after House197 (build/class-work/House197, NOTES): Zone_Cell 0x4EAF30 exact (f/, body_bytes 828), landable
  now that acceptance strips the 8D 49 00 fill; AI 0x4E4110 99.32 (two ebx/ebp choices), Check_Raise_Money 0x4E8D80
  84.60 (vector pointer kept in eax across the Factories loop), Expert_AI 0x4E8990 62.21. Begin_Production 0x4E5E30
  has four byte-indexed tables (~1464 B). 0x4F1E50/0x4F1FF0/0x4F2190 need the VectorClass<BuildingTypeClass*> ctor
  0x4F8900 emitted by the House unit and its seed row retired, and call unrecovered 0x4EF740.
- UICmnds.cpp after UICmnds199 (build/class-work/UICmnds199/w, NOTES): 0x6F7020 77.52 (original pushes ebx inside
  branch 1), 0x6F71E0 73.33 (saved sound flag in bl). Undrafted 0x6F6D00, 0x6F79C0, 0x6F7B80, 0x6F7EC0, 0x6F81B0
  (calls unrecovered 0x6F85E0), 0x6F7360 (end unclear: no ret between 0x6F7353 and 0x6F763E). Inventory extents
  wrong for 0x6F6930/0x6F69F0/0x6F6AD0/0x6F76C0 (lens.txt).
- WDTSel.cpp after WDTSel198 (build/class-work/WDTSel198, NOTES; parked): ctor 0x72D560 cmp 0.892 (Sounds' base vector
  ctor 0x7304C0 inlined in ours; 3+ extra pending inline sites after Sounds make it exact in the lab, natural source
  unknown: try an inline INIClass::Load(FileClass &), Map rect accessors, string-fetch wrapper), Show_State 0x72E780
  0.827 (original calls the TerritoryCursor ctor out of line), Select_Territory 0x72ED80 0.959 (Conflicts loop load
  order), Click 0x72E430, Hover 0x72E650.
- House.CPP after House201 (build/class-work/House201/w, NOTES): Begin_Production 0x4E5E30 78.85 (w/bp18.cpp; the
  four tables are inlined copies of 0x4EB550/0x4EB770/0x4EB580/Set_Factory; 0x4EB810 stays a call only under
  auto_inline(off) on its own source - acceptable only if the original never inlines it anywhere; diffs: `later`
  store after the first Who_Can_Build_Me test, default-case `xor esi,esi` not jump-threaded), 0x4F3F40 95.45 (SIB
  operand order at four sites), 0x4E76A0 needs a rename (void->bool, int arg->bool, +0x5308 AbstractClass*).
  Zone map +0x5640..+0x5654 and cell array +0x15F44 missing from house.hpp (needed by 0x4F02E0, 0x4F1190).
- Session.CPP after Session200 (build/class-work/Session200/w, NOTES): MultiMission(INIClass &, section) 0x671670 93.82
  (1496 B, inventory 650; two Wstring frame slots swapped; needs INIClass::Get_Wide_String 0x50F010 declared),
  0x672440 85.89 (original keeps not/dec/add 0x20 for new char[strlen+0x20]; VC6 folds ours to add 0x1F; squad
  strings 0xB2A820/0xB293D8 mistyped bool in unknown_globals.hpp), Set_Official real entry 0x6720B0 (13 B; inventory
  row starts on the nop at 0x6720AF: needs an inventory bound correction). Undrafted 0x673090, ctor 0x66E380, dtor 0x66EB20.
- UICmnds.cpp after UICmnds202 (zero bytes; build/class-work/UICmnds202, NOTES CORRECTION): 0x6F7B80 and 0x6F7EC0 are
  exact only when the list builders 0x6F6AD0/0x6F69F0 are declaration-only; in the whole-population TU VC6 expands
  them at these first call sites (7B80 grows to 752 B). The original expands them in 0x6F79C0/0x6F7800/0x6F7020/
  0x6F71E0 but calls them here: explain with the Study152 depth-first budget (VC6_MATCHING_NOTES) in the full plan TU.
  0x6F79C0 53.70 (registers). True ends: 0x6F7360 682 B (ret 0x6F7609), 0x6F6D00 to 0x6F6FD4, 0x6F81B0 >= 741 B.
- MainOpt.cpp / LoadDlg.CPP after MainOpt203 (build/class-work/MainOpt203/w, NOTES): Main_Options_Dialog 0x542460 98.91
  (w/d3.cpp uses an `OptionsClass *options = &Options` local that is borderline steering; 97.30 without), Video_Mode_Proc
  0x543CF0 66.37 (registers), Has_Saved_Games 0x53C5C0 97.83 (mov al,bl after pop edi). Undrafted: Main_Options_Proc
  0x542590 (1996), 0x542D60 (1909, IPX card dialog), Set_Display_Mode 0x5434E0 (1414), 0x53B770 (2068), Fill_List 0x53C040.
  The scorer can report 100 with a wrong constant (0x79C570 is double 0.1): trust check_plans.
- House.CPP after House204 (build/class-work/House204/w, NOTES): Random_Cell_In_Zone 0x4ECA50 53.51 (1276 B with fill
  and table; clamp head, case order and quadrant bitfield write match; left: bitfield store/reload as movsx word, case-0
  x/y swap, Cell ctor 0x42AD30 out of line in the original, frame 0x34 vs 0x44). +0x5640..+0x5650 is BaseClass
  unknown_50/unknown_54, +0x15F44 an int grid pointer. Map 0x568D60 returns Cell by hidden pointer.
- Session.CPP after Session205 (zero bytes; build/class-work/Session205, NOTES): dtor 0x66EB20 byte-exact (d/r1, 50/50
  accepted) but the full build fails "Function symbol ambiguous/missing: _$E2" after the UnknownSessionState header
  additions (CCFileClass RecordFile +0x2304, two NodeNameType lists, ~UnknownSessionState, ~MessageListClass) - cause
  unknown. Ctor 0x66E380 98.59 (w/ctor_best.cpp, inc_a: three-instruction scheduling diff; needs six inline DVC ctors,
  unknown_geometry_l and a long @ref set). 0x673090 disassembled only.
- UICmnds.cpp after UICmnds206 (build/class-work/UICmnds206/w, NOTES; score with ws.py): 0x6F81B0 99.60 (pop ebp
  before the 0xAC132C store), 0x6F7360 61.57 (needs 0x6F6C90 retyped to DynamicVectorClass<char const *> const & and
  moved out of population-1642 by a rename spec; then 0x6F76C0 calls it, both exact), 0x6F79C0 58.10, 0x6F7020 77.52,
  0x6F71E0 73.33.
- MainOpt.cpp after MainOpt207 (build/class-work/MainOpt207/w, NOTES): Main_Options_Proc 0x542590 84.05 (two register
  gaps), Main_Options_Dialog 0x542460 98.91 without the local once 0x5DA360 is renamed to OptionsClass::Unknown_005DA360()
  (rename not delivered; push 0 scheduling left), Has_Saved_Games 0x53C5C0 97.83. Undrafted IPX proc 0x542D60; 0x53B770 is
  LoadOptionsClass::Process and Fill_List 0x53C040 (LoadOptionsClass: Windows scope).
- House.CPP after House208 (build/class-work/House208/w, NOTES): AI_Building 0x4E9660 99.42 (w/bld_best.cpp; needs
  VECTOR_IMPLEMENT_DYNAMIC_INSERT_AFTER in VECTOR_IMPLEMENT_ALL - whole-tree --build check for new COMDATs - and a
  4-argument BaseNodeClass ctor; left: store order of `BaseNodeClass copy = *node`). Not started: 0x4E90F0 (production
  driver, after AI_Building), Place_Object 0x4E6950, 0x4E77F0 (MPlayer_Defeated-like).
- UICmnds.cpp after UICmnds210 (build/class-work/UICmnds210, NOTES; parked): 0x6F81B0 99.60 (pop ebp slot), 0x6F7360
  48-62 (needs 0x6F7610 retyped from population-1641; original calls 0x6F6790 out of line), 0x6F58E0 exact alone but
  defining it makes 0x6F6D00 inline it; 0x6F7020/0x6F71E0: our functions keep more inline budget at the end than the
  original - one shared cause to find. Score in the whole TU (ws.py).
- Session.CPP after Session209 (build/class-work/Session209, NOTES): its ren1 (CDFileClass statics moved into an invented
  nested SearchList holder) is REFUSED by the owner: RA's CDFILE.H has them as direct CDFileClass statics. Honest route:
  split UnknownSessionState (with CCFileClass RecordFile) out of unknown_globals.hpp into its own header included only by
  units that use the session, then land the dtor 0x66EB20 (exact, d/r1). Ctor 0x66E380 98.59 (~280 store orders tried;
  idea: 0x2C0-0x2EC or 0x638-0x63A is a nested struct with an inline ctor/clear); 0x673090 Allocate_Ports 87.47.
- TAction.CPP after TAction211 (build/class-work/TAction211/w, NOTES): iron curtain 0x6B26D0 96.34, reveal 0x6B1050 92.11,
  waypoint sound 0x6B0EC0 85.07 (esi/edi), show text 0x6B0440 92.86. Not started: 0x6AFD80 (755), Execute 0x6ADAE0
  (7.3 KB switch). Type debt: 0x6B2400/0x6B2860 cast `(AbstractClass *)&Map[coord]` because map_cell.hpp's stand-in
  CellClass does not derive from AbstractClass.
- NullDlg.CPP after NullDlg213 (build/class-work/NullDlg213/w, hdr/, NOTES): Select_Serial_Dialog 0x5CDF00 83.17 (2567 B;
  structure, frame, jump table and inline budget match; left: UpdateWindow/ShowWindow import pointers in swapped
  registers, cached zero in edi used in case 0x653). Landing needs Init_Null_Modem 0x5CEA30 moved from population-2402
  into the unit under its real name, Options.Seed as int in queue.hpp, SetCommBreak/ClearCommBreak, new phone_ed.hpp /
  serial_ed.hpp. Register-allocation work: Windows lead 2 queue. 0x5CFDB0 (31 B) lands with it.
- House.CPP after House212 (build/class-work/House212/w, NOTES; parked): AI_Building 0x4E9660 99.42 (original reads Type
  before the Cell store but stores Type after it; ~15 copy forms tried), AI_Raise_Money 0x4E90F0 87.22 (w/rm_best.cpp,
  overlay i6: the original keeps Factories.Vector in eax across the Suspend/Abandon/delete loop, loading before and
  reloading after the delete - same blocker as 0x4E8D80 and the function near 0x4F4128; only `if (Factories[f]) delete
  Factories[f];` reproduces it in tests, with an extra null test). Place_Object 0x4E6950, 0x4E77F0 not started.
- TAction.CPP after TAction215 (zero bytes; build/class-work/TAction215, NOTES; parked): Execute 0x6ADAE0 69.14 (body_bytes
  7752 = 7284 code + 117-entry table at 0x6AF754; case order and member map recovered in w/exec2.cpp; shape `bool success
  = true; ... case N: success = member(...); break;`; blocked by the /Ob2 budget: ours also inlines 0x6B1270, 0x6B19A0,
  the timer Stop and CDTimer ctor and runs out at case 55, the original at case 74 - members likely cost more to inline in
  the original; exact member rewrites in w/r_*.cpp). 0x6AFD80 49.66 (one function; same budget pattern).
  Execute needs seed take-overs 0x6B0540 (pop-148), 0x6B1AC0/0x6B1AE0/0x6B1AF0 (pop-88).
- Session.CPP after Session214 (build/class-work/Session214/w, NOTES; parked): ctor 0x66E380 98.59 (w/ctor1.cpp; +0x63A and
  +0x2C4 stores out of order; HEAD's unsigned short[8] loop works for 0x3022; needs unknown_geometry_l binding and inline
  DVC ctors), Allocate_Ports 0x673090 87.47 (rotated registers). Session state is now in src/shared/session_state.hpp.
- SerialEd.cpp after Scenario216 (build/class-work/Scenario216/open, NOTES): Fill_Port 0x66D5A0 71.93 (this/SendMessageA
  ebp/ebx swap; original pushes all four callee-saved registers in the prologue), Read_Custom_Port 0x66DB50 83.04.
  Clear_Scenario note: the inlined check is unsigned (cmp esi,0x802; jae) while the loop test is signed (jl).
- Small units after Small217/Small218 (build/class-work/Small217, Small218, NOTES): Options_Menu_Proc 0x4DD8A0 86.53 (first
  latency timer ctor inlines; original calls 0x4DE1E0), LdPrgMgr 0x5359E0 61.74 / 0x535AB0 69.16 (registers), WorldDom
  Mouse_Move 0x768840 64.00 (soviet block before allied). Startup.CPP is WinMain 0x68E280 (~10 KB, EH frame) and shutdown
  0x6909E0 (2345 B): each needs its own lane. LdPrgMgr 0x535BF0 is one 3978 B function (inventory splits it).
- Init.CPP after Init219 (build/class-work/Init219, NOTES, d/r2-blocked): 0x5173C0 command registration (7807 B) and four
  template rows (DVC<CommandClass const *>::Add 0x51E360, IndexClass<int,CommandClass*> Add_Index/Remove_Index/Is_Present)
  are exact only with wwlib VECTOR.H's `T & operator[](int)` and `(*this)[ActiveCount++] = object` in Add; that header
  change makes WDT Conflict::Init_Options 0x727480 inline rc_ptr<FlagGameOption>'s dtor and the build fails: needs a
  whole-tree impact study (lane Vector223). Select_Game 0x5135F0 is 4516 B with a 40-entry table (inventory stops before
  it); Init_Game 0x5116A0 (4420) not drafted.
- Skirmish.cpp after Skirmish222 (zero bytes; build/class-work/Skirmish222/misses, NOTES, score in the unit with sc.sh):
  0x683FC0 97.43 (shape 100; the slot loop's strength-reduced pointer starts at Slots[1][1] in the original, ours at
  Slots[1][0]), 0x6829F0 78.89 (the original calls Skirmish_Is_Computer 0x6836B0 in the player-type case; ours inlines it).
  LdPrgMgr 0x535BF0 (3978 B) not started (disassembly Small218/o_535bf0.s).
- Queue.CPP after Queue225 (build/class-work/Queue220, Queue225 NOTES; 0x62DBA0 and 0x62CF40 landed; Queue220's literal
  refusal was a stale check, wrong @ref literal names pass ws.py but fail acceptance). Print_CRCs 0x62A360 (11,223 B)
  outlined in Queue225 NOTES. Queue_AI 0x623770 exact only with
  static Queue_AI_Multiplayer 0x623B00 (3355) in the unit plus the Next 0x62E9E0 seed take-over (pop-42).
  Extract_Compressed_Events 0x6282D0 43.24 (registers/frame), 0x629220 82.05.
- WorldDom.cpp after SendFile221 (build/class-work/SendFile221/NOTES.md, misses/768c70): Faction_Select_Dialog 0x768C70
  82.11 (Load_Image static helper and three named image members zeroed in the init list fix the dtor inlining and vptr
  order, so header and dtor 0x768800 change together; remaining: register arguments set before the stack pushes).
  0x768E90 (1272 B state machine) not started, needs ctor COMDAT 0x769790 in the plan; Mouse_Move 0x768840 64.00.
- Vector forms after Vector223 (build/class-work/Vector223/NOTES.md, impact.py): Westwood Add/ID landed (r1, zero impact).
  int operator[] still moves BaseClass::Get_Building 0x42C0A0 (99.20, lea operand order) and WDT Conflict::Init_Options
  0x727480 (rc_ptr<FlagGameOption> dtor inlines); HouseClass 0x4E68D0 has a natural fix. Init 0x5173C0 99.48 under r1.
- ownrdraw.cpp after OwnrDraw224 (one TU 0x5DE660-0x605F30, build/class-work/OwnrDraw224/NOTES.md, c/): 0x5E1640 89.80
  (original jumps from the kind 0x94 test into the 0x72B compare, no stored bool), 0x5E8BA0 67.67 (parent width before
  `test bl`, dx in ebp; six placement siblings share it).
- Init 0x5173C0 after Init227 (zero bytes; build/class-work/Init227/NOTES.md, u/): a one-call-wide inline budget
  window. Unsigned operator[]: 99.48, exact only with 6 extra out-of-line calls; int operator[]: exact, but WDT
  Conflict::Init_Options 0x727480 drops to 73.75 (sixth rc_ptr<FlagGameOption> temporary's dtor inlines). Get_Building
  0x42C0A0 is exact under both headers with `BaseNodeClass const &node = Nodes[index]; Cell cell = node.Cell;`.
- Queue.CPP after Queue228 (zero bytes; build/class-work/Queue228/NOTES.md, u-misses/): Print_CRCs 0x62A360 (11,223 B)
  92.24, shape 99.84; needs MonoClass::Clear 0x59E290 and Set_Cursor 0x59E240 declared out of line with the Mono
  population taking over their transliterated rows (re-check ctor 0x59E190, View, Text_Print). Remaining: frame slot
  order and register allocation in the map-layer/logic loops. Queue_AI group not started.
- ownrdraw.cpp after OwnrDraw229 (NOTES, c/, s/): tooltip-label switch 0x5E22B0 71.54 (original is one else-if chain
  with a shared `return 0`), EnumChildWindows callback 0x5E8720 51.12 (original keeps Bucket_Index 0x602020 and Get
  0x601710 out of line inside the inlined 0x5E12A0/0x5E1CA0).
- Startup.CPP after Startup226 (NOTES): WinMain 0x68E280 (SEH __try/__except, 10,080 B) not drafted; 0x68DC70, 0x68E040,
  0x68E0AD, 0x691450 open.
- Event.CPP after Event231 (zero bytes; build/class-work/Event231/NOTES.md, w/best.cpp, hw/shared): EventClass::Execute
  0x4B65C0 (4994 B, table inside padding: body_bytes) 54.41, shape 94.10, call sequence identical. Remaining: register
  roles (original this=esi, (char)House=ebx, house=edi), frame 4 bytes short (slot at 0x10), then scheduling. Landing
  moves EventClass(int, unsigned char) 0x4B5FD0 from population-2913 into Event.CPP; slot 268/259 casts need a rename.
- Startup.CPP after Startup232 (NOTES, w/wm_b.cpp, out/): WinMain 0x68E280 25.98, drafted through OleInitialize plus the
  Main_Game __try. Needs acceptance-tool SEH support first (see HANDOFF), a TClassFactory<T> inline ctor in
  class_factory.hpp for the 74 registrations, and the 0x6983E0 IUnknownPtr dtor bound by @ref.
- ownrdraw.cpp after OwnrDraw233 (NOTES, s/, c/): 0x5E8720 51.12 (only Bucket_Index inside 5e12a0's Find differs in
  inlining: the original has more pending inline sites; frame 0x94 vs 0x90), 0x5E8BA0 68.66, 0x5E1640 90.53 (one
  cross-jump). 0x600260 drafted but has no inventory row.
- wonline.cpp after Wonline230 (one TU 0x73A6F0-0x7683B0, NOTES unit table): seven dictionary static destructors
  0x73AB20.. 98.95 (load order at the shrink-loop bottom); their exact initializers land only with them (initializer
  table contiguity). WolStringArray::Remove 0x7661F0 85.88. b29828 string array needs a rename (extern int Count).
- wonline.cpp after Wonline236 (NOTES slot map, c/): CChatEventSink OnSetTeam 0x765430 90.63 (two stack slots swapped),
  OnPagedUnicode 0x762C20 90.78 (ebp saved only in the dialog branch; 0x757CC0 result in ebx).
- Seed sweep after Sweep235 (build/class-work/Sweep235/NOTES.md, scan_atexit.py, rank80.txt): only 28 unaccepted rows
  score >= 85 (1.2 KB), mostly static-object _$E pairs; recover them by defining the real global with its real class.
  IsoTileType 0x529120 + VectorClass<unsigned short*> ctor 0x52ED90 exact alone but make Load 0x52E1C0 inline the ctor
  (57.89); ProgressScreen pair 0x61ECA0/0x61ECC0 ctor inlines into the initializer. Unexamined >=85: 0x5AADD0 95.45,
  0x7291C0, 0x732AA0, 0x6AAD40, 0x63F047.
- Init.CPP after Init234/Init238 (NOTES, gen.py/mix.py list every tried form): Select_Game 0x5135F0 (4516 B, 93.08 is
  the scorer ceiling) misses by one instruction pair in two draft families: Init234/u (single `started` join: original
  `jne 0x513E55` at 0x513E6B vs our cross-jump) and Init238/w/best_select_game_q.cpp (RA per-arm Dialog checks: modem
  code exact; only the while(process) back-edge reload order `or edi,-1; mov esi,1` differs; reshape the internet case
  and the case 16/17 switch). Its session_state edits rebase on Init238 r1. Init_Game 0x5116A0 (4420 B) not drafted.
- ownrdraw.cpp after OwnrDraw237 (NOTES, v4/, c/): 0x5FDF40 75.78 and 0x5FE020 47.47 (blue channel from a register copy
  of color in the original; 0x5FE020 also needs a rename: int return, ECX surface, EDX text, retypes 0x536D30). 0x600460
  exact only as an inline (needs an out-of-line caller). The 0x200 record is modelled three ways (UnknownControlRecord,
  UnknownListOwner_00600350, UnknownNodeList_006003d0): merge by rename spec. Population-1646 fails as one composite.
- netdlg2.cpp/netshare.cpp after Netdlg240 (NOTES unit table: netdlg2 0x5BBB20-0x5C29B0 has 7 large fns / 17.8 KB left,
  all plateaus; netshare 0x5C29B0-0x5CDB40 23 fns / 25 KB; nullconn.cpp 0x5CDB40-0x5CDD10). Its netshare plan was
  refused: LobbyNameSet Shrink/Grow wrapper functions under auto_inline(off) (the original inlines Grow_Table in
  Save_List_Selection). Misses: Save_List_Selection 0x5C5FF0 94.01, 0x5C34F0 97.37, 0x5CB560 7 bytes off.
- CampScor.cpp and neighbours after CampScor241 (NOTES: CampScor.cpp is population-2954, 0x465A00-0x467B3D, now complete
  except Presentation 0x466A50 98.98 - cached GetDlgItem/EnableWindow register tie, vp/p0.cpp + inc/ overlay).
  UnknownCargo Attach 0x468960 45.87 (per-flag bool stores). UnknownTechno230 still declares the two renamed
  CaptureManager methods (drop in a header batch). Seed 0x468140 (5 B) unclaimed.
- ownrdraw.cpp after OwnrDraw242 (NOTES: the 0x5F0F40-0x5FC8A0 area is 15 real control window procs, map in NOTES):
  progress bar 0x5FAFF0 86.15 in the unit (exact alone: unit context swaps esi/edi; score drafts with tux.sh), hot key
  proc 0x5FC330 98.12 (inlined BSurface ctor loads height before width in the original), Edit helper 0x5F2120 86.03.
  0x5F3CF0 has no inventory row; 0x5F42D0/0x5F0F40/0x5F3CF0 need the 0x5FE020 rename; seeds for 0x5F1900/0x5F0F40 are
  unusable. EgoClass_Draw_004b3690.cpp still declares 0x5FE1B0 locally.
- ObjectClass-derived holdouts after Objects246 (zero bytes; build/class-work/Objects246/NOTES.md inventory of all
  remaining Bullet/Anim/BuildingLight/Overlay/Particle/VoxelAnim/Veinhole/Team members): nearly all are recorded near
  misses. New: BuildingLightClass::AI 0x433970 71.88 (bl/ai5.cpp; CoordStruct ctor 0x41B630 out of line in the original
  inside the inlined 434530->434610->operator- chain), BulletClass::Detach 0x461520 74.38. Fresh large targets: Bullet AI
  0x45F710 (6438), Anim AI 0x421710, Team AI 0x6B7AD0 (3222; needs Foot/Techno slot declarations, coordinate with Windows).
- wonline.cpp after Wonline244 (NOTES): OnPublicGameOptions 0x761890 66.78 in the population (/Ob2 inlines
  Unknown_0074DA60, the original calls it; atexit 0x765980 + guard go with it), deleting dtors 0x765A60/0x765AC0 and
  ctor 0x765AA0 come from the unaccepted create-game dialog proc near 0x7459A0, OnLadderList 0x75D330 87.38.
  Special_Dialog_00481850.cpp declares Unknown_0073C230 locally as cdecl (it is __fastcall).
- Display hierarchy after Display245 (NOTES: 17 open members, 19.2 KB; class_inventory double-counts inherited slots):
  ScrollClass edge autoscroll 0x669EC0 82.07, PowerClass::Draw_It 0x61C8C0 89.69, RadarClass 0x62F310 90.22, 0x633000
  87.43, GScreenClass::Get_Input 0x4E09D0 82.81. Cell sums written as the member `AdjacentCell[f].unknown_42add0(cell)`
  load the table operand first like the original.
- netshare.cpp after Netshare247 (zero bytes; NOTES, c/, t/us.sh scores in the whole unit): Lobby_Dialog_Proc 0x5C69E0
  63.75 (four static helpers reproduce the 0x583/0x497 inline decisions; the 0x6EB case still inlines the local
  DynamicVectorClass ctor/Add the original calls; landing moves 0x5C7160 from population-2392 into netshare and renames
  MultiplayerGameMode slot 3 to take WideString*). 0x5CBF20 43.42 (the refusal path keeps `previous` on the stack in the
  original). 0x5C3FF0 (7,887 B) not started.
- wonline.cpp after Wonline249 (NOTES, c/, todo.txt; most inventory bounds in this TU are false splits): 0x744930 98.44
  (or eax,-1 before the pops), 0x73C480 96.05 and 0x75C980 89.19 (lea ecx before push eax: implicit conversions
  reproduce it), 0x73CB80 needs WolUserArray::Get inline (row 0x766020 in population-2411), 0x752210 static Wstring[16]
  table + atexit 0x752710. Not reached: OnPrivateGameOptions 0x761C50, OnUserList, OnFind, OnChannelJoin (2.3 KB+ each).
- Inline-rule application after Inline252 (zero bytes; NOTES, spend.py/stores.py/probe.py): Init 0x5173C0 needs caller S
  +21..27 under unsigned operator[] (int operator[] is exactly +46 via Add's conversion; Init_Options then needs a form 3
  units smaller); named locals shrink S here. PlanMgr 0x617AF0 90.00 needs ~100-190 more budget spent before the help
  calls (most promising). TAction Execute: 6b1270/6b19a0 are over the non-inline cap in the original (wordier sources);
  case bodies differ too. UICmnds 6D00 95.53. WDTSel ctor: maybe inline Wstring/WideString dtors in the original headers.
- Techno/Foot after TechFoot253 (NOTES lists every unrecovered Techno/Foot function with size and best score): 0x6D65B0
  87.83 (frame 8 bytes larger: slot 22 result buffer unshared), slot 223 0x6D5F40 52.75 (needs rename to
  void(CoordStruct const *, float)), 0x6C3950 69.29 (exact only with two more waiting inline sites after the second
  divide; source unknown). Slot 200 casts arg3/arg4 (really AbstractClass*; rename touches Aircraft 78/200 and two
  Building sources). Untried: 0x6C4BB0 range test, slot 251 0x6D5510, voxel draws 0x6D24E0/0x6D2810/0x6D21E0/0x6D1D00.
  Check the value behind every __real constant name (0x3F747AE1_58000000 is 0.002f*2.5).
- Display hierarchy after Display254 (NOTES, v/, inc/shared): ScrollClass 0x669960 98.59 (original keeps a branch with
  two epilogues; ours goes branchless; needs Unknown84E8D0::Unknown_0042E860 rename to take CoordStruct by value), edge
  scroll 0x669EC0 82.07, PowerClass::Draw_It 89.69, RadarClass 0x62F310 90.22 / 0x633000 87.43, GScreen 0x4E09D0 82.81,
  Sidebar slot 33 0x681ED0 64.89. Guarded statics: take the atexit thunk's seed row over with a stub source and read
  _$E<n>/$S<n> names from a compile of the concatenated unit.
- CellClass after Cell255 (NOTES unit map, false splits listed): 0x47C080 92.00, ctor 0x470F10 86.43, Spread_Tiberium
  0x478A40 85.84 (needs pending/cell255-ren1.json and 0x478950 ending `if (OccupierPtr != 0) return false; return true;`),
  0x47BFA0 64.29, 0x4755D0 61.54, 0x471660 60.23, 0x47BB30 59.78.
- Jumpjet after Loco256: Loco256 r3 refused (Process 0x52F3C0 used an empty inline `unknown_state_6() {}` to keep a jump
  table entry); Loco259 redoes the round without Process. Misses 0x530B00 85.56, 0x530180 91.69, Move_To 0x52F600 34.85.
- VQAClass after VQA257 (NOTES: span 0x717CE0-0x71DC10 is three TUs: quaternion/Matrix3D facing 0x717CE0-0x71C31F,
  VQAClass 0x71C320-0x71DB1F population-2639, option bits 0x71DB20-0x71DC0F own population): buffer stream callback
  0x71CA00 39.47 (count in edx, ebx pushed only around memcpy, position in edi; case 1-4 block first).
- Ini.CPP after Ini258 (NOTES unit map; mk.py states bounds, RETIRE= for retired rows): Save(Pipe) 0x50C620 98.57, Put_Unicode
  0x50ECF0 91.82, Load(Straw) 0x50BC30 84.36 (lands with CacheStraw dtor 0x510AD0), Get_Unicode 0x50EDF0 83.33 (frame
  0x5028 vs 0x5014). Follow-up rename: CampaignINI::Get_Wide_String -> INIClass::Get_Wide_String (0x50F010).
- Locomotion after Loco259 (NOTES; Ship and Drive are one source): Jumpjet 0x530B00 85.56 (frame slots only), Ship
  Piggyback_CLSID 0x6756D0 81.73 (com_ptr attach model), slope matrix 0x675A60 70.37, Will_Jump_Tracks 0x67AA10 82.67.
- Score.CPP / UndoInfo after Score260 (NOTES, usc.py): Efficiency 0x666040 98.33, Draw_Cursor 0x6672A0 83.00,
  ScoreDelay 0x667420 77.54 (Rect ctor 0x42BCD0 out of line in the original).
- Facing/ramp TU after Matrix261 (0x717CE0-0x71903F; NOTES): 0x718060 (3,290 B) 88.27 (/G5 scheduling only), 0x718E80
  96.15. Renegade WWMath is not in the sparse reference checkout (adding it is a fetch: needs the user).
- Score.CPP after Score264 (NOTES): ScoreDelay 0x667420 77.54 (our Blit_Score is just over the auto-inline cap; exact
  if unknown_surface_839954 were Surface*), Efficiency 0x666040 98.33. Presentation 0x663FE0, DVC<ScoreAnimClass*>::Add
  0x6684F0, UndoInfo 0x685290+ not started.
- Voxel library after Voxel265: 0x71BAA0 86.55, 0x71BF20 63.39 (true body 665 B); drawers/Read_File/Render_Shadow to do.
- Ship/Drive after Loco263: Draw_Matrix 82.25 (one Value call out of line in the first expansion only), Process 77.65
  (CDTimerClass(long) 0x463F80 out of line in Set_Slope), Piggyback_CLSID x5 (com_ptr.hpp attach model).
- VeinholeMonster after Vein270 (NOTES, u.cpp, w/u_best.cpp, w/hdr_best): Load_All 0x711E60 99.21 (body_bytes 740),
  Build_Growth_Queue 0x7115B0 98.39 (two stack slots), Draw_It 0x710880 81.32, dtor 0x70FDF0 66.91, AI 0x710250 64.19
  (body_bytes 1480; timer ctor 0x463F80 out of line inside Graphic_Logic). Rules->unknown_d4 read directly, not via inline.
- Voxel library after Voxel267 (NOTES, hdr/ overlay): Render_Shadow 0x719C10 78.11 (frame slots only; needs
  UnknownVoxelRecord48, unify with the globals unit 0x716F10's struct), Read_File 0x719160 73.61 (header retypes, frame
  0x13c vs 0x120, unsigned palette loop), lighting drawers 0x71AD30 81.84 / 0x71AFA0 88.58 (normal byte spilled to a slot).
- Event.CPP after Event271 (zero bytes; NOTES, w/best.cpp, hw/shared): Execute 0x4B65C0 54.41 -> 90.74 with TibSun shape
  (::Frame vs member Frame, function-level locals, one bool foot slot, session fields, House as char). Only the TIMING
  then-branch differs: original (MaxAhead + rate) + Frame - 1, ours (MaxAhead + Frame) + rate - 1.
- TAction.CPP after TAction272 (NOTES, w/, hdrx/hdry/hdrz overlays): Execute 0x6ADAE0 70.32 (CellClass+0x140 bridge flags
  as bitfields make Execute call 6b1270/6b19a0 like the original - a tree-wide header change over 79 files; CDTimerClass
  Is_Active() for the timer actions; set_house members bigger than the inline cap in the original; Execute also needs rows
  0x6B3230 and 0x6B32C0). Show text 0x6B0440 92.86, waypoint sound 0x6B0EC0 85.07, iron curtain 0x6B26D0 96.34, damage
  0x6AFD80 49.66.
- Path estimator after Span273 (zero bytes; NOTES, w_*): Apply_Path_Collision_Avoidance 0x4285D0 97.31, Cut_Corners
  0x428AE0 97.44, Get_Movement_Cost 0x427110 97.04, Optimize_Moves 0x4290C0 60.09, Try_Diagonal_Shortcut 0x428CF0 63.38
  (0x42ADD0 member-sum copy is unaccepted; byte-exact from the shared body once a unit emits it).
- Locomotion after Loco269: Fly Stop_Moving 0x4BC730 96.82, Hover Draw_Matrix 0x4FBBF0 95.80, Rocket Move_To 59.32.
- Event.CPP after Event278 (Execute and seven ctors landed 3bdf9770): MEGAMISSION_F ctor 0x4B61F0 (136 B, not even a seed)
  97.67 (one store [esi+0x1B] scheduled after +0x17; Event278/w, plan-r2.json). Execute keeps hypothesis casts on slot
  259/268 and (BuildingClass *) until a rename spec retypes them. Event.CPP's header-static source now includes the unit's
  full include list after its geometry includes (include order decides Execute's inline accessors).
- Span 0x775B60-0x781FF0 after Tail277 (NOTES table): ABuffer.cpp done; VQA32 library 0x776380-0x77EDD0 in files audio,
  buffer_, config, drawer, dstream, loader, task, timer, unvq (TibSun code/vqalib/ is the reference); 0x77EDD0-0x781572
  handwritten MASM (AudioUnzap, LCW, sosCODEC, ASM_UnVQ, cpuid/rdtsc: separate ledger, ~9.6 KB); linker thunks; CRT.
- Session.CPP after Session275: MultiMission(INIClass&) 0x671670 97.39, map reader 0x6707D0 95.30, ctor 98.59,
  Allocate_Ports 87.47; Read_Scenario_Descriptions 0x670C50 and Read_MultiPlayer_Settings 0x66F3A0 not drafted.
- Locomotion after Loco276: Fly Move_To 0x4BC3E0 54.77 (IFlyControl comip model in hdr/), Tunnel Stop_Moving 0x6EFDE0
  77.31, Tunnel Process 0x6F0000 79.16; Fly Stop_Moving 96.82 and Hover Draw_Matrix 95.80 unchanged.
- VQA loader after VQA281 (NOTES, w/loader.cpp): Load_VQF 0x779E90 withheld (its VPKZ case used an invented second copy
  Load_VPKZ of the VPTZ reader: refused; 83.69 without it), LoadFrame_Internal 0x778950 85.52, Load_MFCI 83.47,
  Load_MSCI 78.10, Load_CBPZ 96.77.
- Init.CPP after Init279: Draw_Loading_Screen 0x516560 99.63, 0x516E70 97.62, Select_Game 93.08 (scorer ceiling),
  Allocate_Surfaces 0x519500 77.26; Init_Game 0x5116A0 and 0x519E70 not drafted.
- VQA task.cpp after VQA280: plan refused because VQA_Open wrapped a call in `#pragma inline_depth(0)` copied from TibSun
  (a reconstruction pragma is not evidence; VQA285 redoes it). VQA_Reset 0x77C7D0 71.6 (register choice).
- Session.CPP after Session282: Read_Scenario_Descriptions 0x670C50 94.54 (true body 2142 B; only the wcsncat count
  fold `0x2B - used` vs inc/mov 0x2C/sub remains; needs 5+ pending inline sites after the INIClass), ctor 0x66E380 98.59,
  Allocate_Ports 0x673090 87.47.
- VQA task.cpp landed via VQA285 (the inline_depth pragma was not needed). VQA_Reset 0x77C7D0 75.68 (stop in esi).
- VQA unvq.cpp after VQA284 (NOTES, w/; joined rows need body_bytes through the final ret + bound_evidence, tails under
  allow_split): UnVQ2_C0_4x4_TRANS 0x77D940 95.52, UnVQ2_C4_4x2 0x77D5B0 86.84 (VC6 chains the 0x2000 masked block in
  place), UnVQ2_C0_4x2_TRANS 0x77E5B0 85.59, UnVQ2_C4_4x4 0x77D0C0 74.04, UnVQ2_C0_4x4_KEY 50.60; 0x77E1A0 and 0x77E9E0
  not drafted. Load_CBPZ 96.77 (VC6 canonicalises the address sum). VQA library parked (slow register hill-climbs).
- Init.CPP after Init283 (Init_Game landed 4a7917ca). Owner judgement: Init_Game calls empty file-static Init_Heaps and
  Init_Threads; Init_Heaps is a real static called at that point in Westwood's RA INIT.CPP (RA2's heaps are dynamic, so an
  empty body is plausible); Init_Threads is only in TibSun. Accepted as evidenced source, not empty steering calls.
  Init_Theater 0x519E70 77.74 (register allocation), Draw_Loading_Screen 99.63, 0x516E70 97.62, Select_Game 93.08,
  Allocate_Surfaces 77.26, 0x516F00 95.15, Init_Rules 45.98, 0x5173C0 (7807) not started.
- ownrdraw.cpp after OwnrDraw286: push-button proc 0x5F42D0 70.01 (frame slots; map in NOTES), progress 0x5FAFF0 76.92 in
  file context, Edit helper 0x5F2120 86.03.
- Scenario.CPP after Scenario289: Fill_In_Data 0x65CDD0 99.18, Clear_Scenario 0x65D370 99.66 (jge vs jae), Wait_For_Players
  90.40, Scan_Place_Object ~48.6, NoInit ctor 64.00. Rules.CPP: AudioVisual 0x643E10 ~48; Sides 0x64BC10 matches only with
  a DynamicVectorClass::ID/Count() header change (Vector223 found Count() adds a COMDAT in 144 units: owner decision, held).
- UnitClass after Unit288 (NOTES, map.txt): Explode 0x6FD3A0 99.33, Read_INI 0x706AE0 99.15, Desired_Load_Dir 0x704730
  68.92, Mission_Harvest 0x7025A0 76.70 (draft has steering: rewrite from TibSun). Slot 260 0x7053F0 is 5651 B with no
  inventory entry. By-value arguments fixed operand order (file-local operator< and Unit_Adjacent_Cell).
- Tactical.CPP after Tactical290: caption/timer drawer 0x6A5280 99.18, ctor 0x6A24B0 99.02, Render_Fogged_Objects
  0x6A3D00 59.46 and Render_Terrain 0x6A4350 51.05 (Coord_Snap CoordStruct ctor 0x41B630 out of line in the original),
  Register_Dirty_Area 0x6A3020 29.40 (second Union out of line); 0x6A9F50 take-over exact, lands with 0x6A3D00.
  The original inlines less here: helper sources are wordier (Inline293 studies it).
- ownrdraw.cpp after OwnrDraw292 (NOTES, c/, hdr/ overlay): Edit proc 0x5F1900 96.47 (which copy of the shared
  SetWindowLongA tail VC6 keeps), NewEdit 0x5F22A0 57.91, tab proc 0x5F0F40 42.51 (Bucket_Index out of line at 0x601C30),
  progress 0x5FAFF0 76.92, push-button 0x5F42D0 70.01. Static/ScrollBar/trackbar/ComboBox/ListBox not started.
- Scenario.CPP after Scenario291: Clear_Scenario 0x65D370 99.66 (jae vs jge on the inlined unknown_6612c0 range check:
  VC6 types the derived induction variable signed), Wait_For_Players 90.40, Scan_Place_Object 48.62 (try a FacingType
  enum with operator++), NoInit ctor 64.00. TeamClass 0x6B8BB0 still has a local extern of 866160 (scenario_tags.hpp).
- UnitClass after Unit294 (zero bytes; NOTES, w/, o/mh.asm): Explode 0x6FD3A0 99.33, Read_INI 0x706AE0 99.44 (bridge height
  is 0xAD057C), What_Action 0x703BD0 63.20 (no gotos; edi/ebp swap, frame 0x14), Desired_Load_Dir 68.92. Mission_Harvest,
  Per_Cell_Process, Assign_Destination need the inline COM query model (ComPtr297); Tunnel_AI needs FootClass::unknown_575
  signed char, out-of-line CoordStruct operator- 0x4348F0 with UnknownVector3::Length 0x41B780 as one type; Draw_It needs
  a slot 67 rename (Point2D const &, Rect const &).
- Map.CPP after Map295 (one TU population-3061; NOTES unit table): exact but blocked Local_Sector_Index_To_Cell 0x55AE50
  ("Unsupported independent bound"), crate-near-cell 0x54E580 (bound), Is_Same_Cell_Zone 0x54F7C0 (bool 5th param rename);
  misses Pick_Random_Location 0x559EB0 44.83, Closest_Edge_Cell 0x5689D0 46.64, In_Local_Radar 0x55A590 56.16.
- COM pointers after ComPtr297 (zero bytes; NOTES, model/shared): a faithful VC6 comip.h model of com_ptr.hpp (every member
  in-class; layered _QueryInterface/Attach/_Release/_AddRef; checked operator->) keeps 14 of 18 COM populations exact and
  makes the Unit/Mission_Harvest inline query natural. Four accepted functions inline more under it: FootClass::Load
  0x4C9D10, Aircraft 0x416420, Infantry 0x507530/0x500350 (ComPtr299 re-matches them). VC6 COMIP.H/COMDEF.H/COMUTIL.H were
  extracted read-only from the user's VS6 ISO into the ignored toolchain media folder.
- CellClass after Cell296 (NOTES): Draw_Overlay_Shadow 0x474830 exact once Overlay_Draw_Offset 0x475440 stays out of line
  (its real source is over the auto-inline cap; no natural form found) - unblocks 0x474EB0, 0x475100, 0x4749C0; Init_Light
  0x479440 needs inline Point2D::Length + take-over of 0x47D060 (population-1905); Bounce_Direction 0x479AC0 95.49;
  Cell_Render_Rect 0x4752B0 needs the real IsometricTileTypeClass slot 39; Init_Drawer rename (LightConvertClass*) pending.
- Tactical after Inline293: Register_Dirty_Area 0x6A3020 35.48; Render_Shroud 0x6A3EF0, Wipe_Depth 0x6A33F0 not drafted.
  Adding any member to CellClass broke the full build in another unit (repro in Inline293 NOTES).
- COM pointer model after ComPtr299 (zero bytes, parked by the stop rule; NOTES, v/in, unit/, model/): 15/18 COM
  populations exact under the comip model. Infantry: callers 0x507530/0x500350 become exact by calling 0x508D00 (TibSun
  Is_JumpJet) in model form, but 0x508D00 itself is 78.57 (success-path Attach->_Release inlines; 1-3 extra pending sites
  after the ctor fix it). Foot Load 0x4C9D10 85.41 (needs >=3 more sites after OleLoadFromStream), Aircraft 0x416420 63.48
  (1-2 more sites after Link_To_Object). Find the natural missing sites, then land model + overlays in one round.
- Map.CPP after Map298 (NOTES, w/, hdr/): Set_WasUnderBridge_Flags 0x568B00 58.10 (first Adjacent_Cell sum out of line
  0x42ADD0, ours calls the Cell ctor 0x42AD30 out of line: /Ob2 budget); Closest_Passable_Cell 0x568ED0 82.98 (inner-loop
  registers); Map295 misses 559EB0 44.83, 5689D0 46.64, 55A590 56.16. Undrafted: 549C20 (needs 549C50 signature), 5658C0,
  54A8F0, 5651E0, 567AE0, 55B060, destroy-bridge twins 551470/551810/551DD0, 5502E0 (2570).
- CellClass after Cell301 (NOTES): Draw_Overlay 0x4749C0 62.74 (needs CellClass +0x68 as Rect, slope-shape table 0xA52EB0
  conflicts with unknown_globals.hpp's single pointer; register allocation left); Init_Light 0x479440 83.65 (frame 0x2c vs
  0x3c, one shared CoordStruct slot; Point2D::Length takeover probably unnecessary); Closest_Free_Spot 0x4764B0 undrafted.
- Tactical after Tactical300 (NOTES, w/): Render_Shroud 0x6A3EF0 96.25 (moved-rect Y first); Get_Selectable_Object
  0x6AA990 90.07 (stack slots); Register_Dirty_Area 0x6A3020 65.58 (needs bool rename first; second Union inlines); ctor
  0x6A24B0 99.02. Inline members added to rect.hpp broke another unit's full build for Tactical300 (not bisected), yet
  Cell301's Point2D operator+/+= landed exact.
- FootClass after Foot302 (NOTES, w/): Can_Reach slot 102 0x4C8730 98.31 (one load scheduled late); Mission_Guard_Area
  slot 130 0x4C5900 83.70 (Delete 0x454B20 must stay out of line; needs 0x4CE210 re-owned from population-19);
  Mission_Hunt slot 132 0x4C48E0 80.95; Draw_Action_Line 0x4CAB90 74.06 (one Rect slot too many). Seeded: slot 78 0x4C61A0.
- Map.CPP after Map303 (NOTES): 0x549C50 (1,208 B, TibSun Sight_From) EXACT in unit context but declaring DisplayClass slot 38
  0x49A0F0 / RadarClass slot 37 0x62FCA0 in map_view.hpp breaks another unit's full build (unit unknown; header saved as
  map_view_with_slots.hpp); destroy-bridge twins 0x551470/551810/551DD0/5521A0 69.08 (/Ob2 budget, like 568B00); 5502E0 undrafted.
- FootClass after Foot304: undrafted 0x4CB110 Execute_Waypoint_Path 1465, 0x4C3000 Basic_Path 2246, 0x4C3950 2174,
  0x4C4C30 Approach_Target 3279, 0x4CBB40 1467; Foot302's misses unchanged.
- FootClass after Foot305 (NOTES; overlays hr, hb): Basic_Path 0x4C3000 91.99 (needs MapClass::Unknown_005502E0 arg8-11 as
  bool, a rename over 18 callers; then block-1 register allocation); slot 102 98.31; 0x4C4C30 (3279) and 0x4CBB40 (1467,
  needs DiscreteDistributionClass and the unit's COMDATs 0x4CE710/0x4CEA90/0x4CEAF0/0x4CEB30) undrafted.
- Header cleanups unblocked by Hdr306 (no byte credit, full builds passed at 55325943): Point2D::operator/(int) into
  rect.hpp (c2/hdrA + c2/w/6a33f0.cpp), Rect::operator+= (c2/hdrB), CellClass::Fetch_CellID member (c3/hdr).
- TechnoClass (Techno320 NOTES, 0 bytes): slot 248 health bar 0x6C3F00 40.61/85.8 shape (rename spec ren/techno320-ren1.json retypes slots 248/249; operator/ ctor goes out of line only with ~16 more pending inline sites), 0x6D7D20 Should_Use_High_Arc 89.87/100 shape (operand load order), 0x6CA340 96.08.
- BulletClass (Bullet322 NOTES, 0 bytes): Draw 0x4610D0 98.55 (w/draw_best_98.91.cpp, two scheduling diffs), AI 0x45F710 (6438 B) 43.37 first typed draft (frame 0x150 vs original 0x198; stack-slot map in NOTES; hdr/ overlay bullet.hpp additive). Shrapnel 0x462C50 is Windows near-miss work.
- AnimClass (Anim323 NOTES, 0 bytes; second zero handback after Anim162, unit parked): 0x4237B0 Next_Flaming_Guy_Coord 93.56/100 shape (needs a cell-left adjacent helper under its own name, not RA2_ADJACENT_CELL), ctor 0x420110 97.36 (Center_Coord Z register only). Not started: 0x423120 Flaming_Guy_AI, draw 0x420E50, AI 0x421710.
- OverlayClass (Overlay324/375 NOTES; unit otherwise complete; parked after Overlay375): Mark slot 71 0x5DA970 (true body 3251 B, ret 4 at 0x5DB620) 98.61 honest best (Overlay375 w/best_mark_member_sum.cpp, member Cell sums; rows 0x350/0x416/0x7DC/0x844 look like compiler context, untried levers in NOTES) (w/best_mark_ts_helper.cpp, 11 rows; the 99.07 two-helper draft is steering). Residue: 16-bit Cell addition operand order in the two low-bridge copies. Landing needs the atexit thunks 0x5DB660/650/640 taken over from population-67 seeds and a 1-byte row 0x5DB630.
- Particle family (Particle325 NOTES, best/): Fire AI 0x60C7C0 97.07 (only TargetCoord's 12-byte copy from the out-of-line 0x41B630 temporary differs: needs the coord.hpp CoordStruct(int,int,int)/UnknownVector3 identity question settled, owner decision; a reference cast reaches 98.17 but is not source), ParticleClass ctor 0x608440 91.21, Spawn_Particle 0x60B2D0 82.98 (edi/ebx swap), slot 67 0x609D10 66.55, Smoke AI 0x60BB70 38.32; Spark AI 0x60B670 is 1277 B (inventory split at operator new). Smoke/Spark: original calls DVC<ParticleClass*>::Add 0x60D050 out of line at the spawn sites.
- AircraftClass (Aircraft321 NOTES; r1-r3 landed 3,055 B): Good_Fire_Location 0x418F10 99.21 (alt.Y load order), Select_Landing_Destination 0x4185B0 79.51 (frame 0x4C vs 0x44), radio 0x418840 93.01, render 0x4141C0 90.30; not attempted 0x415790 slot 221 (with helper 0x41B6E0 97.14) and 0x4178A0 slot 126. Re-score inside the whole unit (splice.py): the r1 auto_inline(off) on 0x41B630/0x41B780 changes inlining there.
- TeamClass AI 0x6B7AD0 (Team331 NOTES, w/TeamClass_AI_006b7ad0.cpp, chk.sh): 91.32 at LEN=3460, all code instructions match in a lone compile; last whole-population check missed only the AI row (reason unread). Needs Team331 ren1 (bool handlers, queued), team.hpp handler decls + Timer_Value, Team327 r2, 0x6BD990 taken over from population-42 (allow_split), the 0x6BADC0 if/else rewrite, @ref for the debug string 0x7F6DC4. d/r1 there is an unfinished draft folder: do not land. Other handlers: 0x6BDAA0 95.67, 0x6BD240 93.13, 0x6BCBB0 88.06 (needs house.hpp decl, codex4), 0x6BB5F0 85.10 (needs techno.hpp UnknownCargo::How_Many), 0x6BE010 76.32, 0x6BE440 65.81.
- Init.CPP after Init328 (NOTES; unit 0x5116A0-0x51DA28 otherwise accepted): Init_Theater 0x519E70 99.68 (TS min(12 + s/prog_step, 25) through Westwood's min template, needs a shared home for it plus Init283's color_scheme.hpp addition; last push/mov ecx order), 0x516E70 97.62 (same order inside inlined 0x517370), Allocate_Surfaces 0x519500 71.67 (DSurface ctor int third parameter rename). Lesson: re-score plateaus after their blockers land.
- ownrdraw.cpp after OwnrDraw330 (NOTES, h1/ overlay): Draw_Dialog_Back 0x5FEE70 81.90 and dialog setup 0x5FF7E0 41.71 are inline-budget misses (the original calls Bucket_Index/Get out of line at later lookup sites; the TU setters likely use Get, not Find); BitFont text draw 0x5FE1B0 57.93 (needs od330-ren1); 0x5FFB00, 0x600830 not started. Owner note: "inline sites that cost nothing" would be steering (LANE_BRIEF), so the next idea must be real source.
- BuildingLightClass (Light332 NOTES; second zero handback after BLight150: parked): ctor 0x432FC0 73.59 (needs one natural inline site after the second Coord_Along_Facing in 0x4341D0, plus the ID(this) loop register swap), AI 0x433970 78.68 (frame slots; four invented helpers), slot 67 0x433380 54.51.
- OWNER DECISION (coord.hpp): whether CoordStruct gets an out-of-line (x,y,z) constructor (0x41B630) and Length (0x41B780), or TS's separate Coord type (UnknownCoord434820 with conversion). Blocks Particle Fire AI 0x60C7C0 (97.07), BuildingLight slot 67 0x433380 and likely its ctor; see coord.hpp's 0x41B630/0x434820 note and the Aircraft unit's auto_inline(off) rows.
- AircraftClass after Aircraft329 (NOTES): Fire_At slot 221 0x415790 94.29 (frame 0x64 vs 0x6C, needs a bullet.hpp BulletVelocity::Get_Pitch member decl for helper 0x41B6E0, which is 87.32 with the 4-byte UnknownFacingDir vs Air146's 97.14 with a 2-byte direction: owner decision on the direction type), render slot 67 0x4141C0 91.41, slot 126 0x4178A0 not attempted.
- VeinholeMonsterClass (Vein333 NOTES; second zero handback after Vein270: parked): Load_All 0x711E60 99.21 (push ebx before lea ecx), Build_Growth_Queue 0x7115B0 98.39 (facing/node spill slots), Draw_It 0x710880 81.32, dtor 0x70FDF0 68.38, AI 0x710250 64.19 (timer ctor 0x463F80 goes out of line only under a tighter inline budget). AI needs `bool Unknown_005680A0(Cell const &, int)` in map_view.hpp (codex3's header). The older "0x711D20 85.71" entry is stale: 0x711D20 is accepted.
- RadarClass after Radar334 (NOTES): Plot_Radar_Background 0x631600 99.14 (needs RadarClass +0x1244 as Rect, h3/; ctor 0x62EDE0 then needs unknown_1244(0,0,0,0), exact in w/dede0.cpp), Resolve_Radar_Point 0x632AA0 98.10 (real signature void (Point2D const&, Cell &, TechnoClass *&)), slot 29 0x630840 89.43, slot 53 0x62F310 90.22, 0x634670 75.33 (true body 758 B). Not drafted: dialog proc 0x6340F0 (+0x634310), 0x630B70, 0x632000, 0x633210, RTacticalClass::Action 0x62FE30.
- ownrdraw.cpp OwnrDraw326 r2 (2,251 B: 0x5FD290, 0x5FE7C0, 0x5FF430 + header inline Blend_Color with two function statics) is NOT landed: accepted 113/113, but the full build then refuses UnknownMapGenerator 0x587CF0 (and 0x589AC0) "DIR32 not at original operand boundary" for unknown_map_random_a705c0, reproducibly (both lanes saw it too). Map generator does not include the header; suspect the inline function's statics (COMDAT .bss) shifting data symbol resolution. OwnrDraw330 r1 (0x5FE490, 806 B) depends on r2 and is held with it. Init328 r1 (Parse_Command_Line/Init_Rules, 3,244 B; session_state.hpp bit-fields, win32_api.hpp DialogBoxParamA) hit the SAME refusal (0x589AC0+211 DIR32 for unknown_map_random_a705c0) after its 103/103 acceptance, so the cause is likely in the map-generator rows' fragility (landed through codex1 r343-r373), not in either round: any new population/data may shift it. Next owner: reproduce on HEAD + Init328 r1, read the refusal against the map generator object, fix there; then reland the three held rounds (private/tools/landing-queue-held.txt).
- Power.CPP is complete except PowerClass::Draw_It 0x61C8C0 89.69 (Power338 NOTES, w/a0.cpp; the x-shift ternary must be computed in eax then copied to ebx; ~80 variants tried; untried: an int-width conversion VC6 keeps, or another type for id_source.hpp unknown_2239). PowerClass's other open vtable slots are inherited Radar/Display/Map bodies.
- RadarClass after Radar335 (NOTES; r1 Plot_Radar_Background queued): Compute_Background 0x630B70 95.56 (true body 1746 B, body_bytes; needs rename w/ren1-prepared/spec.json to Rect (Rect const&, Rect&, bool) and Westwood's min template in a shared header), Resolve_Radar_Point 0x632AA0 98.10 (header copy only, h5), Plot_Radar_Pixel 0x632000 74.03 (frame 0x30 vs 0x20). OWNER DECISION: a shared home for Westwood's `template<class T> T min(T,T)` (also needed by Init_Theater 0x519E70 99.68).
- AircraftClass after Aircraft336 (NOTES; slot 126 0x4178A0 queued): render slot 67 0x4141C0 91.41 (scheduling only), BulletVelocity::Get_Pitch 0x41B6E0 87.32 (original writes the word straight into the hidden return slot; bullet.hpp decl in hdr/), Fire_At 0x415790 94.29 (lands only with 0x41B6E0). Direction type decided: 4-byte UnknownFacingDir (Dir_To_* read 32 bits; slot 126 matches with it).
- FRAGILE ROWS (Dir337, 2026-10-31): UnknownMapGenerator Generate_Rural_Buildings 0x589AC0 and Generate_Urban_Buildings 0x587CF0 match only for some counts of earlier declarations in their TU (k unused externs: Rural fails k mod 64 in 3..8, Urban 9..11). Any header addition seen before them can break the full build (spill/reload placement in the 60-try loop shifts a reloc by 7 bytes). codex1 asked for a residue-independent shape; until then rounds that trip it are held (private/tools/landing-queue-held.txt) and retried after each HEAD change. Placement games to dodge it are steering.
- Tab/Scroll/Mouse after Scroll346 (NOTES, v/; Mouse.CPP complete; other open vtable slots are inherited Display/Radar/Map bodies): Tab 0x6A1880 97.30 (flag stores sink below the vtable load), 0x6A1AB0 88.10 (/Ob2 budget: 0x6A1270 inlined 5x vs 4x; 0x6A20C0 ToolTip() copy follows it), Scroll 0x669650 63.85 (needs tactical.hpp Unknown_006AA990), 0x669EC0 82.07 (this in esi vs edi).
- Tactical.CPP after Tactical342 (NOTES; ren2 + r1 Register_Dirty_Area queued, with an additive vector_elements.hpp DirtyAreaStruct ctor accepted by the owner): next is Render 0x6A45A0 (3,288 B, TibSun Render, no known blocker); then the projection family 0x6A27A0/0x6A29D0 (unblocks Draw_Overlays 0x6A7350 79.10, Draw_Placement 0x6A5670, Draw_Objects 0x6A93F0, Setup_Trigger_Scroll); Pixel_To_Cell 0x6A6BD0 44.11 needs 0x6A2900 taken over from population-2850; 0x6A7E80 needs cell.hpp lines (0x47CB50 bool, +0xFC PixelFXClass *).
- OWNER DECISION (user, 2026-10-31: retry, then retire): codex1 r405 retires Generate_Urban_Buildings 0x587CF0 (1,029 B) and Generate_Rural_Buildings 0x589AC0 (1,081 B) back to scaffolding (2,110 B less credit) so the held rounds can land; callers in populations 3187/3189/3192/3234 bind them by original address. Both return to codex1 as open misses (former sources under codex1 d/r405/misses): any landed shape must be residue-independent (Dir337 REPORT, build/class-work/Dir337/REPORT.md).
- RadarClass after Radar344 (NOTES; r1 Fetch 0x634C10 + Radar335 r1 queued): Compute_Background 0x630B70 96.19 (Westwood min template only for surf_right/surf_bottom, the rest is the always.h MIN macro; Radar335's rename spec needs rebuilding), Resolve_Radar_Point 0x632AA0 98.10, Plot_Radar_Pixel 0x632000 74.03, slot 29 0x630840 89.43, slot 53 0x62F310 90.29, 0x634670 75.33. Undrafted: dialog proc 0x6340F0 (one body, 1395 B, 0x634310 is inside it), Render_Radar 0x633210; RTacticalClass::Action 0x62FE30 needs map.hpp/declaration lines (codex3 holds map.hpp). Lanes' check_plans copy the owner's uncommitted landing state: run lane checks between landings when possible.
- Type classes after Types347 (NOTES; Aircraft/InfantryType complete; r1 UnitType ctor 0x70A600 + Get_Voc_List 0x50B610 queued): BuildingType Get_Draw_Rect 0x45E290 + Get_Frame_Rect 0x45ED50 (~1.3 KB) 98.65 after Types349 (w/bt/e5.cpp, w/hdr; one Union compare register swap left; family parked after Types349's zero handback) with shape_file.hpp additions (ShapeFileFrameStruct::Get_Rect, ShapeFileStruct::Get_Count: owner-accepted as additive, verify other Get_Frame_Rect users with the full build); TechnoTypeClass::Load 0x6DE260 99.64 (ebx/ebp), UnitTypeClass::Read_INI 0x70AB40 49.87, Damage_Smoke_Offset 0x6DF6C0 60.00.
- Display339 r1/r2 (Constrained_Look 0x49E1D0, Center_Map 0x49E3B0, Help_Text 0x49E610; 1,340 B) are held for a rebase onto Display343 r1: with their coord.hpp/map_cell.hpp/display.hpp changes the full build also refuses UnknownPathEstimator 0x428370 ("Complete compiler extent differs at +f0", the Hdr306 type-count-sensitive row; its unit includes cell.hpp -> coord.hpp). Next Display lane: rebase them, bisect which header addition flips 0x428370. Display343 also left Read_INI 0x49CFD0 (rename + Straw takeovers), Calculated_Cell 0x49A700 (bool rename; vector_class member definitions decision), Mouse_Left_Up 0x49B0F0 (no blocker).
- CellClass after Cell345 (NOTES, w/; r2 queued, 1,516 B): Bounce_Direction 0x479AC0 95.49, Spread_Tiberium 0x478A40 85.84 (renames 478ba0/47c3a0/478a40), Cell_Techno 0x471660 70.86 (take over Point2D::Length 0x47D060 from population-1905), Is_Near_Tunnel_ES/NW 0x479F70/0x479CF0 64.34/46.30 (inline budget), Occupy_Down 0x473B30 38.63; Incoming 0x476920's threat parameter is really CoordStruct const & (rename of six callers). Blocked: tile-draw family needs the real IsometricTileTypeClass instead of the map_cell_view.hpp stand-in; 47cc10/47c930 need the COM pointer model.
- OWNER DECISION (2026-10-31, reversible): CoordStruct::operator/ may become an inline member in coord.hpp (TibSun `(coord - bestc) / (n - 1)`) with Techno row 0x6D9770 kept as the out-of-line copy its unit emits (no accepted region calls it). This replaces Display339's Quotient stand-in, which with += and /= tipped UnknownPathEstimator 0x428370 (count effect, Display350 bisect), and makes Center_Map 0x49E3B0 exact with `sum / n`. Lands only if the full build stays exact; codex3 holds the Techno population and is told.
- DisplayClass after Display350 (NOTES; r1 Constrained_Look + Help_Text on Display343 r1 queued): Mouse_Left_Up slot 46 0x49B0F0 59.86 (with the verified +0x11C8 RGBClass WaypointColor header change; merge of duplicate Set_Default_Mouse blocks across the two switches; cell in ebx), Read_INI 0x49CFD0 not started (map_view.hpp Read_INI_0049CFD0 is codex3's).
- Tactical.CPP after Tactical348 (NOTES; r1 projection family 0x6A27A0/0x6A2870/0x6A29D0 + Setup_Trigger_Scroll queued after Tactical342): Render 0x6A45A0 41.62 (global register allocation; needs house_screen.hpp +0x1EC CDTimerClass<FrameTimerClass>, techno.hpp unknown_list_a40c20, super.hpp SuperStateStruct +4 unsigned __int64); merging population-2850 into Tactical.CPP's 3242 accepts 58/65 (drop 0x6A9170's redeclared extern; Wipe_Depth and six Render_* passes inline 0x6A27A0 which the original calls out of line: the next blocker, gating Draw_Overlays 62.31, Pixel_To_Cell, Draw_Placement, Draw_Objects). Pending rename round: 0x6A27A0 Coord_To_Pixel_Absolute, 0x6A29D0 Coord_To_Pixel, 0x6A2CB0 Setup_Trigger_Scroll, 0x6A45A0 Render.
- BulletClass AI 0x45F710 (6,438 B) after Bullet352: 59.05 (w/ai_best_59.05.cpp, hdr/), frame 0x180 vs 0x198; main gap: VC6 copy-propagates the two new_velocity copies the original keeps (TibSun TVelocity3D shape in hdr4/ brings back one; hdr4 changes BulletVelocity used by 10 accepted files: whole-population checks first). ~2.5 h of its 4 h time box used. Shrapnel 0x462C50 53.52/66.76, Draw 0x4610D0 98.55.
- CellClass after Cell351 (NOTES; r3 queued after Cell345 r2): the large unrecovered Cell function around 0x4770xx-0x4786xx carries five of the bit-0 spill sites (VC6_MATCHING_NOTES "Dead byte spill"); Init_Light 0x479440 83.65 (frame), ctor 0x470F10 86.43 (bitfields?), Bounce_Direction 0x479AC0 95.49, Spread_Tiberium 0x478A40 85.84 (renames).
- DisplayClass after Display353 (NOTES; r1 Center_Map + Techno plan queued): Mouse_Left_Up 0x49B0F0 61.44 (both jump tables decoded; VC6 merges the duplicate 0x23 block the other way and never merges normal case 1 into the shadow 1,5 block; the is-techno bit tests store the masked byte to [esp+0x28]); Read_INI 0x49CFD0 waits on map_view.hpp (codex3). DisplayClass parked for Mac lanes until one of those has a new lever.
- BulletClass (parked: AI's 4 h time box used up, Bullet322/352/355 NOTES): AI 0x45F710 best structure w/ai_switch_u0db_ms80.11_hdr4.cpp (post-flight dispatch is a switch, TibSun bullet.cpp 764; judge by ms.py/calls.sh, diff_candidate's aligner desyncs), still new_velocity copy-propagated; Shrapnel 0x462C50 66.06 (frame 0xB0 vs 0xA8; Direction_Of target coord copies only X); hdr4/e6 change BulletVelocity (10 accepted users): whole-population checks first.
- Tactical.CPP after Tactical354 (NOTES; ren1 + r1 merge of population-2850 into 3242 queued, 0 new bytes): Pixel_To_Cell 0x6A6BD0 42.06 (27A0 out of line for the unused abspixel at first level), Draw_Fence_Placement 0x6A5D70 57.45, placement drawers 0x6A6010/0x6A6290 undrafted (share Fence's loop), Draw_Overlays 0x6A7350 needs cell.hpp 0x4749C0 (requested from Cell356), Render_Shroud 0x6A3EF0 needs alpha_shape.hpp Draw_In_Area, Render 0x6A45A0 41.62, Get_Selectable_Object 0x6AA990 90.07.
- Leaf classes after Leaves358 (NOTES, best/; r1 Wave Brighten_Pixel, Terrain Read_INI, Radio ctor queued; Smudge and Radio complete): Terrain slot63 0x6E4430 88.79, Wave Set_Laser_Pixel 0x721B00 84.72 (pack order), Wave Load 0x7221D0 79.67 (DVC(0,0) ctor 0x7246D0 must stay out of line), Draw_Laser 0x722CB0 43.47; not started Draw_Sonic 0x7225B0, Wave_Recalc_Affected_Cells 0x723360 (Lerp 0x7220C0 by-value rename first), Build_Wave_Shape 0x7238B0. Westwood's template min/max (JSHELL.H) is now needed file-locally in three units (Radar, Init, Wave): a shared header for it is a pending owner choice.
- CellClass after Cell356 (NOTES; r2 Bounce_Direction + Init_Light queued): ctor 0x470F10 97.98 (bitfield unions at +0x12C/+0x140 and unknown_118 0xFF; only lea edi / mov ecx order in two memsets; overlay hdrB not yet full-built), Spread_Tiberium 0x478A40 85.84, ZBuffer drawers 474260/474510 not started; Goodie_Check 0x476CC0 is ONE function of 6,545 B (+switch data, full extent 6,672 B, ret 4 at 0x47864E and 0x477721) holding all five bit-0 spill sites: a dedicated study, crate tables in NOTES.
- Sidebar.CPP after Sidebar357 (NOTES, w/us.py whole-unit scoring; r2 Blit 0x67D420 + 0x6822B0 queued; ~13.7 KB still open): slot 54 0x67E210 99.04 (row-count order), slot 34 0x6819A0 68.34, AI 0x67DC90 65.13, slot 33 0x681ED0 64.89, 0x67CA50 45.57 and Add 0x67C530 48.09 (depth-first inline budget: original keeps nested Deactivate out of line and expands 0x67C850), caption 0x682140 44.12; untried StripClass AI 0x67F050, strip draw 0x67F800, recalc 0x6802D0, SelectClass::Action 0x6809F0 (8.9 KB, TibSun shapes).
- Tactical.CPP parked after two zero handbacks (Tactical354 merge-only, Tactical359; NOTES): Render_Shroud 0x6A3EF0 95.62 (alpha_shape.hpp Draw_In_Area decl, overlay hs/; moved rect Y first), Get_Selectable_Object 0x6AA990 90.07 (real body 461 B), Wall drawer 0x6A6290 61.23 (original 0x6A27A0 goes through the TacticalProjection(int,int) ctor 0x6A2740: a Rectangular_To_Isometric shape on that ctor that keeps the Y store/reload is the next lever), Fence 0x6A5D70 57.45, Firestorm 0x6A6010 40.21 (this in ebx; body-size budget), Pixel_To_Cell 42.06, Render 41.62, Draw_Overlays waits on cell.hpp 0x4749C0 (in Cell356 r2, queued).
- CellClass after Cell360 (NOTES; r1 ctor, ren1 shroud/fog names, r2 Draw_Fog_Shape queued): Goodie_Check 0x476CC0 block map ready (18 crate cases, jump tables, offsets, five bit-0 spill sites, headers needed); 0x474260 Draw_Shroud_Or_Fog_Shape has an ebp frame and compares against both the dword at 0x79DAD0 and an immediate 0xFE: likely a C function with an __asm block (handwritten-assembly ledger candidate, owner to classify); Spread_Tiberium 0x478A40 85.84.
- Sidebar.CPP after Sidebar361 (NOTES, w/us.py; r1 StripClass::AI 0x67F050 queued): slot 34 0x6819A0 98.22 (rows order: original subtracts the 18/26 term before abcd64; same puzzle as the draw), strip draw 0x67F800 87.03 (structure matches; registers), slot 54 0x67E210 99.04, Recalc 0x6802D0 35.99 (inlines 0x67CA50: lands with or after it), SelectClass::Action 0x6809F0 untried. Needs house_screen.hpp unknown_4e3660 / unknown_func_4eb580 / Is_Build_Limited (codex4 asked) and staged super.hpp/sidebar.hpp lines (w/hdr).
- WaveClass after Wave362 (NOTES, best/; one zero handback; ren1 Lerp renames queued): Set_Laser_Pixel 0x721B00 95.83, Draw_Laser 0x722CB0 52.67 (frame one slot short), Draw_Sonic 0x7225B0 40.47, Load 0x7221D0 79.67 (three more Load-level call sites push the DVC(0,0) ctor out: source unknown); Wave_Recalc_Affected_Cells 0x723360 blocked on the coord.hpp decision (inlined Lerps call 0x434820); Build_Wave_Shape 0x7238B0 undrafted (static Vector3 WaveSize[3][4], guard 0xAF9140, atexit 0x7241F0).
- Goodie_Check 0x476CC0 (4 h time box used up: Cell364/366/369 NOTES; best Cell366 best.cpp + hdrbest366/): 89.32; only the static Adjacent_Cell 0x47CFC0 at 0x47710E is inlined where the original calls it (next idea: model it as TibSun INLINE.H's global inline whose out-of-line COMDAT copy is 0x47CFC0, defined after Goodie_Check; recheck 476AC0 too) (shape 98.18), out-of-line call sequence exact; solved: UnknownCellCoord(Cell) built in place (maybe the same class as coord.hpp UnknownCoord434820: owner call), money case first in source, Is_Techno/Is_Foot inline in abstract_class.hpp (owner-approved additive), Length3 TibSun TPoint3D::Length helper, heal Take_Damage last arg 1. Left: gas Adjacent_Cell 0x47CFC0 still inlined, temporary slot order in reveal/fire/money/napalm/loop. Landing needs the Goodie_Check(FootClass *) rename and codex3-held map/map_view/techno/foot lines (Cell364 entry).
- Container templates after Templates363 (NOTES, scratch/ scans; r1+r2 queued, 2,175 B): template rows go in new template-only populations (a later VECTOR_IMPLEMENT_* define does nothing inside an existing TU); ctors as explicit specializations with the generic body plus @ref bindings. Open: UndoInfoStruct Resize 0x687030 72.97 / 0x6871E0 77.98 (needs a different UndoInfoStruct shape); rows that need a caller first: 0x726FD0 (Campaign ctor 0x725F40), 0x72CF20 (0x72BEF0/0x72BFA0), 0x6C08D0 (Suggested_New_Teams 0x6BED50), 0x56C2E0 (Map 0x563D80), 0x605640 ??_E; 0x62EA00 element type unknown. Next scans: Add_Head / Add_After / NoInit / copy-ctor shapes.
- Sidebar.CPP after Sidebar365 (NOTES, w/hdr overlay; r2 slot 33 + caption printer queued): SelectClass::Action 0x6809F0 (3,083 B) 66.86 / shape 96.25 (block order via inline UnknownFactory::Is_Building(); registers: index*0x30 in ebx, id in edi; frame 0x9C vs 0xA0); strip draw 0x67F800 89.23; slot 34 98.22 and slot 54 99.04 share the rows puzzle (flag in al and the 18/26 term subtracted before abcd64; ~25 variants in NOTES). Action needs house_screen.hpp 0x4EB620, 0x4EB770, 0x4E7070 and Available_Money via IHouse +0x24 slot 6 (codex4 asked).
- Container templates after Templates367 (NOTES, scratch/; r1 landed 5f27ff2d; family exhausted within reach): JShell Fatal 0x52EE00 exact locally but refused (.CRT$XCU via queue.hpp's header statics: move Unknown_00691320's declaration to a light header such as exit.hpp, add _iobuf/vfprintf/_iob/stderr to crt_stdio.hpp); ~710 B of IndexClass<int,CommandClass*> COMDATs need the command-table setup (gap 0x5174C0-0x51923F) and keyboard handler 0x5406E0 recovered first; UndoInfoStruct Resize 0x687030 78.57 (time box spent); 0x595D60 needs MixFileClass made non-template (RTTI).
- Sidebar.CPP after Sidebar368 (one zero handback; NOTES, w/): strip draw 0x67F800 90.46 (SelectButton index `(row*2 + ID*15*4) + col` with ID*15 spilled; VC6 factors to 2*(row+ID*30)+col), slot 34 98.22, slot 54 99.04 (abcd64 in edi vs ecx: allocator state), Action 0x6809F0 66.98 (wants the real FactoryClass from factory_class_decl.hpp; early return 1 not tail-merged in the original). Rows-puzzle lead: `unsigned short extra` with the if/else reproduces order and registers but adds an and eax,0xffff. Next: 0x67C530 48.09, 0x67CA50 45.57, or close the unit.
- IPX/ConnMan after IPX370 (NOTES, v/; r1 landed ec9be1db, r2 Store_Stats queued): Start_Listening 0x523C80 60.32 (Open_Socket inlined: original loads the 16-bit Socket as a dword into esi, masks late), Receive_Packet 0x5243D0 80.65 (prologue: ebx/edi pushed after the magic-number early return), unknown_slot17 0x524870 98.50; undrafted: stats dump 0x526D90 (2,208 B, 16 swprintf + Fancy_Text_Printf blocks), Service 0x525F60 (2,691 B; structural map in NOTES, needs OwnerTalkClass 0x63FB60/0x63F840 declarations). Guard names of function statics: read them from a whole-population compile ($S56), not diff_candidate's standalone $S17.
- Command keys (Keys371 NOTES, w/k5.cpp; parked): Keyboard_Process 0x5406E0 (636 B, MainLoop.cpp, population-261) 29.59 natural: shape recovered, only inline decisions differ (Search_For_Node out of line at all three lookups, Is_Archive_Same inline at the first two); needs ~120 IL of real code before the lookups plus 1-2 later inline sites, source not found; command registration 0x5173C0 is ONE 7,807 B function (to 0x51923E), 99.48 (ScreenCapture's implicit ctor out of line). Their IndexClass COMDATs wait on them.
- AircraftClass parked (two zero handbacks, Aircraft341/372 NOTES): only Fire_At 0x415790 94.29 (call pattern exact only with ~13-16 extra pending inline sites after ROT0's Set_Yaw; Position_Coord_004f3f40 supplies 7 naturally; frame 0x64 vs 0x6C), Get_Pitch 0x41B6E0 97.14 (TibSun member form with Horizontal_Speed, exact for 0x41B750), render 0x4141C0 91.41 remain. Member form needs a rename making rows 0x41B750/7C0/7F0/830/860 comment-only COMDAT rows and whole-population Bullet/TAction checks.
- IPX/ConnMan after IPX373 (NOTES, drafts/; one zero handback): Multiplayer_Debug_Print 0x526D90 (2,208 B) 80.57 / shape 98.42: everything matches except the original walks the global arrays with pointers relative to this (VC6 does that only when the indexed member array is at offset 0; Connection is at +0x28: a source form is missing); Start_Listening 0x523C80 85.25 (Open_Socket int socket: a rename), slot17 98.50, Receive_Packet 80.65, Service 0x525F60 undrafted.
- CCToolTip (parked after Tip130/Tip376, NOTES): Show 0x46DFC0 98.95 (VC6 reassociates the sum; with a pointer chosen from global Rects it subtracts Width first, the original X first as for an opaque pointer: try a Rect pointer from a member/global/function), Debug_Print 0x46E250 73.20 (left kept in edi; try an inline Rect/tagRECT builder).
- ownrdraw.cpp after OwnrDraw377 (NOTES; r1 0x5E9F00 queued): 0x5FF7E0 99.60 in the TU with every inline decision right (needs the TU setters 0x5EA230-0x5EAAA0 made inline Get-form, the out-of-class TibSun UnknownControlIndex::Get in a shared header checked against every TU user, and a name decision vs lobby.hpp's unknown_show_dialog_5ff7e0); one store order left. 0x5FFB00 is the common dialog handler (1,482 B incl. tables) 61.98, structure right, early sites get too much inline budget. Untouched: 0x600830, Static 0x5F2B50, ComboBox 0x5F4BA0, ListBox 0x5F6690, ScrollBar 0x5F9FB0, trackbar 0x5FB270.
- Near-miss pass NearMiss380 (NOTES, w/): no change on ten >=98% plateaus (all register allocation / scheduling): TechnoType Load 99.64, Init_Theater 99.68, Sidebar slots 54/34, Veinhole Load_All/Build_Growth_Queue (score with --length 740 / 1250), CCToolTip Show 98.95, Get_Draw_Rect 98.65, IPX slot17 98.50, Bullet Draw 98.55. Resume only with a structural idea (a real header type change or an inline found in Westwood/TibSun source), not spelling sweeps.
- FootClass after Foot379 (NOTES; r1 landed, r3 slots 132/130 queued; ~8.1 KB left): Basic_Path 0x4C3000 91.99 and Approach_Target 0x4C4C30 (3,279 B) wait on a codex3 rename of MapClass::Unknown_005502E0 args 8-11 to bool (asked); slot 102 0x4C8730 98.31; Draw_Action_Line 0x4CAB90 74.06 (needs foot.hpp decl, asked); 0x4C9FE0/0x4C6F10 need COM smart pointers. Owner accepted r1's file-local Tiberium_Value helper (a real call wrapper around Get_Tiberium_Value 0x47A230).
- Map.CPP after Map382 (NOTES; r1 landed, r2 Damage_Bridge + r3 Prune_Water/Get_Water_Mask queued; ~105 functions / 108 KB still open, unrec.py lists them; score inside the unit only): Get_Bridge_Zone_Connection_Cell 0x564F70 91.09, Find_Bridge_Span_End_Cell 0x5653C0 61.88, 0x565610 55.37, Place_Firestorm_Wall 0x56A480 62.82, Place_Wall 0x56A660 47.84 (map_techno.hpp stand-ins), Base_Region 0x550DC0 needs house_screen.hpp Which_Zone 0x4EAEF0 (codex4); next cheap: 0x55C2C0 (Build_All_Shores), 0x55C630 (Expand_Water), Firestorm_On_Path 0x569FB0.
- FRAGILE ROW (OwnrDraw381, 2026-10-31): Refresh_Wonline_Players 0x73FEE0 (codex2, population-3320) changes code after some owner_draw_dialog_control.hpp edits it does not use (adding a class or certain field splits + declarations; comments and renames are safe): a type-count-sensitive row like 0x428370. TU test in OwnrDraw381 NOTES (99.30 good, 99.23 broken). codex2 told. ownrdraw.cpp after OwnrDraw381: 0x5FF7E0 99.60 (import-pointer load before the global store), 0x601C50 Remove untried, UnknownPairIndex::Resize 0x6022A0 exact but parked on the fragility; large procs (Static 0x5F2B50, ComboBox 0x5F4BA0, ListBox 0x5F6690, ScrollBar 0x5F9FB0, trackbar 0x5FB270) and 0x600830 not started, seeds in s/.
- netshare.cpp after Netshare383 (NOTES, t/us.sh; r1, ren1, ren2, r2 queued; wol_chat.hpp is a pure move out of codex2's wol_sink.hpp): Options-string parser 0x5C3FF0 (~8 KB, sections mapped in NOTES, draft from t/3ff0.txt) not started; 0x5C7570 81.51 (frame 0x258 vs 0x1F4: the tail CCFileClass temporary doesn't share the case buffers' slot), 0x5CAE00 46.15, 0x5C67C0 91.87 (LEN=414), 0x5C5FF0 94.01, and unretried 0x5CA6C0 85.84, 0x5C71F0 87.67, 0x5C7EF0 73.91 (IChat slot 15 now available).
- netshare Receive_Game_Options 0x5C3FF0 (8,191 B; Netshare385 NOTES, c/3ff0.cpp; ~1 h of its 4 h box used): 64.58 (loose 80.10, shape 94.67, 2491/2495 instructions), all sections drafted; whole-function misses: register allocation (original esi=text, ebp=sender, ebx=copy, edi constant 0) and frame 0x3D8 vs 0x390 (slot map in NOTES).
- netshare 0x5C3FF0 after Netshare387 (zero bytes; NOTES, c/best.cpp 64.86, c/frame128.cpp structural base with receiver[128] frame 0x374 vs 0x390; t/lab.py, fmap.py, regs.py, slots.py): second zero-byte handback, STOP RULE applies. Entry `xor edi,edi` is the ternary-flags zero; any real Z section blocks it (our Z1 keeps copy in edi across the loop; original reads it from [esp+0x28]). Frame: VC6 reuses a slot only for objects <=2x its current size. Inline budget: original calls 0x40E160/0x40E180 out of line, ours inlines them and calls Unlink. Resume only aimed at a Z1 copy-from-stack form.
- Map.CPP after Map384 (NOTES; r1-r3 queued as r3, 4,101 B): every later Map.CPP plan must keep the header-static rows 0x55CBC0/0x567CC0 at symbol_prefix _$E63/_$E67 (a `new X[n]` of a class with a ctor uses an $E number). Open: Place_Shore 0x55CEF0 84.78 (block layout), Get_High_Ground_Mask 0x55BD70 18.44 (inline-budget gradient). Next: 0x54E8D0(+0x54E9C2), dispatchers 0x556BF0/0x556E30, twins 0x5576A0/0x5579C0 and 0x557CE0/0x558010, 0x55DCA0/0x55EDB0, 0x569B60(+0x569DAD), 0x567490(+0x56751B).
- ownrdraw.cpp after OwnrDraw386 (NOTES, c/, s/, plans p/; r1 landed, r2 queued): 0x5E9FA0 18.99 shape 100 (lookup node/key in swapped scratch registers), 0x601C50 Remove (needs 0x6027E0 Shrink row and the 0x600350 Release class settled), 0x5E7EB0 (Bucket_Index 0x602020 row), large procs 0x5F2B50/0x5F4BA0/0x5F6690/0x5F9FB0/0x5FB270 (seeds need Ghidra-type to real-type conversion and --length), 0x5FF7E0 99.60 (try the __fastcall callee probe). Findings: pointer-countdown fill loops give rep stosd/adc/rep stosw; an inline template max `a < b ? b : a` flips operand order where always.h's form does not.
- Map.CPP after Map388 (NOTES, w/, fix.py; r1 queued: 0x567490, 0x569B60): Close_Object 0x54E8D0 natural best 50.59 (a probe with one extra empty inline call after the second Distance gives 97.67, so the original has one more pending inline site there; needs CoordStruct Length; its local static takes $S57/$E58 = row 0x54EBC0 and shifts 0x55B520/_$E61, 0x55CBC0/_$E65, 0x567CC0/_$E70); destroy-low-bridge family 0x5576A0 51.67 (w/5576a0b.cpp; 0x5579C0, 0x557CE0, 0x558010 same shape, ~3.2 KB: loop counter in the dead argument slot, frame 0x34 vs 0x30); 0x556BF0/0x556E30 (TibSun Repair_Low_Bridge_Span shape) need member thiscall Cell::operator- (COMDAT 0x56AA40, X first) in coord.hpp. Check_Map declares MovementZoneNames (0x7D1A68) locally because ccini_extra.hpp cannot be included in the Map unit.
- netshare after Netshare390 (NOTES, c/, t/bytes.py, t/odis.py; r1 exact 0x5C67C0, 0x5C71F0, 0x5C7570, 0x5CA6C0 = 3,707 B): 0x5C5FF0 94.01 (c/s1.cpp; only the `name` and spilled loop-index slots swap, 10 variants listed; lands with Grow 0x5CDA50); 0x5C7EF0 75.82 (c/w3.cpp, c/w2.cpp; frame exact with function-scope `char options[256]`; ours keeps zero in ebx where the original keeps 0x1C7 through both loops, and the NAT/IP blocks and Z3 send land at the end; needs WolUnknownIdentifier and unknown_identifier_a71b18 moved from wol_sink.hpp 395-396 into wol_chat.hpp, a pure move requested from codex2); 0x5C3FF0 parked; 0x5CAE00 46.15 not retried.
- ownrdraw.cpp after OwnrDraw389 (NOTES, c/, tu.sh, op.py; ren1 + r1 exact 0x5FF7E0 796 B): 0x5FFB00 54.19 (c/5ffb00a.cpp, --length 1482; inline budget reversed: ours inlines WM_PAINT Bucket_Index/Get and the 0x84 case's 0x5E2100 and leaves unknown_prepare_dialog out of line; case bodies follow case-value order, inline decisions follow source order); trackbar 0x5FB270 48.74 (c/5fb270s1.cpp, --length 3504, TibSun TrackBarCtrlProc shape, state at record+0xE8..0x108); 0x5E9FA0 18.99 shape 100 (c/5e9fa0i.cpp, swapped scratch registers in the inline lookup; when it lands, 5FF7E0's local `unknown_5e9fa0(HWND)` becomes `unknown_mark_control_5e9fa0(unsigned int)`); progress bar 0x5FAFF0 86.15. Never mark the setters inline. Static 0x5F2B50, ComboBox 0x5F4BA0, ListBox 0x5F6690, ScrollBar 0x5F9FB0 not started.
- OWNER DECISION (2026-10-31, fragile row): adding `Draw_0068cce0` to UnknownBitmapWriter in pcx_cache.hpp flips Refresh_Wonline_Players 0x73FEE0 (99.30 -> 99.23). The trackbar 0x5FB270 and push-button 0x5F42D0 need it, so declare it in a unit-local ownrdraw header (owner_draw_bitmap.hpp, a free/extern declaration of the same 0x68CCE0 symbol), which 0x73FEE0's unit never includes. Reversible: move it into pcx_cache.hpp once the 0x73FEE0 sensitivity is understood.
- Near-miss pass NearMiss392 (NOTES, t/; 5 exact = 2,512 B): unchanged after convention probes: Presentation 0x466A50 98.98 (CampScor241/vp/p0.cpp; GetDlgItem/EnableWindow cached-import register naming), Draw_Loading_Screen 0x516560 99.63 (Init328/u), UICmnds 0x6F81B0 99.60 (UICmnds210/w/81b0e2.cpp; pop/store tie after operator delete), Select_Game 0x5135F0 92.40 (Init238 w/best_select_game_q.cpp + NearMiss392/hsg; back-edge `or edi,-1; mov esi,1` order). No convention lever (member/import/variadic callees): 0x666040 98.33, 0x6B0440 92.86, 0x5C01D0 98.94, 0x53C5C0, 0x65C520.
- Map.CPP after Map391 (NOTES, w/, labs/; r1 exact 0x5576A0/0x5579C0/0x557CE0/0x558010 low-bridge family + 0x559EB0 = 3,322 B): Destroy_Low_Bridge_Span 0x556BF0 65.37 (w/bfq1.cpp with HDR=labs/m0 and w/il1.cpp for 0x562930) is an /Ob2 inline-budget miss: the original keeps everything inline except the final `cell - Cell(1,0)` (COMDAT 0x56AA40). Probes bracket it: caller ~90 IL units larger reproduces the call pattern; a plain-store Cell(short,short) ctor inlines everything. Same blocker expected for 0x556E30, 0x55DCA0/0x55EDB0 (Damage_Low_Bridge) and Map303's 0x551470 twins. 0x55A590 56.16 (w/ir1.cpp; 32-bit sum narrowed at the store wants an int-parameter Cell ctor); 0x568ED0 82.98.
- OWNER DECISION (2026-10-31, Cell arithmetic): COMDAT 0x56AA40 (14 Map.CPP callers) is the named member `Cell unknown_56aa40(Cell const &right) const` in coord.hpp (precedent unknown_42add0; a member operator- is ambiguous with the free operator- in Sight_From 0x549C50). Lanes may add it in their round overlay. The Cell constructor's IL cost (the ~90-unit budget gap) stays OPEN: do not change Cell(short,short) in shared coord.hpp without a whole-build check of every accepted Cell user; probe the cost in a lab first.
- ownrdraw.cpp after OwnrDraw393 (zero bytes; NOTES, c/, hb/, t/*.asm, tu.sh, dd.py, slots.py): Static 0x5F2B50 77.70 shape 93.74 (c/5f2b50s1.cpp with EXTRA 5de660=c/5de660v.cpp; --length 4512), ScrollBar 0x5F9FB0 66.69 shape 94.54 (c/5f9fb0i.cpp, HDR=hb; --length 4152), ComboBox 0x5F4BA0 (--length 6895) and ListBox 0x5F6690 (--length 14618) bounded but not drafted; push-button 0x5F42D0 70.01. Inventory fragments 0x5F31EA, 0x5F38CB, 0x5FA913, 0x5FAB5D, 0x5FADA7 lie inside these bodies; 0x5F3FAD belongs to 0x5F3CF0. The static needs row 0x5DE660 to define VECTOR_IMPLEMENT_VECTOR_ACCESSORS/DYNAMIC_ACCESSORS before its includes (whole-TU check needed). Findings in NOTES: dead Get local holds a frame slot; one function-scope POINT; cast before the null test; layout-order cases; colour bytes evaluate blue first; `#pragma intrinsic(log)`.
- OWNER DECISION (2026-10-31): the unit-local form of Draw_0068cce0 is OwnrDraw393's `class UnknownBitmapDrawer : public UnknownBitmapWriter { bool Draw_0068cce0(...); }` in owner_draw_bitmap.hpp, called through static_cast with an @ref to 0x68CCE0 (a free function cannot be thiscall). Explicit hypothesis; fold into UnknownBitmapWriter once pcx_cache.hpp can take it without flipping 0x73FEE0. Check 0x73FEE0 when it first lands.
- Convention pass NearMiss395 (NOTES, w/; 4,186 B exact): unchanged: TAction show text 0x6B0440 92.86 (w/ta0.cpp; Rules loaded into eax vs ecx), Find_Disk_Drive 0x715090 86.33 as __fastcall (w/cd_w_0_1.cpp), Bullet slot67 0x4610D0 98.91 (w/bd0.cpp), Find_Movie_File 0x5A1BB0 96.95 (w/fmf0.cpp; inline strcpy registers). 0x671FA0 now has a second name Set_Description_00671FA0 (MultiMission, multi_mission.hpp) beside UnknownDescribed_00671FA0::unknown_set_description; a later rename can merge them. Next lead: sweep_seeds filtered on no-argument free functions (@@YAXXZ-style) below the 80 threshold, probed as __fastcall.
- Map.CPP after Map394 (NOTES, w/, hdr/; r1 exact Overpass 0x54B2E0 630 B after ren1 int return): Region_Threat 0x567D20 99.36 shape 99.68 (w/rt1.cpp; X part of the first quadrant sum scheduling; ~10 variants in NOTES), Mark_Fill_Area 0x567710 85.67 (w/mf2.cpp; second region_cells.Add should call 0x56BA30: budget=2S regime, ~1-45 IL more before it or ~20 less S), Spring_Bridge_Destruction_Triggers 0x558340 45.16 (w/sb4.cpp; Cell-budget family), Compute_Zone_Connections 0x54FDA0 mapped (function-static tables 0x7E0244/0x7E0284/0x7E02C4). Next: 0x54FDA0, 0x5629D0, 0x565EB0, 0x565A50, 0x564B60, 0x563D80. XY_Cell gives the original's 32-bit cell sums where Cell(short,short) does not.
- Map.CPP after Map397 (NOTES, w/, hdr/, labs/; r1 exact forwarder 0x549C20 45 B): Compute_Zone_Connections 0x54FDA0 60.24 shape 92.91 (w/cz7.cpp; function-static tables bind as `_?_name@?1??...` with a leading underscore; register allocation: original keeps cptr in ebp), Find_Nearby_Shroud 0x5629D0 63.32 shape 95.70 (w/fs3.cpp; inline budget: fourth scan calls Cell ctor 0x42AD30 out of line), Build_Reachable_Subzones 0x565EB0 47.66 (w/br1.cpp; inline clamped index 0x54FAB0 calls 0x54FAF0 out of line at two sites in the original; forced probe 71.85), Region_Threat 0x567D20 99.36 (~20 more forms), Closest_Edge_Cell 0x5689D0 46.64 (original re-reads MapLocalSize after storing point). 0x565A50, 0x564B60 (needs COMDATs 0x56BC00/0x56CD60), 0x563D80 (COMDAT 0x56C2E0) not drafted.
- CROSS-CUTTING BLOCKER (2026-10-31): /Ob2 inline-budget decisions now block most remaining Map.CPP rows (Cell ctor 0x42AD30 / Cell arithmetic 0x42ADD0 / 0x56AA40 family, 0x54FAF0 inside 0x54FAB0 at 0x564B60/0x565EB0) and ownrdraw 0x5FFB00. Our compiles always expand where the original kept some calls out of line. A dedicated lab study of VC6's inline budget (what IL cost the original's headers must have) is the next lever; see Map391/Map394/Map397 and OwnrDraw389 NOTES.
- netshare 0x5C7EF0 (Netshare390 c/w3.cpp, 75.82): its wol_chat.hpp prerequisite (WolUnknownIdentifier, unknown_identifier_a71b18) landed in codex2 r2791 (60269a521); drafts can drop their local declarations.
- ConvSweep396 (NOTES, rank.txt: all 292 no-argument seeds scored cdecl vs __fastcall): Audio_Events_Shutdown 0x403F80 98.25 (second-pass reload of Audio_Event_List.Next scheduling; not a convention miss). rank.txt is a ready list of 270 more no-argument seeds outside the excluded units.
- InlineLab398 (NOTES, lab/, d/cell-model/, build/check/inl398-{x,y,z}): 0x556BF0 byte-exact under the TibSun Cell model (d/cell-model/coord.hpp); 0x565EB0 71.31 with a charged subzone-ID inline helper (w/brh1.cpp; remaining count-in-edi and frame slots); 0x5629D0 82.86 with the uniform fourth Get_Height scan (w/fs3a.cpp; ecx/edx swap left); Mark_Fill_Area 0x567710 83.59 under the TibSun model; ownrdraw 0x5FFB00 not attempted (prediction in NOTES).
- OWNER DECISION (2026-10-31 ~21:00Z, Cell model): adopt TibSun's `Cell : TPoint2D<short>` model (template TPoint2D<T> with member operators returning `TPoint2D<T> const`, `Cell(int x, int y) : BASECLASS(x, y) {}`) as one family migration, run by a dedicated lane in a private worktree: introduce the template beside rect.hpp's int TPoint2D (rename the old one if needed), re-shape the ten accepted rows it breaks (0x660320, 0x6FBF40, 0x7072D0, 0x49A0F0, 0x429570, 0x4296F0, 0x4C7220, 0x4CB8F0, 0x6C4F50, 0x54AB00) to exact, and land only as a whole-file-exact rename round plus 0x556BF0. Fragile rows 0x428370/0x42C460/0x73FEE0 must stay exact. Reversible: if the ten cannot all be re-matched within the box, the model stays a lab result and the rows stay as they are.
- Seeds399 (NOTES, w/; 10 exact = 787 B from ConvSweep396 rank.txt): Mono_Window_Create 0x59DB30 97.06 (w/mwb30_c.cpp with hm1), Audio_Streams_Stop_Filling 0x408070 95.65 (w/asf.cpp), Audio_Streamer_Init 0x407480 92.22 (w/asi.cpp; true body 302 B, ret at 0x4075AD; needs @refs Reset@AudioTimeSpan 0x403820 and Audio_Streamer_Id 0x831504): all three share an "eager post-call scheduling" residue (the original stores a call's result or sets ecx before the next call's pushes) in library-style units: worth a controlled study. IPXConnClass::Start_Listening 0x523C80 85.25 (w/t_ipx_v.cpp; inline Open_Socket keeps the ushort in esi). Mono_View_Page 0x59DA60 byte-exact at --length 104 (w/mwa60.cpp) but the inventory splits it 8 + 96 and the plan refuses body_bytes 104 as "Unsupported independent bound" (nothing references 0x59DA68): OPEN, needs independent bound evidence (e.g. a reachable-code walk proving 0x59DA68 is inside the body), not a tool loosening. Skipped: atexit vector dtors (population-08 seeds), ownrdraw WolDictionary pairs 0x5DE9C0/0x5DEA60 (1,164 B), MainLoop.CPP ~9 KB (needs a new joined population; 0x53F840 inlines 0x53F780).
- MainLoop.CPP after MainLoop401 (NOTES, w/, t/probe.py; r1 joined unit = population-261 statics + 0x53F460/0x53F470/0x53F480/0x53F780/0x53F840, 1,110 B): unit 0x53F270-0x541F59 (functions listed in NOTES). Keyboard_Process 0x5406E0 44.66 natural (w/ke.cpp; a probe with three extra pending inline sites gives shape 100, so the original's three hotkey lookups see three more inline sites); Sync_Delay 0x540960 54.50 (w/s540960.cpp; first FrameTimer CDTimerClass::Value stays out of line); Motion_Capture 0x53F490 needs a 741 B bound (inventory split at 0x53F656 is false); Main_Loop 0x53FBD0 (2,831), Message_Input 0x540C20 (3,507), Multiplayer_Debug_Print 0x5419E0 (1,189) not drafted. The IndexClass<int,CommandClass*> COMDATs 0x541EC0/0x541EE0 land only with Keyboard_Process.
- OWNER DECISION (2026-10-31 ~22:15Z): unknown_globals.hpp declares session slot 34 as `unknown_slot34(bool player_wins)` only under UNKNOWN_SESSION_DECLARE_SLOT34_ARG (MainLoop units define it); every other unit keeps `unknown_slot34()` because any argument there renumbers Refresh_Wonline_Players 0x73FEE0's $L labels (99.23). Same vtable slot; explicit, reversible hypothesis. Unify to the bool form once 0x73FEE0's unit no longer sees the declaration (or 0x73FEE0 is re-shaped).
- Cell model after CellModel400 (NOTES, h0/, fx/, ren/s0.json, t/rc.sh, rc-g7.txt): under TibSun's TPoint2D<T> member-operator model every accepted row recompiles exact (22 re-shapes in fx/) except Local_Sector_Index_To_Cell 0x55AE50 (49 B; w/f8_o.cpp: two Cell temporaries' stack slots swapped; ~30 forms in w/f8_*). COMDAT 0x56AA40 exact as TPoint2D<short>::operator-; 0x556BF0 shape 100 (w/lb.cpp, needs its @ref). OWNER DECISION (2026-10-31 ~22:40Z): Foot.CPP rows 0x4CBB40, 0x4C45B0, 0x4C7220 use a unit-local guarded free operator+(Cell const&, Cell const&) in the unit's first source (precedent: BuildingClass slot 52's unit-local copy); explicit hypothesis that Foot.CPP's original headers had a free Cell sum.
- Cell model LANDED (bfe9eec9a ren1 + 8f55aa922 r1, +6,224 B): 0x55AE50 needed a file-local inline Sector_Offset_Cell(x, y) (one more charged inline level; putting that body in coord.hpp's XY_Cell breaks 13 rows).
- MainLoop.CPP after MainLoop402 (NOTES, w/; ren1 + r1 = 5,521 B: Main_Loop 0x53FBD0 __fastcall, Keyboard_Process, Sync_Delay __fastcall, Multiplayer_Debug_Print, COMDATs 0x541E90/0x541EC0/0x541EE0, atexit 0x540C10): Keyboard_Process's three missing pending inline sites were an inline keyboard accessor Main_Loop_Keyboard() in the repeat-key loop; Main_Loop needs TibSun's record/playback as a static inline and the int-key wrappers + min<int> after it. Guard macros SESSION_STATE_DECLARE_TRAP_OBJECT and MAP_VIEW_DECLARE_SLOT41 keep 0x73FEE0 exact (each addition alone breaks it). Message_Input 0x540C20 (3,507 B, seed 38.44; w/o540c20.s) and Motion_Capture 0x53F490 (741 B bound) remain.
- Map.CPP after Map404 (NOTES, w/, hdr2/; r1 = 5,147 B: 0x55A590, Repair_Low_Bridge_Span 0x561100/0x561340, Internal_Destroy_High_Bridge twins 0x554960/0x554D00/0x5552C0/0x555690): Damage_Low_Bridge_EW 0x55DEF0 46.17 natural (w/de1.cpp): its only callee Spring_Low_Bridge_Destroyed_EW 0x55EA50 is inlined by us, called by the original (steering probe 97.72 shape 100): either 0x55EA50 is over the auto-inline cap or the caller's root budget is ~100-200 smaller; this gates a ~10 KB family (0x55E410, 0x55F020/0x55F540, 0x5615A0/0x561A80/0x561F60/0x562450, 0x55FCC0) that needs hdr2's map_rect.hpp (TibSun TRect::operator-/Top_Left). Destroy_Train_Bridge_Span 0x553000 56.66 (w/ts2.cpp; frame 0x38 vs 0x4C) and twin 0x558660; Spring_Bridge_Destruction_Triggers 0x558340 55.64 (w/sb3.cpp; needs point.hpp operator+=, which flips 0x428370 when added globally); Mark_Fill_Area 0x567710 83.59; Region_Threat 0x567D20 dropped to 77.91 under the TPoint2D model; Set_WasUnderBridge_Flags 0x568B00 54.75. TibSun names: 0x553570/0x558BD0 Destroy_Train/High_Bridge_Connections, 0x55FCC0 Damage_Low_Bridge_Piece_EW.
- MainLoop.CPP after MainLoop403 (r1 Message_Input 0x540C20 3,507 B; NOTES, t/walk.py, d/walk-53f490.txt): the unit is complete except Motion_Capture 0x53F490. Evidence: reachable-code walk 0x53F490-0x53F774 = 741 B (211 instructions, ends in ret, no gaps); 0x53F656 is the 5th byte of `mov eax,[0xA6EBD8]` at 0x53F652, its only "reference" is entry 159 of a numeric dword table at 0x822ACC-0x823307. No inventory pass has a contiguous 741 B row and nothing references the entry, so acceptance refuses; OPEN (same class as Mono_View_Page 0x59DA60): needs an evidence-based bound mechanism for unreferenced functions, decided by the user, not a tool loosening.
- ownrdraw.cpp after OwnrDraw406 (zero bytes; NOTES, c/, tu.sh; PARKED): Static 0x5F2B50 80.86 shape 94.69 (c/5f2b50best.cpp; single return after the switch with `default:` falling into CallWindowProc; `int delay` ternary for 0x4D3; Rect local before Rect screen; open: window handle kept in edi after GetParent (c/x4.cpp has the exact frame but loses edi to the constant 1), BSurface/Rect `inc`-in-place pattern as 0x5FC330). 0x5FFB00 53.32 natural (probe-only measurements in c/m06/n02/g80: the original has ~two more pending inline sites between WM_PAINT and case 0x110, likely small inline helpers in case 0x84, and a different first lookup). Progress bar 0x5FAFF0 86.15 unchanged (TibSun passes the surface by reference: untested, needs a rename).
- Map.CPP after Map405 (zero bytes; NOTES, w/, lab/, hdr4/, extra.txt with the four exact Spring_Low_Bridge_Destroyed walks 0x55EA50/0x55E930/0x55FB90/0x55FA60): Damage_Low_Bridge 0x55DEF0 (w/de1.cpp), 0x55E410 (w/dm_NS.cpp), 0x55F020 (w/dm_EW2.cpp), 0x55F540 (w/dm_NS2.cpp) all 98.73 shape 100 under hdr4: the only miss is the first inlined Union's third compare `result.X + result.Width < rect2.X + rect2.Width` (ours computes the result side first, the original rect2's side); contextual evaluation order, not budget (accepted Remove_Crate 0x54E6E0 makes the same call rect2-first). Repair_Low_Bridge 0x5615A0/0x561A80/0x561F60/0x562450 likely share it. Damage_Low_Bridge_Piece_EW 0x55FCC0 22.14 (w/pe1.cpp; siblings 0x5601F0/0x5606D0/0x560C10). Destroy_Train_Bridge_Span 0x553000 76.36 shape 95.52 (w/dt1.cpp; frame 0x3C vs 0x4C: the original gives the Rect(minx-64,...) Union temporary a 16-byte home), twin 0x558660 untried.
- Super.CPP after Scout407 (NOTES with TS field map, w/, mk.sh, sc.sh, t/eprobe.sh; r1 = 11 SuperClass functions, 1,852 B; UNITS.md ranks the next fresh units: Beacon/Bink/BitFont 0x42D9E0-0x432D90 ~11 KB, SpecialClass 0x68B320-0x68D950 5.8 KB (contains fragile-closure 0x68CCE0), MPLayer.CPP 0x5A73E0-0x5AA530 5.7 KB, WinModemClass 0x732CB0-0x7371B0 5.5 KB (TS wincomm.cpp), IsometricTileTypeClass 0x528380-, GOptions.CPP 0x4DD8A0-0x4DEEE0 2.6 KB): Grant 0x69CCF0 88.77 (w/s_ccf0_best.cpp), Discharged 0x69D090 87.82 (w/s_d090.cpp), 0x69CB30 82.05 (w/s_cb30.cpp): all three are inline-budget probes (more pending sites in the original, ~20-26 calls or one empty site): one IL-size mismatch among the shared inlines (CDTimerClass, DynamicVectorClass Add/Delete, unknown_69ca70) is the likely cause. Place 0x69D850 (4,357 B switch) not attempted.
- Damage_Low_Bridge family after Map408 (PARKED; NOTES, lab8/u: cc.py, ex.py, norm.py, bis.py ~0.3 s real-CL lab): the Union compare order in 0x55DEF0/0x55E410/0x55F020/0x55F540 (98.73) is decided only by MapClass::operator[](Cell const &) 0x548070's body, auto-inlined three times into each: its `int index` local makes ours result-first; without the local the order flips to rect2-first but the sign test becomes `test; jl` instead of the original's `add; js` (91.05). Every js-keeping index form stays result-first; behaves like a count threshold (truncated lab flips after 8 extra live int+call pairs), not liveness. Resume: an operator[] body / Cell-temporary spelling that keeps js and stays exact for 0x548070 and its inliners. p1.json/hdr4 need rebuilding from HEAD.
- Super.CPP after Super409 (zero bytes; NOTES, w/, lab/, tools mk.sh/s3.sh/pc.sh): IL sizes measured (DVC Delete(int) HEAD form 99-100, Westwood `(*this)[i]` form 103-104; Add ~140; CDTimerClass Stop 51-52, Value 91-92, Start 45-46, ctor 43-44, operator long free). 0x69CB30 is exact with the Westwood Delete(int), but that shared change drops dtor 0x69C8B0 and a ~102-unit mixed form breaks 17 accepted out-of-line DVC Delete instances (0x58EFB0, 0x61AD90, ..., 0x63CA50) and 0x66EB20: the shared Delete(int) is pinned to HEAD's form. TibSun-shaped cd_timer.hpp changes nothing. Lead: Place calls 0x69CB30 out of line while ours inlines it: a cap miss (the original 0x69CB30 is wordier). Place 0x69D850 draft 61.13 shape 90.60 (w/s_d850.cpp; body_bytes 4388 to the end of its jump table 0x69E974; case layout order 3,4,2,1,5,6,0; ChronoWarp COM AddRef helpers 0x69ED20/0x453EA0 out of line = the parked comip model; COMDAT 0x69ECF0 still to be a row). Grant 88.77, Discharged 87.82 unchanged.
- Win32 dialog/window helper unit 0x735690-0x7371AA after Modem410 (NOTES, w/; r1 = 23 functions + WinModemClass::Set_Serial_DTR 0x734900, 5,242 B; the survey's "WinModemClass" range is three units: WeaponType.CPP (complete), wincomm.cpp, this helper unit in population-3045): End_Dialog 0x7357E0 87.67 (w/u_7357e0.cpp; found-index register: original keeps the counter in eax and moves to edi after cmp eax,-1; also needs a rename: callers know it as void Unknown_007357E0(void*, int) / Close_Online_Dialog_007357e0), drag info 0x736490 76.06 (w/u_736490.cpp). Follow-ups: Dialog_Loop_007359e0 (bool flags) vs lobby.hpp's Unknown_007359e0 (int flags) could merge by rename; win_util.hpp's redeclarations can fold into their owners. Rule: check every `??_C` string literal length against the original bytes (trailing spaces in "Windows 95 " etc.; inline strcpy hides wrong lengths from the scorer).
- Beacon/Bink/BitFont span after Beacon411 (NOTES, w/; r1 Beacon.CPP 9 rows + r2 Benchmark unit and Chars_In_Width = 2,463 B). Unit extents from the .CRT$XCU table: Beacon.CPP 0x42D770-0x42F09F, Benchmark 0x42F0A0-0x42F1F7, BufferIOFileClass (complete), Bink.cpp 0x42FE50-0x43101F, BitFont 0x431020-0x43226F, BitText 0x432270-0x432DCF. Misses: Set 0x42DD60 88.46 (v/dd60_i3b.cpp, hm2), Place 0x42E370 87.04 (b_e370.cpp), radar marker 0x42DE20 57.89 (frame 0x38 vs 0x28; radar.hpp vs map_view.hpp declare Unknown_00631BA0 differently), Benchmark ctor 0x42F0C0 85.00 / Begin 0x42F100 73.91 (Started stored first in the original), Draw_String 0x431CC0 77.90 (channels R|B|G), Draw_Char 0x4318E0 26.68, Bink 0x430600 98.80. BitTextClass::Print_Box 0x432490 returns bool (HEAD says int): rename first. Pattern: search loops whose miss exits straight to a return are `for ... if (...) goto found;`.
- OWNER DECISION (2026-11-01 ~03:00Z, MPMath Signed_Mult 0x5A8340): accepted with `XMP_Init(abs_x, 0, precision)` burn-clears of its two local abs_ arrays after their last use (PGP/Westwood idiom; TibSun/RA1 mpmath end Reciprocal and Exponent_Mod the same way). VC6 removes the dead clears but they add the 2-4 pending inline sites that send the first Neg's XMP_Inc out of line. Explicit hypothesis, not a dummy call: it is the file's own security idiom. Revisit if a cleaner form appears.
- MPLayer/MPMath/GraphicMenu after Units412 (NOTES, w/, jsc.sh, vsn.sh; r1 3,884 B + r2 Signed_Mult 507 B): units: MPLayer.CPP 0x5A71F0-0x5A7522, MPMath.cpp 0x5A7530-0x5AA52A (TibSun mpmath.cpp is the exact shape), GOptions.CPP 0x4DD5E0-0x4DE23F (only Options_Menu_Proc 0x4DD8A0 86.53 left), GraphicMenu 0x4DE240-0x4DEF2F (separate TU). Misses: Is_Prime 0x5AA380 99.31 (inlined Fermat compare jl vs jb), Exponent_Mod 0x5A9860 83.88, Reciprocal 0x5A8CF0 74.59 (hmx overlay), Mod_Mult 0x5A9400 68.69, Set_Item_Visible 0x4DE960 64.79; GraphicMenu::Load(INIClass&) 0x4DE380 (1,173 B) and Run 0x4DE9E0 (826 B) undrafted (shapes in NOTES).
- GraphicMenu/MPMath/GOptions after GMenu414 (NOTES "GMenu414 misses", w/, v/, go/; r1 Load(INIClass&) 0x4DE380 1,173 B + Run 0x4DE9E0 826 B): Set_Item_Visible 0x4DE960 66.67 (v/e960_4.cpp; original re-reads the vector array pointer and element), Is_Prime 0x5AA380 99.31 (inlined Fermat pointer compare jb vs jl; ~6 more forms in NOTES), Exponent_Mod 83.88, Reciprocal 74.59, Mod_Mult 68.69, Options_Menu_Proc 0x4DD8A0 86.53 (go/t_1.cpp: the original calls the CDTimer(long) ctor 0x4DE1E0 out of line at both `timer = 900` sites; ours inlines the first; budget at that site ~30-60 IL too large: 8 extra calls flip both, 4 do not).
- BitText/BitFont/Bink after Bink413 (NOTES, w/text, w/font, w/bink; ren1 Print_Box bool + r1 BitText split/Bink 5 rows + r2 bit codec = 2,622 B): BitFont.cpp and BitText.cpp are separate units (population-3392 had joined them, wrongly inlining Glyph_Data into Print_Box). Print_Box_Shadow 0x432B00 exact (w/text/t_2b00.cpp, hc) awaiting freeze; Print_Box_Bold 0x432BB0 92.82; Print_Box 0x432490 38.44; Load_Font_Data 0x431150 90.58 (624 B extent); Bink Open 0x42FF30 69.63; Draw_String 77.90; Draw_Char 26.68.
- OWNER DECISIONS (2026-11-01 02:20Z, Windows): codex4 may decide BuildingClass slot 280/282/283 signatures from evidence and deliver them as R rounds (ABI acceptance included); its next unit after BuildingClass is ParticleClass/ParticleSystemClass 0x608440-0x60D110. codex2 standing rule: byte-neutral standalone renames touching an out-of-range function or an unheld header are pre-approved as plain R lines when whole-file exact.
- BitText/BitFont after BitText415 (NOTES, w/text, w/font, w/c5, overlays hx_*; r1 = Print_Box_Shadow, Print_Box_Bold, BinkClass::Open, Load_Font_Data, Draw_String = 2,197 B): Print_Box 0x432490 81.61 natural (w/c5/z0.cpp); 94.33 only with two probe Nop_() inline sites (w/text/t_2490q.cpp, not source): the original has ~two more inline-candidate sites after the first flush; its COMDAT 0x432D90 RGB_To_Pixel (red|green|blue builder in hicolor_pixel.hpp) joins the plan when it lands. Draw_Char 0x4318E0 26.68 not reworked.
- OWNER DECISION (2026-11-01 ~04:00Z): provider-only declaration guards RA2_COORD_PLUS_SOURCE (coord.hpp, CoordStruct::operator+ COMDAT 0x69ECF0) and RA2_CDTIMER_VALUE_SOURCE (cd_timer.hpp, CDTimerClass<SystemTimerClass>::Value 0x4DE200) accepted, same pattern as RA2_COORD_DIVIDE_SOURCE: only the provider TU sees the out-of-line declaration; all callers keep the inline definition. (codex3 r228)
- IsoType unit 0x528380-0x52EDDF after Iso416 (NOTES, w/, hmx/, t/renum.sh, fixb.py; r1 = 18 functions + 3 takeovers, 5,687 B; layout 0x264-0x2D8, size 0x2DC; static members behind ISOMETRIC_TILE_TYPE_DECLARE_STATICS, Cell::Clear_Icon behind CELL_DECLARE_CLEAR_ICON): Build_Preview_Tiles 0x52E3D0 (644 B) BYTE-EXACT in the scorer (w/s_e3d0.cpp) but refused at acceptance: "Unsupported allocatable data section .rdata #2" (its function-local `static float const` at 0x7A5134 shares the unit's .rdata with the header-static constants). RESOLVED 2026-11-01: the user approved the extension; audit commit 53f108001 (per-symbol check for unrelocated data whose symbols come from different original places), landed as ed8c257da. Preview_Tile 0x52E390 81.25; Read_Control_File 0x529870 (6,762 B), 0x52B8B0 (2,403 B), Draw_Tile 0x52C230 (6,967 B) undrafted. Real `Point2D Offset` member (empty ctor = one more pending inline site) fixed the recorded VectorClass ctor inline problem.
- ParasiteClass after Scout417 (NOTES, w/, UNITS.md re-ranked on HEAD: next fresh units WaveClass 0x7211B0 7.4 KB wave.cpp, UnitTypeClass 0x70A410 5.4 KB unittype.cpp, UndoInfoStruct 0x684D50 5.8 KB, SpecialClass 0x68B130 5.8 KB, span 0x403CE0, SubTitle, AlphaShapeClass, ParticleTypeClass, OwnerTalk, StringTable, ThemeClass, ToolTip, PhoneEd; r1 = 5 functions 1,025 B): grapple update 0x606780 93.35 (best_6780_93.35.cpp: code identical, only the stack frame slot order differs; the three reset pairs become a member at 0x6066A0 taking over the pop-88 seed), 0x607980 87.40 (the original calls DVC Delete(int) 0x454B20 out of line; ~3 more pending inline sites), 0x607C30 59.06 (original auto-inlines Can_Exit 0x607BA0: its Can_Exit is under the auto-inline cap, ours not; also blocks 0x607440, 1,198 B), AI 0x606F50 (Para131 98.10) needs the TechnoClass slot 223 rename. Victim +0x44 is really an AnimClass*.
- IsoType after Iso418 (NOTES, w/, v/, frz.sh, v9.sh, t2/strrefs.py; r1 Shadow_Caster_List 0x52B8B0 2,403 B + exit thunk 0x52C220): Read_Control_File 0x529870 (6,762 B) 95.35 shape 100 (w/s_9870.cpp; all 1,590 instructions align, 51 differ only in stack offsets: spill slots of the 46 [General] locals and the two `callback_timer = 4` temporaries 0x174 vs 0x120; needs `static void __fastcall Read_Control_File(int theater, bool from_ccfile)` from hm/shared); Preview_Tile 0x52E390 81.25; Draw_Tile 0x52C230 (6,967 B) undrafted (TibSun ~820 lines; needs IsoDrawData 0xA52F08, span tables, depth/alpha buffers; two function-local statics in .rdata 0x7A49B0/0x7A4A28, now supported by 53f108001).
- IsoType after Iso420 (zero bytes; NOTES, w/, t2/ frame-map tools, t3/gen_dt.py): Read_Control_File 0x529870 95.35 shape 100: code identical, 24 [General] spill/timer-temporary slots in -2028..-1925 ordered differently (the original behaves as if the first `callback_timer = 4` temporary were not a separate sort element; ~10 forms in NOTES). Draw_Tile 0x52C230 first draft 28.53 shape 90.03 (w/s_c230.cpp; the variation walk is a tail call; globals _iso_row_offsets 0xA6CF68, _iso_start_cols 0xA52594, _iso_run_lengths 0xA53398, flags 0xA6E395/0xA6E394, Iso_Blit_Asm2 0x77F3DF, IsoDrawData 0xA52F08 = TibSun IsoBlitState; function-local statics 0x7A49B0/0x7A4A28; blit.hpp's ABufferPtr 0x839C6C/ZBufferPtr 0x8315B4 look swapped vs TibSun's Depth/Alpha). Landing needs its accepted caller CellClass 0x4754B0 retargeted from unknown_func_52c230 (owner: retarget by rename when Draw_Tile lands).
- OWNER DECISION (2026-11-01 ~04:30Z, Wave.CPP): coord.hpp guard RA2_COORD_AS_CELL (defined by the Wave unit's first source) gives that unit TibSun's CoordStruct::As_Cell (inline `Cell((int)X / 256, (int)Y / 256)`, out-of-line copy 0x413770) and member Cell ==/!= (copy 0x58DB50) instead of the free operators. Explicit unit-local hypothesis (precedent: Foot.CPP's free operator+), reversible.
- WaveClass after Wave419 (NOTES, w/, hy/ overlay; r1 Wave_Recalc_Affected_Cells 0x723360 1,359 B; WaveClass +0xE8..+0x10C edge coordinates): Build_Wave_Shape 0x7238B0 (2,358 B) 88.44 (w/bs_f1.cpp, hy; frame slots + two kept float stores; takes over seed 0x7241F0 when it lands), Set_Laser_Pixel 0x721B00 95.83 (w/lp_n.cpp; needs body_bytes 240), Load 0x7221D0 79.67 (w/ld_a.cpp; with hy's six Point2D members, three more pending inline sites make it exact), Draw_Sonic 0x7225B0 and Draw_Laser 0x722CB0 not attempted (Wave362 40.47 / 52.67).
- 0x70A410-0x70C610 after UnitType421 (NOTES, w/, js.sh/vs.sh/df.sh; r1 UnitTrackerClass unit + hi-colour VQA unit, r2 Turret_Adjust = 579 B new + takeovers): three units: unittype.cpp 0x70A410-0x70B68F (Read_INI 0x70AB40 2,013 B still at the 50.00 register plateau), hi-colour VQA unit 0x70B690-0x70C43F (TibSun unvqtblc.cpp; HicolorTable 0x00AD0614), UnitTrackerClass 0x70C440-0x70C60F (utracker.cpp). Misses: UnVQ2_4x4_Table 0x70B820 87.10 (w/uv2_44o1.cpp; case 0x6000: block counter in ebx, block pointer stepped in eax only), UnVQ1_4x4_Table 0x70BF60 52.48 shape 100 (ecx/edx swap), UnVQ2_4x2_Table 0x70BBC0 47.10 (real body 922 B; inventory row 0x70BD92 is bogus), UnVQ1_4x2_Table 0x70C0A0 undrafted. Follow-ups for holders: house.hpp's UnknownHouseTracker is UnitTrackerClass; movie.hpp's VQA_Unknown_0070B690/0070B7F0 and VQAClass::Unknown_0070B7D0 are the free Hicolor_*/UnVQ*_Table functions (renames pending).
- UndoInfoStruct terrain-deformation unit 0x684D50-0x6873D0 after Undo422 (NOTES, w/, undo.dis; r2 Get_Deformed_Cell_Height 0x686C90 + Get_Deformable_Cell_Corners 0x686DD0; r1 Special.cpp Init 0x68B320 + Equals_Options 0x68B3F0; 904 B): real bodies 0x685290 864, 0x685600 1209, 0x685AC0 2325 (contains the accepted 1-byte region 0x68633A: allow_split takeover when it lands), 0x6863E0 557 (returns bool; Generate_Hills declares void), 0x686610 585, 0x686860 391, 0x6869F0 667. Misses: Commit 0x6863E0 58.08 (cm_w.cpp), Deform_RMG 0x6869F0 61.14 (df_g.cpp), Deform 0x686860 54.75, Spread 0x686610 54.92: look for hidden by-value temporaries first (the 0x686C90/0x686DD0 key was Fetch_CellID().X/.Y temporaries). The accepted 0x6850B0/0x685150 really take a second bool in dl (two-parameter forms exact in w/co_a.cpp, w/cf_a.cpp): rename both when 0x685290/0x685600/0x685AC0 land. Past 0x68B7E0 the "SpecialClass span" is the parked ownrdraw HashTable family (0x68BD50 ctor, Wstring hash 0x68BDE0).
- Special/PCX span after Special423 (NOTES, w/, t/bounds.py, overlays h1/hm; r1 PCX image cache unit 0x68BC50-0x68D94F = 1,118 B + 2 takeovers): extents: special.cpp 0x68B130-0x68B7DF (special.hpp's 0x68B93F end is wrong), unit B 0x68B7E0-0x68BC4F (rotated blitter 0x68B800 1,100 B; inventory row 0x68B917 bogus), PCX cache 0x68BC50-0x68D94F (UnknownBitmapWriter = wlib Dictionary<Wstring, Entry>, Entry {Surface*, Palette[768]} with no destructor). Load_Image 0x68C600 99.69 (w/pl8.cpp, hm; one [edx+eax] operand order; needs a rename int -> bool, only @ref user 0x5FC8A0; with it Remove_Entry 0x68D540 and Grow_Table 0x68D8A0 are exact), Draw 0x68CE80 83.81, Unload 0x68CB30 70.80 (inline budget between two cases), Brighten 0x68BCE0 80.46; Write 0x68C040 (1,460), Draw-alpha 0x68CF90 (1,441) not attempted. Mechanism: a destructor on the dictionary's value type adds one inline site after Remove_Any (flips Shrink's inlining).
- AlphaShape/Theme after Alpha424 (NOTES, w/, overlays hm/ht; r1 AlphaShapeClass 4 functions 1,032 B; r2 ThemeClass 7 functions 1,376 B + ThemeControl ctor takeover; ThemeControl record behind THEME_CONTROL_RECORD in theme.hpp): AlphaShape unit 0x41E970-0x41FF1F (alpha table 0x83C670, ready flag 0x84C684; its "alpha buffer" is ZBufferPtr 0x8315B4); Draw_In_Area 0x41F1C0 41.92 (w/dia.cpp; frame 0xB8 vs 0xA0, more spills), Draw_All 0x41F5E0 34.72 (w/dal.cpp; first 0xCC bytes exact apart from frame offsets). Theme unit 0x6E7550-0x6E872F: Play_Song 0x6E7EB0 (668 B) and 0x6E8340 (249 B) not drafted. Rules: drafts in population-2683 must not include alpha_shape_list.hpp (a second .CRT$XCU initializer pair); an inline vector ctor emits both vector vtables (each slot @ref'd with the PAU mangling).
- PCX cache after PCX425 (NOTES, w/, overlays hm/hw, t/check_rp.py; ren1 Load_Image bool + r1 Load_Image/Remove_Entry/Grow_Table 1,892 B): Write 0x68C040 (1,460 B) 76.84 (w/pw17.cpp, hw; in-memory .bmp loader; no rename needed, only caller 0x75EF30 @refs the prefix), Draw 0x68CE80 83.81 (source++ induction with exit value computed in the inner guard), Brighten 0x68BCE0 80.46, Unload 0x68CB30 70.80 (original cross-jumps both Shrink_Table sites into one call), Draw-alpha 0x68CF90 (seed/0068cf90/candidate.cpp) and unit B 0x68B800 not attempted. Keys: a function-wide commutative operand tie flips when the single `int index` is shared with the hicolor table loop; ms_anim.hpp -> shape_file.hpp's static empty rect emits a second XCU initializer unless SHAPE_FILE_EMPTY_RECT is redirected (as AnimType.cpp does).
- ThemeClass and ToolTip.cpp complete after Theme426 (b170c5720, 65af04f6e; 3,159 B): Stop/Queue_Song re-shaped with TibSun's Still_Playing() == true and a chained Pending = Score = Current = -1 to fit under the auto-inline cap; ToolTip needs TOOL_TIP_UNIT guard and TibSun bsearch.h shape for Binary_Search; POINT mangles as PBUPOINT@@.
- Audio library after Span427 (NOTES, w/, t/check_rp.py; ren1 Audio_Streamer_Init __fastcall + r1/r2 = 2,609 B): extents: unit A 0x403CE0-0x4068FF (audio event C code, pop-2801/2827), unit B 0x406900- (library, no initializers: seed populations 2827, 953/40, 993, 1328, 1329, 2211, 2225; pop-2225 also holds 0x4025xx-0x402C40 of the 0x401000 unit, which wrongly inlines 0x402800 when joined), AlphaTableCache 0x40AC80 (pop-3031). Misses: Audio_Events_Shutdown 0x403F80 98.25 (one more pending inline site), Audio_DS_Channel_Open 0x40A180 93.10, Next_Piece 0x404B90 85.22, Load_Samples 0x404890 81.41, AudioLevel::Update 0x4070F0 74.63, Create 0x405170 70.27, DS_Open 0x409FB0 63.55, Ring_Is_Empty 0x408C80 47.06 (header calls it Is_Full), Queue_Update 0x4090E0 40.78, Ring_Destroy 0x408760 40.44; not drafted: Audio_Events_Update 0x4041B0 (1,316), Audio_Event_Update 0x4055D0 (1,038), Audio_Thread_Proc 0x4094D0 (709), Audio_DS_Channel_Start 0x40A260 (714). Inventory rows 0x403D4B, 0x40653A, 0x406D36 bogus.
- Storage/SubTitle/StringTable after Str428 (NOTES, w/, an.sh; r1 storage.cpp 391 B + subtitle manager unit 1,193 B + subtitle parser unit 1,960 B, r2 Reverse_String 55 B): extents: storage.cpp 0x69ABD0-0x69B00F (TibSun StorageClass with float amounts; inventory rows 0x69AEFC/0x69B9F1/0x69BE52 bogus), subtitle manager 0x69B170-0x69B67F (VQAMovieCompanion), subtitle parser 0x69B680-0x69C3AF, StringTable 0x6F8BE0-0x6FA1DF. StringTable Init 0x6F8E30 (965 B) 80.78 natural (w/s/best_6f8e30_80.78.cpp: ~CCFileClass 0x51AD20 called out of line at the failure return, inlined at success; ~3-4 more inline call sites in the original), Read_CSF 0x6F9400 (908 B) and Read_Text 0x6F9790 (1,317 B, no-argument: probe __fastcall; repeats Init's line-trim code three times: a shared Strip_Line helper?) not attempted. Keys: `return` inside `while (true)` keeps VC6 from rotating the loop; Rect::Set rather than `= Rect(...)`; every CRT relocation name and template vtable slot needs an @ref; a COMDAT callee defined in the unit must be a plan row.
- OWNER DECISION (2026-11-01 ~07:00Z): Audio_Event_Next_Sample 0x404790 moves from pop-2827 into the audio event unit (pop-2801, allow_split), evidenced by its address inside the event unit and by Audio_Event_Update 0x4055D0's inlining (Audio429 r1).
- Audio library after Audio429 (NOTES, w/, vc.sh prints a candidate's call targets, dsenv.sh DROP): Audio_Events_Update 0x4041B0 77.46 (w/eu_o2.cpp, e2.txt; inlining now exactly the original's via static helpers Sort/Rank/Destroy/Free_Lower + a final Audio_Events_Unlock(); needs hm/shared/audio.hpp type fields), Audio_Thread_Proc 0x4094D0 84.47 (w/tp_d.cpp; needs 0x40A8C0 to read the eight level pointers as named globals Audio_Global_Levels_0..7, still exact, so it fits the auto-inline cap), Audio_DS_Channel_Start 0x40A260 54.27 (VC6 places the create-buffer block before the reuse path whatever the source order), Shutdown 0x403F80 98.25, DS_Channel_Open 0x40A180 93.10. Pop-3434 is three pieces: the timer functions 0x409280-0x40930F and the 0x4025xx-0x402C40 rows are not in the DS unit (Audio_Now 0x4092D0 would inline for free if it were).
- OWNER DECISION (2026-11-01 ~07:40Z, StringTable Init 0x6F8E30): accepted with inline Close_File (fclose) wrappers at its three fclose calls and an Open_File (fopen "r") wrapper at the second fopen: the four extra inline call sites VC6's budget needs after Read_CSF_Header (3 is partial, 5 overshoots). Real wrappers doing real work, an explicit hypothesis about the original's helpers; revisit if Read_Text's source reveals the real helpers.
- StringTable after Str430 (NOTES, w/s/, t/walk.py; r1 String_Table_Init 1,134 B + Read_CSF_File 908 B + 2 takeovers): Read_Text 0x6F9790 (1,317 B with jump table) 70.92 (w/s/best_6f9790_70.92.cpp; __fastcall, helpers Strip_Line x2 / Convert_String / Collapse_White_Space; the original body is larger: Collapse only inlines with ~10-26 more IL, the draft uses an unnatural `if (duplicate) {}` placeholder: not landable; open: Convert_String registers out=edi/escape=ebp/in=esi). Read literal names from the candidate .obj (`??_C@_01LHO@r?$AA@`); Str428's guessed hash was refused.
- OwnerTalk/PhoneEd after Talk431 (NOTES, w/, t/bounds.py, fin.sh; ren1 + r1 OwnerTalkClass 3,189 B + r2 PhoneEd.cpp 3,427 B): OwnerTalk 0x63ED70-0x64026F (packet-router talk object: starts mph.exe, TALK_* messages; ConnectionListStruct 0x2A packed, TalkPacketStruct 0x152), PhoneEd.cpp 0x60D780-0x60EA5F (TibSun phoneed.cpp nearly line for line). Misses: Mask_Of_ID 0x63F4C0 59.74 (original pushes ebx/esi after the id == -1 early return, three separate -1 returns), Dial 0x60DC80 95.06 and Add 0x60E160 93.85 (shape 100; ecx/edx swap in the inlined PhoneBook.ID loop after PhoneBook.Add). Rules: PhoneEntryEdit::Dialog must end `if (RC != 1) return false; return true;` (the ?: form gets auto-inlined); a function-local static's atexit _$E needs its own @ref even as a plan row. Landing note: a round whose overlay was written post-rename but whose BASE predates the rename conflicts in land_round's 3-way merge: set its BASE to the rename commit.
- RadarEvent/RGB/RLE after Scout432 (NOTES, w/, UNITS.md re-ranked on HEAD: SaveLoad 0x654A50 13.4 KB, 0x639770 4.7 KB, CCFile span 0x401000, ControlClass span 0x483410, 0x61D240, 0x6F1810, TiberiumClass 0x6E8730, ProgressScreen 0x61EAB0, CStream 0x494320, RadBeam 0x6351B0, LightSource 0x536F30, CD.CPP 0x46DDD0, MPScore 0x5AA830; ren1 + r1-r3 = 3,681 B + 86 B takeovers): RadarEventClass ctor 0x63B6C0 97.48 (DVC Add register tie; `Add((RadarEventClass *)this)` is exact but steering, not delivered), Process 0x63B940 98.69 (ColorSpeed/ColorFactor load order). Keys: VECTOR_IMPLEMENT_* selective set in the unit's first source (ALL + radar.hpp emits unbound HashObject vtables); 0.02f must bind to 0x7A8EA8 (0x7AE2DC is a duplicate); Draw's constant 0x7A8EB0 is 0.70710678.
- quat.cpp/quarry.cpp after PType433 (NOTES, w/best_*.cpp, best_hm/; r1 1,228 B): ParticleTypeClass ptype.cpp was already complete; quat.cpp 0x622160-0x622FAF (wwmath Quaternion, free functions __fastcall). Misses: Axis_To_Quat 0x6229B0 95.35 and Trackball 0x622690 90.73 (both: last Normalize division fdivr mem vs fld/fdiv), operator* 0x622400 76.60, Build_Matrix3D 0x622EB0 68.71 (100 in a lab without Matrix3D's out-of-line copy ctor: OWNER DECISION PENDING, cross-cutting: 0x58FE10 is probably Matrix3D(Matrix3DStruct const &), not a copy ctor; locomotion Draw_Matrix/Shadow_Matrix return Matrix3DStruct by value in TibSun; only accepted @ref user Tunnel 0x6F0CE0), Make_Closest 0x622290 53.96. Name checks: Inverse/Conjugate 0x6225F0/0x622640 may be swapped (TibSun order); fast_math.hpp's Fast_Acos 0x4BA550 / Fast_Asin 0x4BA580 look swapped.
- OWNER DECISIONS (2026-11-01 ~11:00Z, after a Mac crash): approved and landed codex2 r2803 (LobbyNameSet alias in the Mac-landed netshare unit), codex3 r236-v2 (shape_file.hpp provider guard), codex4 r45 (Tactical_Get_Cell_Ramp member + unchanged CellClass declaration split into cell_class.hpp), codex4 r46 (guarded TPoint2D::operator+=). codex4 r43 Grand_Opening 0x4426D0 (4,004 B) held: its header changes are approved (CoordStruct(Cell const &, int z = 0) converting ctor etc.); Pose_Dir 0x417890 moves out of legacy population-01 into its real class population by allow_split takeover in the same round directory, instead of importing class headers into population-01.
- reinf.cpp unit 0x639770-0x63AE9F after Span435 (NOTES, w/; r1 _Create_Group 0x639DA0 682 B + Create_Air_Reinforcement 0x63A690 481 B; coord.hpp RA2_COORD_FROM_CELL and techno.hpp RA2_TECHNO_PAIR_ROOKIE guards): Do_Reinforcements 0x639970 99.43 shape 100 (three register reloads at the _Who_Can_Pop_Out_Of NULL exit), Create_Reinforcement 0x63A050 72.40, chrono 0x63A880 (1,567 B) and the MISSION.INI briefing unit 0x63AEA0 (0x63B090, 0x63B270) not started. SaveLoad after Save434 (5949ead84, 3,650 B): Put_All 0x6558B0 (4,055 B) and Get_All 0x656B80 (3,801 B) mapped (Save434 putall_lists.txt), Save_Game/Load_Game/Query_From not started.
- reinf.cpp/Restate.cpp after Reinf437 (NOTES, w/, t/var2.py, t/dv.sh; r1 Do_Reinforcements 1,069 B + r2 Restate.cpp unit 0x63AEA0 612 B): Create_Reinforcement 0x63A050 99.55 (w/best_0063a050_99.55.cpp: two instructions in the drop-pod adjacent loop load the table operand before newcell; changing loop 1 flips loop 2: global numbering), chrono 0x63A880 (1,567 B) undrafted (the original calls Release_Held 0x509860 out of line on both QueryInterface branches; infantry_piggyback_ptr.hpp releases inline: needs the comip-style release-in-destructor model, cf. COM_PTR_RELEASE_IN_DESTRUCTOR).
- OWNER DECISION (2026-11-01 ~13:00Z, SaveLoad Put_All 0x6558B0 / Get_All 0x656B80, Save436): accepted with TibSun's release-build `inline void DebugString(char const *) {}` calls (saveload_lists.hpp): they emit no code but their IL sets the caller's inline budget, so the original's 23 inline + 34 out-of-line Save_Vector sites (Put_All) and 44 inline + 13 out-of-line Skip_Objects sites (Get_All) reproduce. Explicit hypothesis about Westwood's real debug-logging idiom (strong for Get_All: it matched once every failure branch got its FAILED line; Put_All's exact set of "Saving ..." lines is a guess, 6-20 lines all give 23). A varargs inline DebugString is not expanded by VC6.
- SaveLoad after Save436 (NOTES "Not done", o6554a0.txt, o656890.txt): Save_Game 0x6554A0 (1,040 B), Load_Game 0x656890 (742 B, inlines Get_Savefile_Info), Query_From 0x6591C0 (117 B) need: takeovers of the out-of-line Release_Held 0x658050 (IStorage)/0x658060 (ILinkStream), a com_ptr.hpp CreateInstance variant calling _Release out of line under COM_PTR_RELEASE_IN_DESTRUCTOR, __uuidof(ILinkStream) GUID 0x7F1B50 in the unit's .rdata. chk.sh gotcha: pass the repo-relative header directory.
- SaveLoad complete after Save440 (Save_Game/Load_Game/Query_From 1,899 B; SavegameInformation 0x659240-0x65B2BF split into its own unit, TibSun savever.cpp): Save_Game/Load_Game also rely on the DebugString decision (Save_Game: TibSun lines through 'Creating content stream' + FAILED; Load_Game: two sites after the stream ctor). com_ptr.hpp Query_From rewritten in comip _QueryInterface form (the old deduced form made VC6 drop the call). Next unit Scenario.CPP pop-3144 0x65B2C0: NoInit ctor 0x65B780 64.00, Wait_For_Players 0x65C520 90.40, Clear_Scenario 0x65D370 99.66 (untried: 0x6612C0's check as int index >= 0 && index < 50), Scan_Place_Object 0x660B60 ~48.6.
- Ctrl439/Tib438/Misc442/Prog441 (2026-11-01 afternoon; NOTES in each lane folder): convert.cpp ConvertClass ctor 0x483650 99.04 (one [edi+ecx-1] vs [ecx+edi-1] store), CD::Insert_Disk 0x46E520 93.37, CDControl Unlock_Media 0x46F750 89.92; RadBeam 0x635C30 96.92, 0x636130 95.83, 0x6358D0 96.95 (hicolor channel pack order), Update_All 0x6354E0 79.45 (static __fastcall; needs 0x635E00 re-shaped `unknown_6c++; return unknown_6c >= Period;`), TiberiumClass Size_Of 0x6EA9C0 (6 B, no inventory row) undrafted; LightSourceClass ctor 0x537240 96.30; credits-range DirectDraw rows 0x4955D0/0x495970/0x495AD0/0x495C90 untouched; preview.cpp Create_Preview 0x61D660 62.63 (frame 0x98 vs 0x84), ProgressScreen 0x61EFA0 88.97 and Shape/Flag/Text_Offset 0x61F4B0/0x61F630/0x61F770 (~89.9; Get_Frame 0x620410 called out of line in the original: Box_Size ~152-157 IL, 4 more stores cross the 175 cap), Draw_Player 0x61FC20 (1,069 B) undrafted.
- Shell art unit 0x6F1810-0x6F55EF and audio library 0x401000-0x403CDF after Span443 (NOTES, w/; r2 shell art 4,173 B + 3 takeovers as one joint population, r3/r4 AudioLevelSet::Update + AudioTimeSpan::Is_Due 77 B): shell art accepted rows were scattered over ~10 separate-units seed populations (lost inlining); future rows belong in the joint population. Misses: Load_Palette 0x6F1FA0 43.22 (fa0h.cpp), AudioLevelSet::Init 0x401000 80.00, Combine 0x4010C0 92.98, Audio_Bag_Read 0x4018C0 51.72 (esi/edi swap); undrafted in the audio span: 0x4016F0, 0x401C00, 0x402990, 0x402C70 (632), 0x402F60 (585), 0x403210 (251), 0x403310, 0x4039C0, 0x403A80 (606), 0x4031B0. Rule: only a Rect returned from an inline with `-=` gives `sub reg,0xA8`; a direct `Width - 0xA8` gives `add reg,-0xA8`.
- Bounce/LCW/AnimFile/ColorList after Scout444 (NOTES, w/, UNITS.md re-ranked on HEAD: combat.cpp 0x47DFD0, mixfile.cpp (the "MissionClass" span 0x594310), GScreen 0x4E06E0, Layer/LCW 0x5346B0, movies.cpp 0x5A0060, TerrainType, Ini.CPP, LZO, MSAnim, VoxelAnim, WWKeyboard, MSEngine, CRC/Factory; 3,013 B): BounceClass::AI 0x4370E0 91.93 (frame 0x12C vs 0x130: second Rotate_Vector temporary shares the first's slot), BounceClass::Init (random) 0x436C70 96.91, GScreenClass::Get_Input 0x4E09D0 82.81 (esi/edi). matrix3d.hpp now has a guarded RA2_MATRIX3D_INLINE_COPY inline copy ctor (0x58FE10 its out-of-line copy): relevant to the pending 0x58FE10 Matrix3D(Matrix3DStruct const &) question from PType433.
- Audio library 0x401000-0x403CDF after Audio445 (NOTES, w/, hm/; ren3 + r1-r3 = 2,071 B): TU boundaries by inlining evidence: LevelSet 0x401000-0x4011BF, Bag 0x4011C0-0x4019DF, Bank 0x4019E0-0x40203F (pop-1335 held bag+bank: split), Device + AudioTimeSpan 0x402F60-0x403AFF, 0x402990-0x402BFF; channel code 0x402040-0x4028FF unsettled. Misses: Create_Device 0x402C70 90.86 (our inline budget far larger than the original's: unexplained), TimeSpan::Format 0x4039C0 79.73, Remove_Devices 0x403210 61.11 and System_Shutdown 0x402990 60.26 (the original keeps an 8-byte list cursor in memory; every form gets enregistered; System_Shutdown is void: rename needed incl. Audio_Shutdown 0x406C80), Bag_Read 0x4018C0 64.41, Combine 0x4010C0 92.98, TimeSpan::Reset 0x403820 95.45 as a real member, Device_Dump 0x403A80 undrafted. Rules: volatile fields fix load/store ordering (Bank entry unknown_0c, Device RefCount); address-taken locals declared at function top keep store-then-load order.
- combat.cpp / mixfile.cpp after Combat446 (NOTES, w/, hr3/; r1 combat 1,161 B + r2 mixfile 689 B): mixfile Cache(Buffer) 0x595810 BYTE-EXACT (w/m_cache.cpp, hr3/shared/sha_straw.hpp; also SHAEngine ctor 0x595D10 and ??_GSHAStraw 0x595D40) but blocked: defined in the population, the accepted static Cache 0x595770 inlines it (20.31); the original only inlines Finder there, so its member Cache must be over the remaining budget: frozen attempt in r3-draft-not-landing/ (never land). Calculate_Projectile_Angle 0x47F9B0 91.63 (dy stored and reloaded), Wide_Area_Damage 0x47F6E0 75.89 shape 100 (frame hole), Explosion_Damage 0x47E2C0 (4,611 B) undrafted, MixList atexit dtor 0x5951E0 (236 B) and List<MixFileClass*> ??_G 0x595D60 need the MixList static with 0x595190 taken over.
- movie.cpp complete after Movies447 (0x5A0060-0x5A0B4F; plus GScreenClass::Blit 0x4E0C90, VQA callbacks, Find_Movie_File; 3,694 B): GScreenClass::Get_Input 0x4E09D0 82.81 (this/input esi/edi swap); Movie_Create (VQA_Unknown_005A1010) 0x5A1010 (1,107 B; inventory 31) undrafted: needs pop-1615 + pop-2213 joined (one TU 0x5A0B50-0x5A1FBF), VQAMovie ctor with Rect member construction, a guarded template Intersect (first call 0x41FDF0 out of line, second inline), a bool last-parameter rename, and a __fastcall Lock callback type for the VQAClass ctor. Bag-population hazard: removing a bag's first row can change what the next first source emits (pop-2972: fixed by giving 0x5B4BD0 the VECTOR_IMPLEMENT_* macros).
- Logic.CPP complete, keyboard/Ini/terrtype after Lane448 (NOTES, w/; r1-r5 7,890 B; the Scout444 "LZO" span was LogicClass): WWKeyboardClass::Message_Handler 0x532A60 82.43 (w/ka60.cpp; TibSun shape, VK 1/2/4, WM_CHAR after the mouse cases, Available() >= 2; the original calls Put out of line at WM_CHAR where ours half-expands it; next: measure the inline budget at that site, InlineLab398 method); INIClass::Get_Unicode 0x50EDF0 83.33 (w/iedf0.cpp; the two inline Get_String CRC temporaries share stack slots in the original, frame 0x5014 vs our 0x5028).
- Cell.CPP after Cell450 (NOTES, w/, hm/shared overlay with unknown_47c930/unknown_47cc10 declarations; ren1 + r1 bridge 2,821 B, r2 CheckBoxClass 351 B): Reduce_Tiberium 0x475DB0 76.24 (shape 98.34; inlined Union copies to dirty instead of coalescing), On_Bridge_Collapse 0x47C930 38.10 (Locomotor.Checked()->Is_Moving_Here form 34.48 / shape 89.03; this in edi, cellptr/next spilled), Kill_Illegal_Occupiers 0x47CC10 28.08 (first draft); undrafted Reduce_Wall, Wall_Update, 0x472540 Recalc_Attributes, Is_Clear_To_Build, veins, Place_Tiberium, Get_Height.
- Tactical.CPP after Tact451 (NOTES, w/, h/ overlay, sc.py; r1 Render_Shroud 0x6A3EF0 528 B; 33 open rows ~26 KB): Draw_Radial_Indicators 0x6AC420 78.52 (w/ri1.cpp, shape 94.44; cached zero in ebx; needs atexit 0x6AC7A0 `_$E86` from pop-88), Draw_Tiles 0x6A7BA0 49.20 (Coord_To_Pixel 0x6A29D0 and the lepton CoordStruct ctor stay out of line in the original; inline-budget probe w/pr/ says ~700-850 more units spent; same problem for Draw_Shroud, Draw_Tile_Shadows, Draw_Tiles(Cell)), Set_Tactical_Position 0x6A66B0 55.14 (needs 0x6A6640 merged from pop-2821), Get_Selectable_Object 0x6AA990 90.07 (stack slots), ctor 0x6A24B0 99.02. Debug drawers 0x6AB810 (to 0x6ABC1B) / 0x6ABC20 (to 0x6AC153) need body_bytes over the mid-instruction inventory splits 0x6AB9B1/0x6ABE0E; they carry Point2D::operator-= 0x6AC850. Tactical.CPP is still split over ~10 legacy populations: merge into pop-3267 before cross-inlined callers. Parked: inline-budget plateau.
- Cell.CPP after Cell452 (zero-byte handback; NOTES, w/, hm/shared overlay on 6e7a1bf57 to rebase): Recalc_Attributes 0x472540 85.71 (shape 99.72; ebx/ebp swap tied to the tunnel block; needs RA2_COORD_FROM_CELL_INLINE in 0x470490 or `Cell const &cell = MapCoords`; next: TubeClass creation shapes), Reduce_Wall 0x475FE0 90.03 (shape 99.04; const Adjacent_Cell wrapper, int counters, uninitialized `bool destroyed`; scheduling only), Draw_Shadow_Cast 0x4755D0 61.54. Draw_It 0x475680 needs a real IsometricTileTypeClass vtable (slot 39). Undrafted: Wall_Update 0x475960, Is_Clear_To_Build 0x4718B0, 0x471D10, veins 0x47A7A0/0x47AD00, Place_Tiberium 0x47C3A0, Get_Height 0x4706C0. One more zero-byte lane parks the unit.
- SpecialClass / sprite.cpp / PCX cache / MPLayer after Special455 (NOTES, w/, hm/, hmp/; r1 sprite.cpp Scale_Rotate 1,100 B): special.cpp 0x68B130 and MPLayer.CPP 0x5A71F0-0x5A7522 complete; PCX Draw_0068cf90 0x68CF90 84.41 (w/cf90_best.cpp, shape 97.55, 449/449; needs a bool-return rename spec (caller 0x5FED10) and OwnerDraw::Blend_Color moved to a small header; residue an ebx/edi swap of start_x vs the center/pixels group), brighten 0x68BCE0 80.46 (load schedule), Draw 0x68CE80 83.81, XMP_Is_Prime 0x5AA380 99.31 (jl vs jb). Parked after one more 0x68CF90 try; the rest are multi-lane plateaus.
- Path estimator (TibSun astar.cpp, 0x426E70-0x42BCF0) after Span454 (NOTES, w/, hm/shared; r1 Find_Path_Hierarchical + Heapify 1,824 B): Get_Movement_Cost 0x427110 97.04 (ebx/ebp swap), Try_Diagonal_Shortcut 0x428CF0 60.13 (explicit Next_Cell loops at the Follow_Path sites; never rewrite 0x427060), Optimize_Moves 0x4290C0 60.09, Find_Path_Regular 0x427370 undrafted. OWNER DECISION (21:40Z): FootClass slot 101's 5th parameter is bool (0x427831 pushes `mov al,[esi+8]`); a Mac lane delivers it as a standalone R rename across foot.hpp/aircraft.hpp/building_class.hpp and the accepted slot-101 definitions (codex3 told), then the 0x427370 prerequisites (height fields from unknown_30, guarded Map.Cells.Vector, typed +0x14 queue).
- VQA library span 0x717CE0-0x71DC10 after VQA453 (NOTES, w/; r1-r3 2,212 B; four TUs: facing pop-3344, VXL voxel pop-3511, VQAClass pop-3510, VQA option bits pop-3076): 0x71AFA0 88.58 and 0x71AD30 81.84 (the original keeps normal and shade byte in one stack slot; 0x71AD30 also needs Fill_Delta_Table3 defined before it), Read_File 0x719160 73.61 (palette loop compare jb vs our jl; frame 0x13c vs 0x114). The span is otherwise complete: parked.
- Walk/Mech/Rocket locomotors after Scout456 (NOTES, w/, hdr/; r1 Walk Mark_Head_To 876 B; ranking build/class-work/Scout456/UNITS.md + units_full.tsv, HEAD 51909ed5c): Walk Movement_AI 0x71E220 55.44 (w/best_71e220.cpp, shape 89.8, 1505/1507; ours gets the aligned frame `and esp,-8` from the two sin/cos calls, the original a plain sub esp,0x38; a one-call probe is unaligned at 66.58), Mech Movement_AI 0x5919A0 undrafted (aligned in the original: start there with the Walk draft), Rocket 0x63DE10 88.89 and Move_To 0x63EA80 59.32 (passed to Rocket458).
- Path estimator after Path457 (zero bytes past ren1 1df043914; NOTES, w/, hm/shared overlay: CurrentCellHeight/DestCellHeight split, typed +0x14 PriorityQueue, guarded MAP_VIEW_DECLARE_CELLS, UnitTypeClass Passive +0xBA4; 0x427D40 exact rides with the split): Find_Path_Regular 0x427370 78.18 (shape 98.77; height via CoordStruct(foot->Coord).Z fixed the frame; residue stack slots and neighbor_cell/node_index*4 in ebx/ebp), Get_Movement_Cost 0x427110 97.04 (inc ebp position vs ebx/ebp swap), Optimize_Moves 0x4290C0 60.09, Try_Diagonal_Shortcut 0x428CF0 60.13. PARKED: resume only with a fresh register-allocation approach for 0x427370.
- Rocket locomotor / LaserDraw after Rocket458 (NOTES, w/, v/, dr/; r1 Rocket 1,227 B, r2 Laser Draw_All 32 B): Rocket 0x63DE10 88.89 (square-multiply registers), Move_To 0x63EA80 59.32 (LinkedTo->Type read before Rules; rocket in edx, &unknown_18 in ecx), Process 0x63DE90 undrafted (true extent to 0x63E7D0 with a 5-entry jump table at 0x63E7B4; NOTES maps the five states), Laser Draw_It 0x5334F0 / house-colour variant 0x533C80 undrafted (NOTES maps TibSun laser.cpp: function-static _glow_offsets, guard 0xA6E539).
- Mech/Walk Movement_AI after Mech459 (zero bytes; NOTES, w/): Mech 0x5919A0 76.55 (w/best_5919a0.cpp, frame 0x5c matches, shape 96.69; w/shape_5919a0.cpp 75.77 with exact Direction but frame 8 short; residue: locals 4-8 bytes off, LinkedTo reload registers; landing needs RA2_COORD_AS_CELL in the Mech unit's first draft), Walk 0x71E220 55.61 (still the aligned frame; not the Move_Coord form or frame size: compare the 8-byte stack accesses of the two original bodies). Unit 0x593680-0x594310 identified (facing-wrapper operators 0x5940B0/0x5940D0/0x5940F0, tolerance test 0x594110, rotate step 0x594140, vector rotate 0x5941B0, __fastcall trajectory 0x593870 2,101 B; the small rows land only with 0x593870). One more zero-byte lane parks Mech/Walk.
- RulesClass::Audio_Visual 0x643E10 (11,166 B) after Rules460 (NOTES, w/, ov7/, mkbest.py): w/P13.cpp is BYTE-EXACT (3069/3069) but reads ShroudGrow and ShakeScreen directly while every other Sound/Int/Bool/Double read goes through a named local: two hand-picked statements. w/V3.cpp (every read of those kinds through a local) is 99.87 (CloakSound +0x5C0 register tie-break). Needs: ConditionGreen `unknown_1360 = 1;` between AllyReveal and ConditionRed; Get_Type<AnimTypeClass const> second instantiation 0x653E40 (EMPulseSparkles/OreTwinkle const); rename AnimClass ctor 0x420110 to take AnimTypeClass const * (anim.hpp + map_techno.hpp duplicate, 15 sources); move 0x653DF0/0x653E40 from pop-1647 into pop-2672. OWNER DECISION (22:25Z): the 2026-10-27 one-rule-per-kind ruling stands; P13 does not land as is. A time-boxed lane looks for a natural rule (NOTES untried list: TibSun casts on PoseDir and the light lines, another source of ~12 locals of budget with int/bool direct) and lands the rename prerequisites meanwhile.
- Rocket Process / LaserDraw after Rocket461 (zero bytes; NOTES, v/, w/): Process 0x63DE90 67.67 (v/best_process.cpp + v/pre_a.h; shape 94.60; 0x63DCF0 must re-land in the nested-if form v/best_dcf0_nested.cpp (byte-identical alone) so it stays out of line at 0x63E1F3/0x63E470; `bool exploded` merges the return block; blocker: the original spends more inline budget between case 2 and case 4 (pitch CoordStruct ctor 0x41B630 out of line); the case-4 Length() 0x41B780 cast suggests UnknownVector3 is CoordStruct). Laser Draw_It 0x5334F0/0x533C80 blocked on surface.hpp slot 13/15/16 parameter types (parked surface family) and the _glow_offsets atexit dtor 0x533C70 (element type has a destructor). 0x63DE10 88.89 unchanged. One more zero-byte lane parks Rocket.
- Warhead/TEvent/Tunnel after Mix462 (NOTES, tu/; r1-r4 ~6,240 B incl. switch tables): Tunnel Stop_Moving 0x6EFDE0 82.91 (tu/sB.cpp; identical code, frame 0x24 vs 0x20, the 8-byte Point2D temporary keeps its own slot), Tunnel 0x6F0730 undrafted, Egos 0x4B37C0 not started.
- Egos / Tunnel residue after Egos466 (zero bytes; NOTES, eg/, tu/): Egos 0x4B37C0 86.20 (eg/BEST_e7.cpp scored with prefix eg/BEST_preA.cpp, which rewrites accepted EgoClass::Advance 0x4B3670 in TibSun if/else form, still exact, and must land with it; residue: label-copy loop reloads *text, frame/step spill slots, two loads in inlined Blend_Color; body_bytes must include the switch tables 0x4B42DC-), Tunnel 0x6F0730 91.14 (tu/BEST_6f0730_d2.cpp; coord.X copied into the slot shared with cell before sin; LinkedTo in esi at Take_Damage), Stop_Moving 0x6EFDE0 82.91.
- WideString / missile.cpp after Mix465 (NOTES, w/, ws/mk.py whole-population builder; r1/r2/r4 716 B; r3 superseded): missile.cpp unit 0x593680-0x594310 is TibSun missile.cpp: Projectile_Motion 0x593870 (__fastcall, RA2 adds a 4th bool) 99.22 (w/best_593870.cpp, 640/640); face.h/velocity.h helper copies 0x5940B0/0x5940D0/0x5940F0/0x594110/0x594140 exact from the same file, Set_Pitch 0x5941B0 99.11; residue three equal-cost orderings (Z load after a store in Set_Pitch and Get_Pitch 0x41B6E0; sub esp,8 in the COORD_NONE branch; delta-to-velocity copy order); landing needs shared DirType (dir_type.hpp), TPoint3D/Coord, TVelocity2D/3D headers (building_type_class.hpp's minimal TPoint3D clashes). WideString not started: Narrow_Copy 0x771280, 0x7715D0, 0x7716D0, 0x76CD40, 0x76EA90 (true bounds from disassembly; inventory rows are short). FacingClass 0x4B7DF0, SoundControlsDialog 0x688DA0 not started.
- OWNER DECISION (23:20Z): codex3 r243 dir_type.hpp additions (Dir256 enum, DirType(Dir256), From_Dir256, Snap_To_256; TibSun facing forms) and r242 shape_file.hpp RA2_SHAPE_RECT_SOURCE guard approved; the owner lands both from codex3's private packets. codex3 standing rule: small additive or guarded shared-header changes go out as plain P deliveries with a note, not as private H drafts.
- LdPrgMgr / LineTrail / small residue after Small467 (NOTES, w/, lt/, calls2.py; r1 Crate 841 B, r2 Slider 625 B): LdPrgMgr draw 0x535BF0 57.39 (3,978 B; calls all in order; inline helpers for the sprintf chain/name/unit areas/upper-case loop/string chains move the budget; Pixel_To_RGB 0x536ED0 must be an inline __fastcall returning RGBClass; literal Load_String line numbers; needs declarations 0x6F2400/0x6F2420/0x6F2450/0x6F2470/0x6F25B0/0x6F1AE0 and the 0x7DF370 filename globals), 0x5359E0 61.74, LineTrail::AI 0x539530 66.06 (ActiveSlot re-read from memory), LineTrail::Draw 0x5395C0 mapped (needs DSurface 0x4AE9C0 and global 0xA6E948). LayerClass 0x534D40/0x535530 are handwritten assembly; GScreen tail 0x4E1140-0x4E1240 is an ownrdraw string class. Zero-byte rename todo: Cell::Unknown_00493C80 is TibSun CrateClass::Get_Crate.
- Near-miss pass NearMiss469 (NOTES, w/, x/r2_failed, ht/ overlay; r1 Get_Unicode 532 B): Reduce_Wall 0x475FE0 BYTE-EXACT when 0x476AC0 CellClass::Adjacent_Cell(unsigned) names its result (`Cell adjacent = Adjacent_Cell(cell, facing); return Map[adjacent];`, w/ac_B.cpp; 0x476AC0 stays exact) plus rw_E1.cpp, but that breaks the accepted inliners 0x4732D0/0x473700 (90.03), 0x47A670 (63.16), 0x47BFA0 (64.29); TibSun model (const Adjacent_Cell real, non-const inline wrapper; rename to ?Adjacent_Cell@CellClass@@QBEABV1@I@Z) fixes 0x47A670 but not the others. Tunnel 0x6F0730 95.57 (w/tu_BM2.cpp, shape 100; frame slots only). Tactical ctor 99.02 needs a type for +0xac/+0xad. Message_Handler 82.43: WM_CHAR body is Put_Char 0x5326A0 (InlineLab398 budget next). Get_Selectable_Object 90.07, Get_Movement_Cost 97.04, XMP_Is_Prime 99.31, Rocket 0x63DE10 88.89 unchanged.
- Rocket Process after Loco468 (zero bytes, but 67.67 -> 97.51 in population; NOTES, v/best_process_w1b.cpp, u/pop_w1.cpp, lab/): frame exact via file-static helpers (switch-case temporary rule); open: case-5 tail (~10 instructions: unknown_50 loaded early; diff kept on the FP stack), 0x63DE10 alone 88.89 (multiply order; inlined copies match), two ground-distance helpers differ only in X*X/Y*Y order (suspect), UnknownVector3 Length() cast placeholder, bind ctor copy 0x41B630, re-land 0x63DCF0 nested. OWNER DECISION (23:55Z): the second zero-byte lane would park Rocket, but the 30-point jump earns one more continuation lane (Rocket473).
- Wstring/WideString complete after Missile470 r1 (8417be190; pops 2316+3532 joined, one TU). UDPInterfaceClass::unknown_slot16 0x76CD40 (1,685 B, Winsock handler) 97.73 (Missile470 u/best_76cd40.cpp, 573/573; the default port is a 16-bit read of an int global; u/alt_76cd40_m32.cpp fixes that region but swaps the two debug-print blocks; new globals unknown_port_7f60d4/unknown_b2af1c to move into udp_interface.hpp; not yet checked in pop-2675). missile.cpp Projectile_Motion 99.22 / Set_Pitch 99.11 unchanged (rebase on dir_type.hpp from 400116110).
- WinStub / except / SoundControls after Scout471 (NOTES, w/, hdr3/; r1 SoundControls 1,787 B, r2 except.cpp Dump_Exception 2,556 B, r3 WinStub 248 B; ranking build/class-work/Scout471/UNITS.md + units_full.tsv on cf6b5aa1f): Windows_Procedure 0x7375A0 (1,203 B) exact but for one `test al,al` on Is_Movie_Active 0x5A1ED0, whose accepted definition returns int (mov eax,1; a bool definition is 69.57) and MSVC mangling encodes the return type, so a caller-side bool prototype will not link to the same symbol — open question, not landable as is (w/wpv_a.cpp, w/pre_focus.cpp; Focus_Restore needs MAP_VIEW_DECLARE_WINDOW_PROC). Build_Version_String 0x737B50 needs seed 0x737B20 moved from pop-88 into pop-2811. 0x738190 screenshot writer waits on the surface family. Next fresh units: WorldDom.cpp 0x7683B0 (3.7 KB), Scenario residue, LoadDlg, MonoClass, CD.CPP.
- Cell.CPP after Adj472 (r1 Reduce_Wall 1,007 B, 7b22ff6bb; NOTES, w/, dr/, cat.py/var.py/sc.sh): OWNER DECISION (00:05Z Nov 2): the per-site const casts that pick the const or non-const Adjacent_Cell overload (bridge `back` sites in 0x4732D0/0x473700, 0x47A670's non-const call) are an overload choice reflecting the original's object constness, like an inline split, not steering; accepted. Wall_Update 0x475960 61.27 first draft (w/wu1.cpp, joined w/jx_a.cpp; the original keeps a dead half-inlined Union(474eb0, 475100) and calls 0x42ADD0/0x47D040/0x453E40 out of line). Tunnel 0x6F0730 still 95.57 (frame map in NOTES).
- Near-miss pass NearMiss474 (NOTES, w/, hv/, u/; r1 UDP 0x76CD40 1,685 B): Tactical ctor 0x6A24B0 code-exact in w/k8.cpp + hv/k8 overlay, needs +0xB0..+0xBC as four ints (TibSun TacPixelX/Y, LastTacPixelX/Y) and +0xAC/+0xAD as one 2-byte member of a class with an inline ctor; ~20 accepted sources read unknown_b0 as a Point2D (field-type change across them, each re-proved). XMP_Is_Prime 99.31 (true length 427; joined w/j0.cpp, LEN=427), missile.cpp 99.22/99.11 and Get_Pitch 0x41B6E0 97.14 plateau (untried: an inline-boundary point in Get_Pitch or the delta conversion), Get_Movement_Cost 97.04.
- Rocket Process landed after Rocket473 (fa5547192, 2,337 B code / body_bytes 2368; RA2_COORD_LENGTH guard in coord.hpp, CoordStruct::Length 0x41B780 and ctor 0x41B630 bound by @ref). OWNER NOTE: r1 keeps two ground-distance helpers that differ only in X*X/Y*Y order; real C, but probably not the original's form; revisit (TPoint2D::Length under RA2_POINT_LENGTH untried). 0x63DE10 stays unaccepted (defined `inline` in the unit, so no copy is emitted; 88.89 standalone, which register is squared first). Laser Draw_It needs a surface slot 13/15/16 typing round across the XSurface slot sources and the EBolt 0x4B1850 / RadBeam 0x635810 callers first.
- OWNER DECISION (00:55Z Nov 2): Tactical +0xAC is `struct UnknownFlags` (two bools, default ctor clears, empty NoInitClass ctor), landed with the Tactical ctor 0x6A24B0 (85b0e7cd3). No source names the type (TibSun: `bool field_58, field_59; /// Unused`); store order in both ctors is the only constraint and this is the one form consistent with both, so it stays an explicit hypothesis under an honest unknown name, to be replaced if a reader or TibSun evidence appears. Also: codex2 r2813 system_timer.hpp operator() declaration approved (one-line additive).
- Options.CPP complete and ObjectClass after Opts476 (NOTES, w/; r1 Options 3,117 B, r2 Coord_Bounds 225 B): ObjectClass 0x5D5090 nearest-object 96.30 (shape 100; FP multiply order in the first branch), 0x5D5010 average coord 75.00 (edi/ebx swap), Video_Mode_Proc 0x543CF0 67.69; not attempted: slot 73 0x5D31C0 (32.41), Main_Options_Proc 0x542590 (84.05), IPX proc 0x542D60, CCToolTip::Show 0x46DFC0 (98.95). Note: a declaration added to dialog_create.hpp breaks the fragile 0x73FEE0 (WOnline includes it).
- Surface slots / Laser / reinf after Mix479 (NOTES, miss/; R typing 986bcdc69, r2 Laser Draw_It 1,906 B 81bb03f80): Create_Reinforcement 0x63A050 99.55 (only loop 1's X sum loads the table operand first; untried: how the drop-pod block reads newcell), Draw_House_Color 0x533C80 43.84 (shape 77.17; own static table + atexit 0x534340 `_$E72`/`_$S71`; frame 0x6C vs 0x60), reinf 0x63A880 (1,567 B) undrafted (Reinf437 NOTES), TeamClass residue 0x6BDAA0/0x6BE440/0x6BE010 untouched. Rules: a bare-`ret` atexit dtor means an empty element dtor; a table filled from registers means elements built from temporaries of another type.
- WDT Voices complete and WOL main / ModemHost after Misc478 (NOTES, w/, hdr2/, hdr3/, cat.py; r1 Voices 1,870 B a9141cff9): Wonline_Main 0x73A300 94.14 (w/wm_m2.cpp + hdr2/shared/wol_main.hpp, body_bytes 884; unit 0x73A0F0-0x73A6F0 is its own TU, pop-399, not wonline.cpp; take over inline helper unknown_session_kind 0x73A2E0 from pop-3353; residue: `xor eax,eax` after `pop ebp` in the last exit; 0x73A680 unreferenced ??_E for a 12-byte BSTR class), ModemHost::Select_Multi_Map 0x59B090 96.02 (w/smm_d.cpp + hdr3/shared/modem_host.hpp, body_bytes 557; register ties in the non-2 path), SelectRandomMap 0x59B2C0 (~650 B) undrafted. Multiplayer.cpp skipped (Coop122 inline-budget conflict with accepted ctor 0x5B6CD0, CounterClass dependency).
- ColorScheme / MonoClass / HVA / Scenario after Scen480 (NOTES, w/, hdr5/, mkj.py; r1 940 B, r2 503 B, r3 362 B): Scenario.CPP plateaued (NoInit ctor 0x65B780 64.00, Wait_For_Players 0x65C520 90.40, Clear_Scenario 0x65D370 99.32 at true length 1140, jae vs jge; Scan_Place_Object 0x660B60 47.56); LoadDlg.CPP remaining rows are LoadOptionsClass (Windows lead scope r63/r65); MonoClass::Print 0x59E6D0 61.54 (hoisted `text - x` base), Mono_Dialog_Proc 0x59DCE0 60.23 (true extent 1148; blocked with Mono_View_Page 0x59DA60's OPEN bound; shared tail of four speech keys kept first in the original), Mono_Window_Create 0x59DB30 97.06. Rules: ColorScheme ramp builders need the double-returning sin/cos helpers (unknown_sin_4ba480/unknown_cos_4ba4d0) for qword int-to-double stores; named RGBClass temporary for store order.
- Near-miss pass Near481 (NOTES, w/BEST_*.cpp, lst.py; r1 Closest_Object 291 B): CCToolTip::Show 0x46DFC0 98.95 parked (VC6 orders loads off one base by falling offset; only the original's X block goes the other way), Tunnel 0x6F0730 96.31 (Point2D delta local fixes dx; cell/x slot [0x10] vs [0x0c], one extra 4-byte object or slot order), Main_Options_Proc 0x542590 85.62 (LEN=1996; register assignment only), Egos 0x4B37C0 86.44, ObjectClass 0x5D5010 75.00.
- OWNER DECISION (02:05Z Nov 2): LoadOptionsClass (LoadDlg.CPP) is released to Mac lanes: the 'Windows scope' label came from the old Windows lead (r63/r65), which stopped 2026-10-30; no Windows worker holds it (LoadDlg485).
- reinf / Laser house colour after Reinf482 (zero bytes; NOTES, miss/, t/probe.sh): chrono reinforcement 0x63A880 94.17 first draft (miss/chrono_63a880_94.17.cpp, shape 98.46, scored in the reinf population; leave infantry_piggyback_ptr.hpp out and define Query in comip's real _QueryInterface shape so both queries inline; residue: Move_To argument (`CoordStruct(coord)` fixes that block but swaps esi/edi, 81.77) and the final commence loop's first unlink (lea + indirect store)), Create_Reinforcement 0x63A050 99.55 (drop-pod newcell forms tried; loop 1's X is table-first in ours), Draw_House_Color 0x533C80 54.51 (miss/house_533c80_54.51.cpp; original branch order; frame 0x6C vs 0x64; this in ebx). TeamClass residue untouched. Rule: `RGBClass(r, g, b)` evaluates its arguments right to left after all three doublings are loaded.
- WOL main / ModemHost after Wol483 (NOTES, w/; r1 Wonline_Main 884 B + 0x753F50 __fastcall rename, r2 Select_Multi_Map/Select_Random_Map 1,217 B, r3 Send_Options 772 B): ModemHost::Dialog_Proc 0x598FA0 90.60 (w/dp_r.cpp; TibSun outer switch order; only Read_Tech_Level still inlines, needs ~one more small helper of budget before it; BM_GETCHECK reader edits unchecked against the readers' rows), 0x73A680 ??_E (106 B) unattempted.
- OWNER DECISION (02:50Z Nov 2): codex1 unblocked. Conquer169 NOTES and drafts copied to coordination owner-reference/Conquer169. A guarded Tracker 0x4128A0 declaration in codex3's foot.hpp, or a unit-only header, is allowed as a plain P delivery (standing small-header rule).
- LoadDlg.CPP complete and Multiplayer after LoadDlg485 (NOTES, w/, f/, hdr/; r1 1,764 B, r2 Dialog 2,068 B, r3 Init 0x513290 328 B, r4 0x5B7840 216 B): Multiplayer 0x5B8490 71.06 (shape 100 on r4's sources; Trim_Leading/Trim_Trailing " " temporaries get separate slots in the original), 0x5B7CE0 (677 B) undrafted (CounterClass), 0x5B8480 9 B InitializerBase ctor COMDAT, caller unidentified. Rules: a wrong or mis-mangled string literal can still score 100, and only check_plans refuses it; in Dialog, Pick_Filename and Clear_List stay out of line on budget alone.
- TeamClass after Team486 (NOTES, w/, t/; r1 0x6BE440 599 B): 0x6BE010 76.32 (needs ~4 more inline-candidate sites after the leader search to keep 0x6BDD80 out of line, rule ≥10 sites; probes 84.56), GatherAtEnemy 0x6BDAA0 95.67 (Center_Coord temp slot +0x44 vs ours +0x28; cell copy store after push esi), chrono 0x63A880 94.17 unchanged.
- WDT/NetDlg/stlscore after Scout484 (NOTES; r1-r6 ~3.7 KB; ranking build/class-work/Scout484/UNITS.md + units_full.tsv on ac309f39a): MapSizeGameOption::Describe 0x728AB0 77.48 (one extra 4-byte local in the original), HouseTypeClass ctor 0x4F90F0 95.24 (second inlined HouseTypes.ID loop registers), Map::Territory_At 0x72A660 79.49 (needs wdt_map.hpp unknown_24 as Surface*), WDT vector template rows (#8/#9, 26 rows) untouched. Dropship 0x4A6B90-0x4A95BF is one ~10.8 KB function; Ion 0x51F150/1F0/290 are guarded atexit dtors needing a pop-08 statics rewrite. Rule: VECTOR_IMPLEMENT_* guards only work when the population's first source defines them before its includes.
- OWNER DECISIONS (03:20Z Nov 2), resolving rulings that blocked near misses:
  (a) coord.hpp: CoordStruct HAS the out-of-line (int,int,int) constructor 0x41B630 and Length 0x41B780 (UnknownVector3 is CoordStruct). Rocket473 landed both as guarded CoordStruct members (RA2_COORD_LENGTH, @refs `??0CoordStruct@@QAE@HHH@Z=0041b630`, `?Length@CoordStruct@@QBEHXZ=0041b780`). Other units use the same guard. This unblocks Particle Fire AI 0x60C7C0 and BuildingLight slot 67.
  (b) RadarClass +0x1244 is a Rect (`unknown_1244`). Evidence: Plot_Radar_Background 0x631600 is exact with it, and the ctor 0x62EDE0 is exact with `unknown_1244(0,0,0,0)`. Deliver it as one round with the ctor rewrite, checked with check_plans --build.
  (c) map_view.hpp and other shared headers: guarded additive declarations are allowed under the standing rule. No per-case ruling is needed.
- TeamType / audio / Voc / UICmnds after Mix488 (NOTES, w/; r1-r4 2,515 B): Add_Message 0x5B4DA0 98.48 (memset/wcscpy register block), UICmnds 0x6F81B0 99.60, RadBeam 0x6358D0 96.95 (colour channel pack order), Find_Disk_Drive 0x715090 ~80 in its real population (anchor 0x715230; the old 86.33 used a local Drive_Info copy), ModemGuest Init_Dialog 0x596540 85.97, GScreen Get_Input 0x4E09D0 82.81 (this/input swap), AudioTimeSpan::Format 0x4039C0 79.73, Voc_Static_Save 0x714A90 74.12. Skipped: 0x40CE70 globals bag (whole-unit takeover), HashString thiscall members 0x4E1140-0x4E1240 (hash_string.hpp declares fastcall free operators at stub addresses: rename first), IPX span (unidentified class), Skirmish 0x6829F0. 0x6C03E0 is the DynamicVectorClass<TeamTypeClass const *> ctor (accepted under a placeholder name).
- Small residue after Small487 (NOTES, w/; r1-r9 ~3.4 KB): MSFont::Print 0x5B44F0 99.17 (first clamp compare ja vs jg: unsigned type), OverlayTypeClass 0x5DD000 87.16 (RGBClass(0,0,0) ctor 0x432D70 out of line in the ore branch), WWMouseClass::Process_Mouse 0x773400 59.17 (needs Surface slot 26 to take Point2D by value, TibSun entry_64: a rename spec first), MSEngine::Add_Rect 0x5B3110 42.71. Not done: Campaign ctor 0x725F40 (+ copy 0x726FD0), WDTSel 0x7302B0/0x730340 (callers first), MPSiegeTeam 0x5ABF60/0x5ABF70 (rdtsc: likely original inline asm), ObjectType 0x5D5790 (move initializer 0x5D5750 from pop-08 into pop-2504), TextLabelClass::Draw_Me 0x6F1620 (layout header). Rule: pick a new row's population by which header statics its includes emit (.CRT$XCU in the candidate .obj).
- WDTMap / WDTState after Wdt489 (NOTES, w/; r1-r3 2,109 B): WDTState() 0x72BEF0 35.15 (VectorClass::operator= inlined where the original calls 0x72CAC0; the temporary's ctor stays out of line), WDTState::unknown_72c3b0 0x72C3B0 57.30 (registers), unknown_72c490 0x72C490 (~1.3 KB) undrafted, MapSizeGameOption::Describe 0x728AB0 77.48 (90.76 variant adds a temporary), HouseTypeClass ctor 0x4F90F0 95.24 plateau, WDTMap loaders 0x729510 (~3.4 KB), 0x72A280, 0x72A880 (Centroid/VectorCursor helpers land with 0x72A880); 0x72A5E0 (accepted in pop-957 as UnknownNamedValue) is the AnimationPalette ctor copy. wdt_state.hpp is in the 0x73FEE0 closure (guard WDT_STATE_DECLARE_CONSTRUCTORS); WDTTerritory must keep its unknown_0c/unknown_15[] arrays for MapSeedClass::Apply_WDT_Territory 0x578BC0.
- VQA32 library / ABuffer tail after Abuf490 (UNITS.md, NOTES, w/, prefix3.cpp; r1 unvq.cpp 2,067 B): the "[ABuffer]" span 0x775B60-0x781FF0 is ABuffer.cpp plus the Westwood VQA32 player library (audio, buffer_, config, drawer, dstream, loader, task, timer, unvq); all C files complete except loader.cpp, task.cpp (VQA_Reset 0x77C7D0) and unvq.cpp. 0x77EDD0-0x781571 is genuine handwritten assembly (AudioUnzap, VQA_LCW_Uncompress, sosCODEC 0x780560/0x780581, ASM_UnVQ_*, cpuid/rdtsc/FPU helpers; TibSun ships them as .asm): handwritten-assembly ledger, then linker thunks and CRT. Open: UnVQ2_C0_4x4_TRANS 0x77D940 99.16 joined (w/jp/o0213.cpp; opaque-tail src in edx vs ecx; byte-exact alone but the tails merge in the population), UnVQ2_C0_4x4_KEY 0x77DD90 82.90 and 4x2_KEY 0x77E9E0 82.53 (src in ebp vs ours edi), C4_4x4 0x77D0C0 74.04, C4_4x2 0x77D5B0 86.84, Load_CBPZ 0x77B140 96.77 plateau; loader.cpp misses to rescore joined.
- WDTState / WDTMap after Wdt492 (NOTES, w/, x/729510.dis; r1 1,554 B, r2 Load_Anim 651 B with Get_Drawer 0x72A510 under #pragma auto_inline(off), since the original never inlines it): WDTState() 0x72BEF0 36.36 (w/ws1.cpp), loader 0x729510 (~3.4 KB) mapped in NOTES and undrafted (resume at x/729510.dis line 700), loader 0x72A880 (~1.6 KB) + Centroid/VectorCursor helpers not started (move 0x72A5E0 into pop-3590 with them).
- Map.CPP second half after Map491 (NOTES, w/, hdr/, u.py/us.sh/unrec.py; r1 2,123 B, r2 Closest_Passable_Cell 0x568ED0 438 B, byte-exact under the TPoint2D Cell model): Pick_Random_Tile_Variant 0x55D640 71.98 (block layout; needs hdr/ overlay lines), Place_Shore 0x55CEF0 84.78, Get_Bridge_Zone_Connection_Cell 0x564F70 85.15 (was 91.09 under the old model), Get_High_Ground_Mask 0x55BD70 49.58, Mark_Fill_Area 0x567710 84.49, Closest_Edge_Cell 0x5689D0 43.05. Rules: rescore old misses after a Cell model change (0x568ED0 became exact with no edits); never redeclare a class array the unit already defines (an empty `_$E` initializer renumbers the unit's statics).
- VQA32 loader after Vqa493 (NOTES, src/, hdr1/, w/join.py; r1 Load_VQF 0x779E90 1,196 B, VQA281's old draft, exact when joined, 83.69 standalone): VQA_LoadFrame_Internal 0x778950 99.79 (3,397 B; own `stopframe` local; VPKZ case calls Load_VPTZ; residue [edx+edi+8] vs [edi+edx+8] in both inlined ReadData helpers), Load_MFCI 0x77A4C0 84.25, Load_MSCI 0x77A940 78.10, Load_CBPZ 96.77, VQA_Reset 0x77C7D0 75.68, UnVQ2 TRANS 99.16 / KEY 82.90 / 4x2 KEY 82.53. Unit nearly exhausted.
- Cell-model rescore after Map495 (NOTES with full table, w/, hdr*/; r1 Place_Firestorm_Wall 0x56A480 478 B; RA2_COORD_FROM_CELL_INLINE now in the Map unit's first source): Place_Wall 0x56A660 92.26 (w/pw1.cpp; inner placement step: Y computed first into dx in the original), Find_Bridge_Span_End_Cell 0x5653C0 73.28 (needs RA2_POINT_LENGTH; stack homes and loop layout), Tactical Draw_Wall_Placement 0x6A6290 78.49, Spread_Tiberium 0x478A40 (85.84 old) needs a rename first (0x478BA0 takes TiberiumClass *, not bool), Cell Is_Near_Tunnel pair (static 0x47CFC0 must inline; defined later in the unit). Follow-up: Map drafts using Cell_Coord/Cell_Center where TibSun writes Coord(cell)/Unlimbo(cell) are worth one retry.
- WDTMap after Wdt494 (NOTES, w/g1.cpp, hdrg/, pl/p1.json; r1 Centroid += / Average 108 B under CENTROID_DECLARE_MEMBERS): loader Map::Load 0x729510 (3,440 B) 99.81 (one SideBar X load order; header overlay hdrg/ keeps the other 28 rows accepting; needs RA2_RECT_POINT_INLINE in the first source 0x728FD0, which must build on r1's version of that file), INI builder 0x72A880 (1,664 B) mapped in NOTES, needs a shared TRect<int> (COMDATs 0x72AF50/0x72B090/0x72AF70/0x72A7B0 land with it).
- Near497 (zero bytes; NOTES, lab/, w/, pl/): Map::Load 0x729510 99.81, VQA_LoadFrame_Internal 0x778950 99.79, Place_Wall 0x56A660 92.26 all unchanged. Lab: for `local.X + this->member.X` VC6 always makes the member the add destination; VC6 normalises address trees ([edx+edi+8]). Untried: unknown_44 read through an inline accessor of another type; Data element type or macro ReadData helpers. PARKED: one more attempt only with a new mechanism.
- Joined rescore after Rescore496 (zero bytes; NOTES has the full 98-entry table, w/rs.py joined scorer with @ref _$E/_?$S renumbering, w/fixinc.py, f/ fixed copies): every compiling old draft joins at its recorded score (genuine register/schedule misses), except BuildingType Get_Draw_Rect 0x45E290 (98.65 standalone, 83.07 joined in pop-3080: something inlines in the unit), BuildingLight ctor 0x432FC0 (30.00 -> 65.49 joined), Tunnel Stop_Moving 0x6EFDE0 (82.91 -> 85.71). About 25 old drafts no longer compile on HEAD (renamed headers/members; list with blockers in NOTES). Joined scoring needs _$E/_?$S renumbering, or old names bind to other units' symbols.
- Map/Cell after Map498 (NOTES, w/, hdr*/; ren1, ren2, r1 Is_Near_Tunnel_ES 427 B): a const method reaches Adjacent_Cell 0x476AC0 through the const inline wrapper (one extra inline level, which changes the /Ob2 budget), so Is_Near_Tunnel_ES had to become non-const. Making 0x476AC0 itself the const out-of-line form, as Westwood CELL.H does, breaks five accepted rows (refused). Is_Near_Tunnel_NW 0x479CF0 88.10 (last two Has_Tunnel sites must both be out of line), Spread_Tiberium 0x478A40 85.84 (registers in inlined 0x476AC0), Destroy_High_Bridge_Span 0x558660 76.36 (frame 0x3C vs 0x4C, twin of 0x553000), Find_Bridge_Span_End_Cell 0x5653C0 73.28 (TibSun while(true) shape but no entry jmp). Undrafted: 0x562F50 bridge collapse (3,568 B).
- ObjectType / MSFont / WDTMap builder after Mix499 (NOTES, w/, hdr/; r1 MSFont::Print 372 B: the unsigned literal written on both sides, `(0 >= oem - 33u) ? 0 : oem - 33u`; r2 ObjectTypeClass::ObjectTypes init 0x5D5750 + guarded atexit dtor 0x5D5790 149 B). OWNER DECISION (05:15Z Nov 2): r2 renamed ObjectTypes to the class static member inside the whole-population plan, not as a separate apply_rename spec. Accepted, because only same-population sources name the symbol and the check passed. WDTMap INI builder 0x72A880 62.65 joined, parked (w/ini_best.cpp, hdr/: new trect.hpp TRect<T>, guarded VectorClass::Count(), CDFileClass(Wstring const &) 0x46FD60; residue is the inline budget reversed: the original inlines List<INISection*>() and calls the cursor ctor 0x72B090 and operator= 0x72AF50 out of line). TextLabelClass::Draw_Me 0x6F1620 decoded in NOTES; needs a real TextLabelClass : GadgetClass header (the ctor 0x6F15C0 uses a stand-in, pop-31). Campaign ctor 0x725F40 not attempted.
- Ports / ID header after Port500 (NOTES, x/, h/; r1 PhoneEdit Dial/Add 825 B + HouseTypeClass ctor 600 B, r2 RulesClass::Sides 428 B; RulesClass::Sides needed the `"Sides"` literal @ref, which was the real cause of Rules23's .rdata refusal): Read_Scenario_Descriptions 0x670C50 94.54, TAction show-text 0x6B0440 92.86, Planning_Can_Add 0x615ED0 92.00 (needs a __fastcall rename), Get_Draw_Rect 0x45E290 (joined, Free_Buildup 0x45E920 inlines where the original calls it; the reason is still open), BuildingLight ctor 0x432FC0 76.62 natural (byte-exact with a diagnostic probe: needs one natural inline site after the second Coord_Along_Facing). Blocked ports listed in NOTES (0x66E380, 0x5135F0, 0x4141C0, VoxelAnim, Tactical).
- MapClass::Collapse_Cliff 0x562F50 after Bridge501 (zero bytes; NOTES, w/best_z1.cpp + EXTRA 54fab0=w/fab0a.cpp, hdr/; TibSun map.cpp ~l.9745): 86.66 (shape 97.92; first half 0x562F50-0x563645 byte-exact; diagnostic w/q1.cpp 90.77 with one forced out-of-line site). Blocker: the subzone-index call sites: the original calls 0x54FAB0 at sites 1-3 and inlines it at site 4; a Fine_Subzone reference helper (unevidenced hypothesis) reproduces 1, 2 and 4, but site 3 still inlines. The original's remaining inline budget at site 3 is far below ours. Rules: VC6 evaluates arguments right to left, so only an assignment argument comes first (lab-confirmed).
- ID sweep after IdSweep503 (zero bytes; NOTES table): Port500 already captured every ID-residue miss. Best remaining misses with inlined vector calls are Planning 0x617AF0 at 90.00 and SuperClass::Grant 0x69CCF0 at 89.32. About 15 more old drafts no longer compile on HEAD (list in NOTES).
- TextLabelClass after TextLabel502 (ren1 real class, r1 Draw_Me 439 B): Campaign ctor 0x725F40 parked at 86.69 joined (w/campaign_best_8669.cpp; ternary CSE folds two chains; edi/ebp in the INI tail; GENERIC_LIST_IMPLEMENT_CONSTRUCTOR makes it exact but breaks four other rows, so it is not the original shape). Follow-up zero-byte retype: MessageListClass's UnknownMessageNode (message_list.hpp, pop-3603) is TextLabelClass.
- SuperClass after Super504 (NOTES, w/, t/j.py gs.sh; r1 0x69CB30 301 B + Discharged 0x69D090 765 B). OWNER DECISION (06:20Z Nov 2): unknown_69ca70 uses `Delete((AbstractClass *)this)` upcasts at every Delete site. That is one form applied across the function, a natural base-pointer call, so it is accepted and is not steering; the equivalent fallback (`Delete(this)` + `if (AnimDetached != false)`) is recorded in the lane README. Open: Grant 0x69CCF0 89.32 (only the final Suspend(true) Stop inline; budget pattern needs unknown_69ca70 ~30 units larger and the pre-Recharge code ~55 cheaper; lands with COMDAT 0x69ED30, a pop-42 seed), Place 0x69D850 (4,388 B) 61.13 (waits on the parked comip model). The rest of Super.CPP is accepted.
- Audio DS after Cc505 (NOTES, w/; r1 Audio_Level_Fade_To 5 B): Audio_Thread_Proc 0x4094D0 (709 B) BYTE-EXACT locally (w/tpf/, overlay w/hm2) when AudioThreadBlock::Device and AudioChannelBuffer::FrameBytes are not volatile, but Audio_DS_Close 0x40A130 then misses (96.43). Suggested fix: make the global volatile instead (`extern AudioThreadBlock volatile Audio_Thread;`, a rename spec + casts in DS_Init; overlay w/hm3). Population-3434 is not the DS TU (the DS rows 0x409390-0x40AC80 need their own population, frozen attempt w/r2_draft/). Rule: a block ending in a forward `goto` is laid out after the function's returns. Misses: Audio_DS_Channel_Start 0x40A260 60.87, Channel_Open 0x40A180 93.10, AudioLevelSet::Combine 0x4010C0 92.98, Audio_Remove_Devices 0x403210 61.11, Audio_Ring_Is_Full 0x408C80 53.33, unknown_drag_info 0x736490 77.46.
- Near506 (NOTES, w/, lab/; ren1 + r1 Planning_Can_Add 215 B, ren2 MessageListClass nodes are TextLabelClass with UserData1 as int): Read_Scenario_Descriptions 0x670C50 94.54 (the second wcsncat count folds unless `used` is read again later: lab/t2, t3), TAction show text 0x6B0440 92.86 (Rules in eax vs ecx), Planning 0x617AF0 90.00 (inline budget). Rules: an if/else-if with duplicated statements can fix a register permutation that `||` causes; a widely included header must not pull in a wide header closure (it renumbers header-static populations).
- Audio after Audio507 (NOTES, w/; ren1 Audio_DS_Close __fastcall + r1 Audio_Thread_Proc 709 B, ren2 + r2 Audio_Level_Set_Combine 164 B as a free __fastcall function, r3 Audio_DS_Open 372 B): making the volatile global work fails (Handle becomes volatile and DS_Init/DS_Release miss); the no-argument __fastcall probe was the fix. Misses: Channel_Start 0x40A260 60.87 (textual layout kept), Channel_Open 0x40A180 93.10 (96.55 with a speculative volatile unknown_a8, not delivered), Ring_Is_Full 0x408C80 66.67 (setle form), Remove_Devices 0x403210 61.11, TimeSpan::Format 0x4039C0 79.73, AudioLevel::Update 0x4070F0 74.63. Undrafted: System_Shutdown, Create_Device, Bag_Read, Queue_Update, Ring_Destroy. Probe order for audio rows: the no-argument __fastcall convention, then free function vs member.
- Scout508 (UNITS.md top 30 + units_full.tsv on 24ba6f202; r1 CPU type 305 B, r2 Tube 224 B, r3 ScenarioCheckpoint 265 B, r4 tracker.cpp 1,169 B unit complete): Fill_Color_Combo 0x4D2080 86.09, FootClass Safety_Point 0x4BB3F0 41.46 (original reuses the dead `from` argument slot), Adjacent_Coord_With_Height 0x491880 69.44. Not started: TaskForceClass implicit copy ctor 0x6B69D0 (true 240 B) + 0x6B6AC0, GadgetClass 0x4CF290, WaypointPath Save 0x725170 85.44, KamikazeTracker 0x5317C0 87.67, TriggerClass Reset 0x6ED680 70.60. Rules: `extern T x;` after a class-type object's definition in the same TU makes VC6 emit a second dynamic initializer; dynamic_cast/typeid need `@ref ??_7type_info@@6B@=007b15e4`.
- PlanMgr.cpp after Plan509 (NOTES, v/, x/; ren1, r1 490 B, r2 Planning_Draw_All 411 B). Rect family: the original calls Planning_Coord_Pixel, Planning_Centered_Rect and PlanningNodeClass::Coord out of line when they sit 2-3 inline levels deep, and expands them in shallow callers. Ours expands one level too many, usually Centered_Rect inline with its Rect ctor 0x42BCD0 out of line. This one cause covers Is_At_Pixel 0x611230 78.95, Outer_Rect2 0x612C30 84.62, 0x612300 80.85 (true 281 B), Draw_Marker 0x6120F0 75.36 and Draw_Remembered 0x618090 35.66. Others: 0x617AF0 90.00, Thick_Line 0x61A6A0 88.57 / Dashed 0x61A6F0 95.35 (push scheduling), Fill_Marker_Colored 0x619BD0 96.92 (true 205 B), 0x61A3C0 47.59. Undrafted: 0x6182F0 (2,230 B), 0x618C00 (2,076 B), 0x619420, 0x619870, 0x612420, PlanningTokenClass rows.
- Audio after Audio510 (NOTES, w/; r1 Create_Device 632 B + TimeSpan::Format 177 B, ren1 shutdown functions return void, r2 Audio_System_Shutdown 347 B + Audio_First_Device / Audio_Cursor_Advance takeovers, r3 Audio_Bag_Read 72 B): Remove_Devices 0x403210 88.51 (needs Device_Remove/Destroy inlined from pop-3592 while First/Advance live in pop-3644: a population merge, with Create_Device kept alone), AudioLevel::Update 0x4070F0 84.16 (Flags register), Queue_Update 0x4090E0 47.85, Ring_Is_Full 0x408C80 53.33 (no callers). Rules: which population a row is joined into decides what inlines (Create_Device is exact only in a unit without the TimeSpan methods and Device_Destroy); to keep a cursor in memory, walk it with inlined free helpers taking &cursor.
- Pick511 (NOTES, w/, ren1/, pl/tf/; r1 Kamikaze AI 187 + Trigger Reset 190 + script mission 283 + Cargo Attach 143, r2 RTTI name table 93): TaskForceClass copy ctor 0x6B69D0 (240 B) exact only with AbstractClass +0x14 as a named bitfield struct member `AbstractFlags {IsTechno, IsObject, IsFoot}` (Pick511/ren1 spec over 89 files), but that breaks Pick_Lobby 0x744090 (parity of struct types in its headers) and InfantryClass 0x505390 (X add order): rematch both, then land. GadgetClass::Extract_At 0x4CF290 90.91, WaypointPath Save 0x725170 85.44; 0x40DBD0 needs its two conflicting manglings unified. Rules: repeating both calls in each branch gives a cross-jumped shared tail; switch case blocks are laid out in source order; an implicit copy ctor copies direct bitfields bit by bit but a named struct member as a whole byte.
- PlanMgr after Plan512 (NOTES, v/, lab/, x/fam.py; r1 901 B, r2 Draw_Marker 309 B): Draw_Remembered 0x618090 58.89 (Rect() must be refused under Draw_Marker_Outline -> Outer_Rect2 -> Outer_Rect), Draw_Node 0x619870 41.19 and 0x619420 34.63 (Member_Owner, Techno_Color, Branch Coord, CoordStruct(-1,-1,-1) ctor stay out of line in the original), 0x617AF0 90.00, 0x619BD0 96.92; 0x618C00/0x6182F0 not started.
- Mix513 (NOTES; r1-r3, ren1+r6, r7, r8 msgloop helpers 384 B; 2,416 B): Add_Accelerator 0x5B6130 91.43 (true 104 B), Average_Coord 0x5D5010 75.00, Remove_Devices 0x403210 88.51. Rule: TibSun DirType::Direction(Cell,Cell) keeps a dead `if (cell1 == cell2) Facing = 0;` that makes VC6 load from.X as a word and share the dead argument slot (Safety_Point 0x4BB3F0 exact).
- Flags514 (NOTES, w/; r1 AbstractFlags named struct member, r2 TaskForceClass copy ctor 0x6B69D0 240 B): Pick_Lobby 0x744090 flips with the parity of struct types declared before a point inside the first house_type.hpp inclusion. RA2_ABSTRACT_FLAGS_UNNAMED, defined in Refresh_Wonline_Players 0x73FEE0's source, keeps three direct bits there (codex2 told). InfantryClass 0x505390 needs `transport_ready = object->AbstractFlags.IsFoot != 0;`. GadgetClass::Extract_At 0x4CF290 plateau at 90.91 (~70 variants).
- PlanMgr Draw_Node family after Plan515 (zero bytes; NOTES, v/, lab/s/, x/v.py): 0x619870 47.00, 0x619420 35.62, Draw_Remembered 58.89, 0x618C00/0x6182F0 not started. Findings: Branch_Coord and Own_Branch_Coord need named-result bodies (v/bc2.cpp, v/obc2.cpp; byte-exact) so that 0x610950 is called; the branch count must be a local; the PlanningEventTargets cursor getters are static. Inliner labs: top-level sites are decided in forward source order against about 145 units per function; a refused callee costs nothing; for nested sites the result depends on how many top-level sites follow the parent (formula open). PARKED after two zero-byte lanes; resume only with the nested-call rule pinned (InlineLab518).
- OWNER DECISION (10:25Z Nov 2): Near517 r4 ModemHost::Dialog_Proc writes all 10 BM_GETCHECK checkbox readers in one form (`int state = SendMessageA(...); bool checked = state == 1; field = checked;`). It is one rule per kind across the unit, used for /Ob2 sizing, so it is accepted. Near517 open: Add_Accelerator 0x5B6130 91.43, Fill_Color_Combo 86.09, Spread_Tiberium 85.84, Average_Coord 75.00, Read_Scenario_Descriptions 94.54. The Overlay Write_INI 0x5DBA30 entry is stale (accepted in 9ff899d3d).

## Scout516 (2026-11-02, closed; 1,616 B landed in r1-r5)
Resume points and tried variants are in build/class-work/Scout516/NOTES.md, with drafts in w/.
- Fill_Port 0x66D5A0: 87.92 (703 B true extent). Only register choices differ, at three sites. Draft fp_a.cpp.
- IPXConnClass::Start_Listening 0x523C80: 53.97 (106 B). Ours spills the unsigned-short Socket argument to the stack; the original keeps it in esi. Draft sl_a.cpp.
- MapSizeGameOption::Describe 0x728AB0: 72.07 (177 B). The original reserves a 4-byte local for the operator+ temporary; ours reuses the dead territory argument slot. Draft ms_a.cpp.
- Not started: TerrainClass Render 0x6E4430 (needs an override declaration; check the vtable emission first), the CCINI overlapping rows 0x46AEA0/0x46BEFE, and the header-static initializer seeds 0x40ACB0-0x40F0A0.
- OWNER DECISION (10:15Z): BaseNodeClass operator== / != / > are out-of-line members guarded by RA2_BASE_NODE_MEMBER_OPERATORS, which only the unit's source defines. Every other includer keeps the free inline operators, so accepted rows are unchanged. Landed as Scout520 r1 (bd6b5dee4).
- Lessons: guard even a plain non-virtual member added to a widely included header; a caller of a double wrapper keeps the value on the FP stack; plans that take over rows from hand-written seed populations (pop-88, pop-129) need "allow_split": true.

## Scout520 (2026-11-02, closed; 444 B landed in r1-r2)
Resume notes are in build/class-work/Scout520/NOTES.md.
- PlayerProfile::Populate_Dialog 0x739B70: 74.72 (1,309 B). The only gap is one extra 4-byte stack slot. From the second statistic site on, VC6 keeps GetDlgItem in ebp, where the original calls it directly at every site and keeps the conditional result in ebp.
- 0x4D4520, 0x4D4620/0x4D4640 and 0x4D46C0: each is exact alone but must join pop-2660. An `extern` after the definition makes VC6 emit a duplicate _$E initializer/atexit pair. OWNER RULING (10:25Z): guard those externs the way RA2_WARHEAD_LIST_DEFINED does. Assigned to Scout522.
- Blocked on identity or layout: 0x40CAB0 (needs LogicClass's vtable and Submit; currently accepted under the UnknownList832470 alias), 0x40F090 (the StaticBufferClass layout contradicts its constructor at 0x69A1A0), and 0x4D45F0 (the version object is polymorphic).
- 0x4B550D is a .data switch-table entry, not code.

## Ob2Apply519 (2026-11-02, closed; 0 B landed)
Resume notes are in build/class-work/Ob2Apply519/NOTES.md.
- Collapse_Cliff 0x562F50: 86.66 -> 91.02 (shape 98.76). Every call now inlines or stays out of line as in the original, using the cc/f/v10.cpp form of 0x54FAB0, which is still exact. What remains is register allocation in the three half-2 loops. Not yet checked: 0x54FAB0's other callers 0x5688A0, 0x54FB20, 0x54FA60 and 0x54FC60 with v10.
- BuildingType Get_Draw_Rect 0x45E290 joined: 83.07 -> 98.65, equal to its standalone score. Free_Buildup uses the TibSun nested-if delete shape (bt/p/q1.cpp) with a lab stand-in class, which still needs evidence for a real RA2 shape class with an inline destructor. What remains is the Types349 Union register swap.
- Planning 0x617AF0: 90.00, unchanged. The original spends roughly 90 to 156 more IL units at depth 1 before the `int listed` loop. No natural shape found.
- Not attempted: Grant 0x69CCF0, WDTMap 0x72A880, Draw_Tiles 0x6A7BA0, LdPrgMgr 0x535BF0, Campaign ctor 0x725F40, Draw_Node 0x619870.

## Scout522 (2026-11-02, closed; 1,700 B landed in r1-r4)
Resume notes are in build/class-work/Scout522/NOTES.md.
- Populate_Dialog 0x739B70: 85.55 (w/Populate_Dialog_00739b70_best2.cpp). At each stats site the original calls GetDlgItem before taking the text and keeps the ?: pointer in ebp; ours takes the text first and caches GetDlgItem in ebp.
- Fill_Port 0x66D5A0: 87.92, parked. For short temporaries the original picks ecx/edx where ours picks eax/ecx.
- The pop-2660 .CRT$XCU run 0x7CA01C-0x7CA14C is one contiguous unit, so 0x4D4620/0x4D46C0 can only join after every earlier entry. The blocker is the version object 0x4D45F0.
- OWNER DECISION (11:00Z): the version object (ctor 0x712B20, vptr 0x7A2ABC, atexit 0x4D4610) is a polymorphic class with an inline virtual destructor whose scalar deleting destructor is 0x4D4980. This is a hypothesis from the one-slot vtable; the class name stays unknown_ until RTTI or strings show it. The full join of the 0x4D4540-0x4D48D0 entries into pop-2660 goes ahead on that layout.
- OWNER DECISION (11:00Z): unit-wide macros defined at the top of a unit's first source (RA2_RECT_POINT_INLINE, RA2_CCINI_UNIT_MEMBERS, the *_DEFINED list guards) are the standing pattern for unit-specific inline or declaration choices.
- Fixed: the player_profile.hpp comment for Save 0x7395D0 now sits on Save and says wolinfo.ini.

## Scout521 (2026-11-02, closed; 815 B landed in ren1, r1 and r2)
Resume notes are in build/class-work/Scout521/NOTES.md, with drafts in w/.
- GScreenClass::Get_Input 0x4E09D0: 82.81. Only `this` and `input` are swapped between esi and edi.
- LineTrail: ctor 0x5393E0 94.55 (operand order of the inlined Add's growth sum); AI 0x539530 66.06 (the original rereads ActiveSlot from memory); Draw 0x5395C0 65.64 (needs a guarded DSurface::Draw_Trail_Line_4AE9C0 declaration, drafted in hdrl/).
- OverlayClass::Mark 0x5DA970: 82.62 under the CellModel400 TPoint2D<short> model, against 98.61 under the old model. The inner fixup sum uses one register where the original uses two.
- MapPreview Create_Preview 0x61D660: 62.63. Adding TibSun's originy makes it worse.
- MPSiegeTeam 0x5ABF60/0x5ABF70 use rdtsc in an ebp frame: original inline assembly, a ledger category, not C.
- Dropship 0x4A6B90/0x4A9450 are fragments of one ~10.8 KB function.
- RTTI: vtables 0x7A4554 and 0x7A4574 are DynamicVectorClass<AnimClass const *> and VectorClass<AnimClass const *>; 0x7A2464 is the AnimClass * instantiation. The storm lists and pop-1597 rows 0x520C40-0x520F50 need a retyping rename batch. The bytes are identical, so this is a naming fix only.
- Tool: Scout521/t/check_ren_then_plans.py checks a rename spec plus its dependent plans in one throwaway worktree.

## Scout523 (2026-11-02, closed; 4,103 B landed in r1-r8)
Resume notes are in build/class-work/Scout523/NOTES.md.
- Get_Mangled_Port 0x5BAF50: 99.37. Multiplayer_Debug_Print 0x526D90: 99.25 (99.55 with an explicit loop guard, rejected as steering). Get_Allocation_Delta 0x5BAC50: 99.20 (jump threading drops a comparison). Add_Compressed_Events 0x627B60: 95.72 (esi/edi swapped, even with the guarded QueueClass Add overload). Get_Next_Port 0x5B9F10: 82.61. Set_Item_Visible 0x4DE960: 66.67; its true extent is 115 B, not the inventory's 64.
- The "loop tail" blocker: the original ends Get_Next_Port's loop with `jne top` plus a separate return copy; VC6 gives us a shared `je exit; jmp top`. The same loop is inlined in Get_Mangled_Port and twice in Detect 0x5BA2C0 (2,447 B). Assigned to Scout526 as a 75-minute study.
- FirewallSettings is 0x14 bytes: the field at +0x10 is the port pool 0xA71B28.

## Scout524 (2026-11-02, closed; about 5.0 KB landed in r1-r8, r10 and r11)
Resume notes are in build/class-work/Scout524/NOTES.md.
- Select_Game 0x5135F0: 93.08, the jump-table scoring ceiling. The back-edge constant restores at +0xAE6 come out in the wrong order. SpotLight shapes 0x5DD760: 55.83. Made_A_Kill 0x713360: 63.16 (the original keeps VeteranCap as an FP rvalue).
- Hidden units: translation units without .CRT$XCU initializers merge into the previous XCU span in Scout516's ranking (Interpal inside "Init.CPP", version/veteran inside "[VeinholeMonsterClass]"). Look for unaccepted gaps between accepted rows.
- OWNER DECISIONS (12:45Z):
  - Rename UnknownVersionObject to VersionClass (RTTI .?AVVersionClass@@, COL 0x7BA090), 0x4FEF70 to HSVClass::Adjust, and unify the two declarations of 0xA71B18 on FirewallSettings. All three are assigned to Scout525 as one rename round.
  - The lobby.hpp +0x44 TibSun bit-fields appear only under the version unit's macro; everywhere else the field stays `unsigned long Flags`, because of the Pick_Lobby parity rule. Accepted.
  - Unit 0x40CE70 is still blocked by the Map global 0x40D060/0x40D080, which needs the MouseClass ctor out of line; r8's population should be folded into the whole unit later.

## Scout526 (2026-11-02, closed; about 6,070 B landed in r1, r2 and r4-r11)
Resume notes are in build/class-work/Scout526/NOTES.md.
- Detect 0x5BA2C0: 83.54, shape 98.86 (w/det/h0.cpp plus head.cpp). In the mangler loop the original keeps the found-count in memory and the x4 index in ebx; ours swaps them and needs 4 bytes more frame.
- 0x4E1350: 62.92 (w/px/a.cpp; Scout525's range). 0x753F10: 54.05 (codex4's range).
- The scheme-table unit 0x603380-0x604CC0 (~5 KB) is assigned to Scout527: draft the whole unit, take over about 40 template instances, and keep DynamicVectorClass<char *> out of the unit.
- OWNER DECISIONS (14:50Z): the r11 static_buffer.hpp layout (Capacity +0, Buffer +4) and the new surface_region.hpp are accepted (landed). Merge the duplicate HashTableClass declarations (scheme_table.hpp and map.hpp) on the TibSun argument order (growth, count, hash); assigned to Scout527. Rename the PacketClass::Find_Field source file later.

## Scout525 (2026-11-02, closed; about 11.6 KB landed in 38 rounds plus ren1 and ren2)
Resume notes are in build/class-work/Scout525/NOTES.md.
- The gap space below 0x5B0000 is exhausted outside held units (aligned ret-preceded starts, rows straddling function starts, atexit and XCU references all scanned).
- Misses: UnknownTracker839EA0 0x4128A0 76.98 (2,337 B; also needs Append_Bin moved from pop-3461 and the 0x413770 As_Cell take-over); IPXConnClass::Start_Listening 79.37; Preview_Tile 0x52E390 81.25; EventClass MEGAMISSION_F ctor 97.67; Wide_Area_Damage 75.89; UnknownBeacon Set 88.46; Pause_All / Resume_All 94.12 / 90.00; Audio_Event_Channel_Done 70.59; voxel Render 98.30 / 83.24; Convert_Voxel_Colors 97.37; Wave Set_Laser_Pixel 95.83, Build_Wave_Shape 88.44, Load 79.67.
- MixFileClass is a plain class (ren2). That moved Cache under VC6's auto-inline cap and fixed the Combat446 0x595770 blocker.
- OWNER DECISIONS (16:15Z), assigned to Scout529:
  - LogicClass::Detach becomes virtual and the Submit override is declared everywhere, so the LOGIC_DECLARE_VIRTUALS guard can go.
  - 0x412390 is renamed to ahtoi.
  - UnknownVoxelRecord88 moves into one header.
  - HeaderStatics 0x536F30 and LightSource 0x537830 use shared/milsectmr.hpp.
  - voxel_cache's StaticBufferClass field names follow ctor 0x69A1A0.
  - The MouseClass Map global 0x40D060/0x40D080/0x40D160 waits for the Sidebar destructor chain (codex4 area, parked).

## Scout527 (2026-11-02, closed; 3,638 B landed in r1-r2, plus ren1 and ren2)
Resume notes are in build/class-work/Scout527/NOTES.md (lab w/u).
- Build_Schemes 0x604540: 94.43, shape 99.30. Only the second loop's stack slots are ordered differently. It is the only function that instantiates DynamicVectorClass<ColorScheme *>, so the tail 0x604CD0-0x604FF0 and 0x6055A0/F0 follow once it is exact.
- PaletteName::Load 0x603380: 89.62. The original keeps the HashObject(key, value) ctor 0x605D80 out of line at depth 3; ours inlines it.
- 0x603D50: 72.73 (the original keeps a constant 0 in ebx). 0x603750: 69.19 (an ebp/edi swap; it would also bring in 0x605120 and 0x6050C0).
- Findings:
  - VC6 inlines members whose definitions come later in the unit.
  - 0x603240 is ~SchemeNode.
  - DynamicVectorClass<char *> copies resolve to the 0x491xxx rows through catalog references, with no suppression needed.
  - 0x605DA0 stays in pop-35 and is bound by @ref.
- OWNER DECISIONS (16:10Z): the int hash return type of ren1 is confirmed. The ColorScheme ctor's 4th parameter becomes PaletteClass * (assigned to Scout530 as a rename).

## Scout531 (2026-11-02, closed; 620 B landed: Render() 0x7178E0 and Convert_Voxel_Colors 0x716FC0)
- Detect 0x5BA2C0: 83.54 -> 99.24, shape 100 (w/dj/best_99_24.cpp; two register choices left). Assigned to Scout532 as a 75-minute pass.
- Build_Schemes 0x604540: still 94.43. hsv's lifetime would have to overlap the first loop. OWNER DECISION (17:30Z): no non-zeroing HSVClass construction, because the zeroing ctor is evidenced by 0x605DA0. Parked.

## Scout528 (2026-11-02, closed; 3,810 B landed in r1-r12; r13 duplicated Scout530 r8 and was not landed)
- The 0x5B0000-0x700000 gap range is exhausted (pad-start rows, thunks and out-of-line wlib instances are done).
- Misses: Copy_Nodes_To (3-arg) 0x613550 94.34; UnknownListState copy ctor 0x6025A0 90.04; Planning selection 0x615DE0 84.09; control registry dictionary 0x5DED60 81.78; window un-subclass 0x5EDB20 69.04; Remove_Member 0x610E70 42.50.
- Later cleanups: ownrdraw has two type views of 0xA73688/0xA73640 (UnknownWindowProcIndex/UnknownControlIndex vs WolDictionary). The r10/r11 explicit specializations stand in for implicit instances and must move when their callers land.
## Scout530 (2026-11-02, closed; about 2,146 B landed in r1-r8 plus ren1)
- Misses: Find_First_Obstacle 0x4BB890 98.89 (with a guarded coord.hpp operator*, now allowed under RA2_COORD_TIMES); Get_Obstacle 0x4BBAF0 91.96; Matrix3D axis-angle ctor 0x58FF50 99.01; operator*(Matrix3D, Vector3) 0x591380 97.67; Pre_Rotate_Y 0x590550 96.59. BombClass 0x435D30 is undrafted and needs map.hpp declarations.
- r6 OwnerDraw 0x601050 is unreferenced. Its __stdcall ABI is a hypothesis.
## Scout532 (2026-11-02, closed; 4,135 B landed: Detect 2,447 B, MapRegionClass helpers 1,561 B, region statics 70 B, 0x56D5F0 37 B)
- Not taken: region list statics 0x56D530/0x56D570 (a guard flag at 0xA6FD40 and extra initializers); the extents of 0x56EAC0 and the 0x56DDA0 split are wrong.
- 0x56DFF0's .rdata weights at 0x7A5BE0-0x7A5BF0 are bound as extern const double; their names and types are a hypothesis.

## Scout533 / Scout535 (2026-11-02, closed; 0 B)
- Matrix3D axis-angle ctor 0x58FF50 99.01, operator*(Matrix3D, Vector3) 0x591380 97.67, Pre_Rotate_Y 0x590550 96.59: in each, the original schedules one integer op one or two FP ops later than ours. About 120 variants tried.
- Find_First_Obstacle 0x4BB890: 98.89. Copy_Nodes_To 0x613550: 94.34.
- Get_Obstacle 0x4BBAF0: 91.96 -> 97.38 (Scout535 w/best_4bbaf0_97.38.cpp). Named temporaries give the right call order but swapped edi/ebx; without them the registers are right and the call order is wrong.
- UnknownBeacon Set 0x42DD60: 88.46, but only with an (int x, int y, int z, int house) signature, which would need a rename spec. Preview_Tile 0x52E390: 81.25.

## Scout534 / Scout537 (2026-11-02, closed; 3,318 B landed: 0x5EDB20 518 B, Multiplayer_Debug_Print 2,208 B, 0x6025A0+0x601780 452 B, LineTrail::AI 140 B)
- Fill_Port 0x66D5A0: 87.92 (registers only). Planning_Same_Selection_Path 0x615DE0: 84.09 (resume from Scout534 w/pl/h10.cpp).
- Select_Game 0x5135F0: 92.40 joined (93.08 standalone). Only the +0xAE6 back-edge restore order is left: edi=-1 and esi=1 come back in the reverse of the original's order. Landing it needs the cheat-code and campaign-choice declarations moved out of the 0x516F00 and 0x5147A0 sources.
- GScreen Get_Input 0x4E09D0: 82.81. LineTrail::Draw 0x5395C0: 65.64 (variant c2 gets the right registers but scores 57.14).
- OWNER DECISION (18:50Z): 0xA780C0 keeps two type views for now: Scout523's local BasicTimerClass in the IPX debug unit and queue.hpp's UnknownElapsedTimer. Neither shared type matches the debug print, so unify them later when a single type fits both.

## Scout536 (2026-11-02, closed; 0 B)
- IonBlast One_Time 0x521A90: 94.19. With the mirror-pointer form the shape is exact but it scores 89.61: two coupled scratch-register swaps.
- Add_Compressed_Events 0x627B60: 95.72, exact shape. The esi/edi pair is nearly tied in priority; two variants flip it, but each also changes the code.
- Queue 0x6279D0: 84.96 -> 90.15 with an `i < 8 &&` guard that keeps the second `if (save)` test. The guard is steering, so this is a resume point only.
- codex1 (19:05Z): Map.CPP second half closed (all 27 left are capped). New assignment: retry them with today's mechanisms, then the truncated ownrdraw.cpp window procedures.

## Scout538 / Scout539 (2026-11-02, closed; 454 B landed: Copy_Nodes_To 0x613550)
- Get_Obstacle 0x4BBAF0: 97.38. The original's register pair appears only when H(last) is a compiler temporary evaluated first (`H(last) + 4 <= H(again)` gives the pair but `add ebx,4`, 96.25).
- Find_First_Obstacle 0x4BB890: 98.89 (the Z running sum is added into from.Z instead of into the sum register). Select_Game 0x5135F0: 92.40 joined (the +0xAE6 pair is the only real diff).
- PaletteName::Load 0x603380: 89.62 -> 98.23 (Scout539 hv/c2, t1 or h9). Two push/mov pairs are scheduled in the wrong order inside Add_Node; landing it also needs the 0x605D80 ctor row.
- Build_Schemes 0x604540: 94.43 (in the /FAs maps hsv always shares the RGB temp's slot). IonBlast One_Time: 94.19.

## Scout540 (2026-11-02, closed; 0 B)
- Add_Compressed_Events 0x627B60: 95.72. GScreen Get_Input 0x4E09D0: 82.81 (register ties decided by use counts; see VC6 notes). 0x603750: 69.19.
- MapSizeGameOption::Describe 0x728AB0: 75.68, after adding the missing MapSize_Labels @ref. A named joined temporary probe reaches 78.26 (Scout540 w/ms).

## Scout543 (2026-11-02, closed; 32 B landed: 0x56EA00)
- early.py pad-start scan below 0x5B0000: only 0x56EA00 (landed) and 0x451BF0 are real; 0x54BE80 is in codex2's hold and 0x475960 is Adj472's miss.
- Draw_Radial_Indicator 0x451BF0 (1,136 B): 97.22, shape 100 (Scout543 w/rad_best.cpp). One register tie is left in the spoke loop. Assigned to Scout544.

## Scout542 (2026-11-02, closed; 0 B)
- LineTrail::Draw 0x5395C0: 65.64 -> 96.94 (Scout542 w/lt/zb.cpp). Three instructions are left; assigned to Scout545.
- Planning_Same_Selection_Path 0x615DE0: 85.86 (w3.cpp is a layout lead). Fill_Port 0x66D5A0: 87.92. Find_First_Obstacle 0x4BB890: 98.89 loose.

## Scout541 (2026-11-02, closed; 0 B)
- PaletteName::Load 0x603380: 98.23. Get_Obstacle 0x4BBAF0: 97.38.
- Control registry 0x5DED60/0x5DEE00: the atexit is byte-exact joined (Scout541 x/jod.cpp), but cannot land yet:
  - The inventory bounds are short: the true bodies are 148 B and 369 B.
  - The Shrink_Table specialization 0x6027E0 must be emitted by its real caller, registry Remove 0x601C50 (Scout541 got 23.17).
  - Assigned to Scout547.

## Scout547 (2026-11-02, closed; 517 B landed: control registry 0x5DED60 + 0x5DEE00)
- CAUTION: the 0x6027E0 explicit specialization now only forwards to a guarded inline Shrink_Buckets() (RA2_WOL_DICTIONARY_SHRINK_ACCESSORS). When registry Remove 0x601C50 lands, drop both the specialization and Shrink_Buckets.
- 0x601C50 registry Remove: 28.63 (Scout547 w/rm1.cpp). Landing it needs operator= inlined (it calls inline setter 0x600510) and take-overs of 0x600510/0x600350/0x600460. 0x6027E0 is also called from the unrecovered window procs near 0x5EC360 and 0x5F8740 (codex1's ownrdraw assignment).

## Scout545 (2026-11-02, closed; 0 B)
- LineTrail::Draw 0x5395C0: 96.94. VC6 adds the extra &current->Value register whenever the entry block both assigns current and reads Value. The 83.67 family (Value read through next at the loop bottom) avoids it but leaves current in ebx; resume from Scout545 w/lt/mA1.
- Planning_Same_Selection_Path 0x615DE0: 85.23. It needs `@ref ??_C@_0BK@INKB@MSG?3PlanningModeHeteroSel?$AA@=007ebdc0`.

## Scout546 (2026-11-02, closed; 0 B)
- Wall_Update 0x475960: 61.27 -> 69.97 (Scout546 w/wx1.cpp; a member-wise Union result and pointer loops). The 73.08 probe (wy3) shows the original loop body has about three more cheap inline calls, probably TibSun-style accessors. The Union arguments are still called in the wrong order. Assigned to Scout550.
- IonBlast AI 0x521340: 79.38 (the vector3 double-divisor operator/ needs VECTOR3_DECLARE_WWMATH; the dead float stores are not reproduced; frame 0xA8 vs 0xB8).
- Wide_Area_Damage 0x47F6E0: 75.89. The original uses all 0x44 frame bytes where ours has 4 bytes of padding; a double probably needs a real stack home in the loop.
- Tool caution: diff_candidate runs share build/diff/<entry>, so run them serially.

## Scout548 (2026-11-02, closed; 0 B)
- Get_Obstacle 0x4BBAF0: 97.38. Diagnostics show VC6 always gives a read-only call-result temporary edi here; only a sub/add destination gets ebx. No source form found that puts the original's read-only temporary in ebx; probably unreachable from source as tried. Park.
- Fill_Port 0x66D5A0: 88.15 joined (`ModemCount++ + 5`, Scout548 w/fp_z4.cpp). The scratch-register rotation is now in step after 0x13E; the original's `add ecx,5 ... inc dword ptr` pair and the eax/ecx swap at 0xCD-0xE2 are left.

## Scout549 (2026-11-02, closed; 61 B landed: Made_A_Kill 0x713360)
- Tracker 0x4128A0 (2,337 B): 76.98 -> 97.61 standalone (Scout549 best_4128a0_97.61.cpp). An ebx/edi swap is left in the three diagonal blocks. Assigned to Scout553.
- SpotLight shapes 0x5DD760: 55.83, but shape 86.12 with the original 0x54 frame (copy-init source rect only). The constant-register roles are left.

## Scout550-552 (2026-11-02, closed; 2,177 B landed: Wall_Update 1,015 B, Wide_Area_Damage 459 B, Fill_Port 703 B)
- OWNER NOTE (20:55Z): Wall_Update uses an identity inline Wall_Rect wrapper to get the call order, and Fill_Port uses a file-local Send_Message wrapper. Both are real C++ that a Westwood source could contain, so they are accepted. They are marked as hypotheses: replace them with TibSun-shaped source if evidence turns up.
- IonBlast AI 0x521340: 81.29 (Scout552 w/ia_best.cpp; about 8 B of frame left: a height slot and the Cell argument copy). LineTrail::Draw 0x5395C0: 96.94 (VC6 reuses one &current->Value for the test and the Draw argument).

## Scout553-556 (2026-11-02; 2,337 B landed: tracker 0x4128A0)
- Tracker 0x4128A0 is exact: a named `side` local for the side bins in diagonal blocks 1-3. Append_Bin 0x412720 and As_Cell 0x413770 are bound by @ref (see the HANDOFF rehead lesson).
- Inline-wrapper lever passes (Scout554/556) left these unchanged; each needs a different source shape:
  - Get_Obstacle 97.38 and Find_First_Obstacle 98.89;
  - LineTrail::Draw 96.94;
  - the Matrix3D trio 99.01/97.67/96.59 (one integer op is placed among the FP ops differently);
  - PaletteName::Load 98.23 (the 0x605D80 ctor now binds byte-exact through hv/c2; pair 1 comes from Load's context);
  - Preview_Tile 81.25.

## Scout557-564 (2026-11-02, late passes; landed: region unit 985 B, BombClass 640 B, Techno timers 42 B, Matrix3D copy 18 B, UnknownBeacon 78 B, Collect_Boundary_Cells 394 B, Find_First_Obstacle 526 B)
- IonBlast AI 0x521340: 96.30 with the original frame (Scout563 best_521340_96.30.cpp). The to_blast copy order, one slot32 register and the fabs operand order are left.
- 0x613E50 Planning.cpp (446 B) needs ~PlanningTokenClass 0x612D20 first (Scout561 w/seed). PaletteName::Load 98.23: pair 1 comes from Load's register context. Get_Input 82.81: it matches TibSun statement for statement. Add_Compressed_Events 95.72, One_Time 94.19, SpotLight 0x5DD760 54.48, and Matrix3D 99.01/97.67/96.59 are unchanged.
- Follow-up rename: fold unknown_timer_ac0178/ac0168 into TechnoClass::ActionLineTimer/TalkBubbleTimer.

## Scout566/569 (2026-11-02 final passes)
- IonBlast AI 0x521340: 97.86 (Scout566 best_521340_97.86.cpp). One integer allocation decision is left: the blast-coord copy order and the second slot32 load register.
- Add_Compressed_Events: 95.72. The esi/edi choice comes from a register preference at the 0x1F arm's storedsize definition, not from use counts (Scout569 t13).

## Scout578 (2026-11-02, closed; 0 B)
- Extract_Compressed_Events 0x6282D0: 43.24 -> 56.53 (Scout578 misses/, overlay misses/event.hpp.overlay). The +0x07 dword stays in ebp only as a real POD union member.
- Execute_DoList 0x628880: fresh draft at 71.71 (j-loop allocation and a 4-byte frame left).
- OWNER DECISIONS (22:55Z):
  - The EventClass payload union may gain a POD target member (RA2Whom {long ID; unsigned char Kind;}) and a Variable {void *Pointer; int Size;} member at +0x07. This is a hypothesis evidenced by the ebp-held dword; guard it under a unit macro if other users change.
  - The Execute_DoList signature becomes (int, int, ConnManClass *, CDTimerClass<FrameTimerClass> *, UnknownFrameTiming *) __fastcall.
  - The new globals 0xA3D23C/0xA3D258/0xA402E0-E8/0xA40D1C and Unknown_00629290(int, int) __fastcall are allowed.
- Remaining unaccepted Queue.CPP rows: Queue_AI 0x623770, Queue_AI_Multiplayer 0x623B00, Wait_For_Players 0x624C10, Process_Receive_Packet 0x6265C0, 0x626CB0, 0x6279D0, 0x629290, Print_CRCs 0x62A360, plus the templates 0x62EA00/0x62EA40. IPX Service 0x525F60 is untouched.

## Scout579 (2026-11-02/03; 2,454 B landed: Execute_DoList 0x628880)
- Process_Receive_Packet 0x6265C0: 49.40 at HEAD -> 87.18 (Scout579 misses/). It needs c3.cpp, a byte-exact rewrite of 0x62E5C0 that refuses auto-inlining, in the same plan, plus the event.hpp POD union overlay.
- 0x626CB0: 52.58. Extract_Compressed_Events 0x6282D0: 56.53, parked after two attempts.

## Scout577 (2026-11-02/03, closed; 2,165 B landed: planning-token teardown 2,074 B and Planning_Event_Result 91 B)
- The in-class PlanningNodeClass::operator delete was an extra /Ob2 site inside ??_G; planning.hpp now drops it. 0x613E50's two list Clears are one file-local inline helper; this is a budget-count hypothesis.
- 0x6130B0: 77 (needs pop-3353 taken over whole, including 0x6142F0). Planning_Selection_Kind 0x616B40: 98.51 (Scout577 sk2's logic differs from the original). 0x616A50 77.83, 0x61A6A0 88.57, 0x61A6F0 95.35, 0x619BD0 96.92. Assigned to Scout581 together with the rest of the PlanMgr.cpp rows.

## Scout580 (2026-11-03, closed; 0 B)
- Process_Receive_Packet 0x6265C0: 87.67, parked. VC6 biases the index-form mega pointer to a non-zero field offset; the original's pointer is unbiased.
- Queue_AI 0x623770 is exact joined, but it lands only with Queue_AI_Multiplayer 0x623B00, which is at 84.67 (Scout580 misses/, queue.hpp overlay).
- Templates 0x62EA00 and 0x62EA40 land with their only callers, Wait_For_Players and 0x629290.
- OWNER RULING (00:20Z): the Queue.CPP unit-local declarations are allowed: the timeout table 0x7EC438, unknown_precalc_max_ahead_a3d57c, unknown_sync_counts_a76b74[8][8], Mono_Page_0059da50, the __fastcall Wait_For_Players, Westwood MAX/MIN, and the function statics bound by @ref.
- Queue.CPP pauses after three lanes (2,454 B in total). The next lanes take the inventory pass-7 rows.

## Scout581 (2026-11-03, closed; 2,477 B landed in r1-r3)
- The PlanMgr Rect family (Node_At 0x615D30, Pick_Node 0x616070; 0x616140/0x617900/0x615C00 depend on them) reaches 96.67/96.05 only with two probe inline sites after Planning_Inflate, so the natural source of those sites is still missing. Planning_Order_Kind 0x615A80 needs 9 or more extra sites.
- Planning_Techno_00615480: 83.93 (loose 98.21); keep that symbol, because EventClass::Execute binds it. 0x611BD0: 51.40 (ours expands operator== 0x61A8B0, the original calls it). Loop_Color 0x6129B0 92.95 and Branch_Color 0x6127E0 95.34 have one register diff each. 0x6130B0 and 0x616B40 were not attempted.

## Scout582 (2026-11-03, closed; 1,336 B landed: Options_Menu_Proc 0x4DD8A0)
- Pass-7 rank (Scout582 RANK.md): 46 workable rows (133,689 B) after holds; 51 rows are held (codex1 ownrdraw 18, codex4 31, House 1, PlanMgr 1).
- 0x685AC0 is ambiguous in pass 7 (the sweep could not decode it), so it is not a pass-7 row; leave 0x68633A until 0x685AC0 is bounded.
- Misses: UICmnds 0x6F81B0 99.60; Motion_Capture 0x53F490 97.63; ParticleClass ctor 0x608440 94.69 (shape 100, two frame slots swapped); Skirmish_Message_497 0x683FC0 97.43; Skirmish_Command 0x6829F0 78.89; Audio_Destroy_Devices 0x403210 61.11 (parked).
- Tool note: check_plans honours RA2_INVENTORY_PASSES only as an absolute path under the check worktree. Plans that state body_bytes don't need it.

## Scout583 / Scout584 (2026-11-03, closed at the account switch; 0 B)
- Rect family (Node_At 0x615D30, Pick_Node 0x616070): an inline IPW(Rect const &, int x, int y) helper fixes the add-order register diff; the inline split needs the Rect() subtree budget at about 166-181 units against the natural 250. 0x616070's true extent is 207 B (to 0x61613F), and the 0x616132 row is bogus.
- 0x6130B0: 78.61 (Scout583 w/rl1, hi2, ut3, h4). 0x613330: 50.13 on its first attempt (w/ts2). 0x616B40: 98.51. Branch_Color/Loop_Color: unchanged.
- Diplomacy dialog 0x6340F0: 65.66, shape 98.27 (Scout584 w/r40f0j1.cpp); a callee-saved register permutation is left. 0x5BBDD0 (netdlg2) was surveyed only; it needs 0x5C5FF0 first.

## Scout586 (2026-11-03, closed; 0 B; resume points in build/class-work/Scout586/NOTES.md)
- LdPrgMgr draw 0x535BF0 (3,978 B): 63.42 (Small467 had 57.39), w/best_535bf0_i2_63.42.cpp with the 0x536D30 rewrite w/d30.cpp (its byte identity is unchecked). The call sequence is exact through an inline Scheme_Pixel helper, which spends IL before the RGBClass ctor site. The frame is 0x1180 against 0x1184.
- LAN lobby refresh 0x5BBDD0 (1,552 B): 82.76, shape 95.44, frame exact. An inline Find_Lobby_Dialog(HWND &) places the tail. From 0x5BC11A the scratch registers are rotated by one. It needs declarations for 0x5C8680 and the globals 0xA71DE8/0xA71E18/0xA71E28.
- Save_List_Selection 0x5C5FF0 (793 B): 94.38; the name and index frame slots are swapped. OWNER ITEM: the accepted 0x5CDA50 Grow_Table (codex3 r259) is an explicit specialization, which makes the original's inlined Grow at site 2 a call (the row drops to 76.60). Landing 0x5C5FF0 needs Grow_Table back as an instantiation of the template. Reconcile the names Unknown_005c5ff0 (0x73FEE0) and Save_List_Selection_005c5ff0.
- Motion_Capture 0x53F490 97.63 and Skirmish_Message_497 0x683FC0 97.43: no change; parked (VC6 normalises every slot-pointer form).

## Scout585 (2026-11-03, closed; 0 B; resume points in build/class-work/Scout585/NOTES.md)
- Spark AI 0x60B670 (1,277 B): 86.56 (w/spark_best_86.56.cpp with EXTRA 0x60B190=w/b190t.cpp). A register rotation and one store/load order after the first Random call are left.
- Railgun AI 0x60C050 (1,904 B): 67.39. The original does not reuse the squared terms between its two Fast_Sqrt calls; ours does.
- ParticleClass ctor 0x608440: 94.69, unchanged (two 12-byte locals swapped).
- Spawn_Particle 0x60B190 in TibSun's early-return form is exact on its own (w/b190t.cpp) and gives the original's layout at both inline sites. Land it in the same plan as the first exact system AI.
- Still open in the family: 0x608BB0 (1,601 B), 0x609540 (1,069 B, TibSun Spark_Behavior_AI particle.cpp:441, with RA2_MATRIX3D_INLINE_COPY) and 0x609D10 (964 B). 0x620FDB (24 B) is a bogus row in header-statics padding.
- fast_math.hpp may have Fast_Acos and Fast_Asin (0x4BA550/0x4BA580) swapped; check before anyone relies on them.
- OWNER DECISION (coord.hpp, reversible): the inline CoordStruct ctor stays the default. Units that see the out-of-line ctors (0x434820, 0x41B630; Particle 0x609540 calls both) bind them per unit through RA2_COORD_TPOINT3D / UnknownCoord434820. Fire_AI 0x60C7C0 (codex4 r42, memcpy helper) moves to that form when next touched. This no longer blocks Particle.

## Scout587 (2026-11-03, closed; 2,058 B landed: ModemGuest Init_Dialog 0x596540 with the Send_Message wrapper)
- Radar per-house row 0x634670: 92.92, shape 100 (w/best_634670_r12_92.92.cpp). Its second Is_Ally call is `house->Is_Ally(player)`. Only a scratch-register rotation is left.
- Video_Mode_Proc 0x543CF0: 73.96. The list, SendMessageA and loop-index registers are rotated.
- Parked after two zero-byte attempts: Main_Options_Proc 0x542590 85.62, IonBlast One_Time 0x521A90 94.19 and Audio_Remove_Devices 0x403210 88.51 (merged pop-3592 + pop-3648; rotated loop forms lose the cached zero in ebp).
- Blocked: 0x68CF90 needs a bool rename whose caller 0x5FED10 is codex1's (pcx_cache.hpp). 0x5C69E0 (63.75) and 0x5CBF20 (43.42) need 0x5C7160 moved to another population and a slot-3 rename.
- Correction: Scout582 RANK rows marked fresh mostly have older drafts (Mix488, Small467 and others). Check jobs/NOTES before calling a row fresh.

## Scout588 (2026-11-03, closed; 964 B landed: ParticleClass slot 67 Draw_It 0x609D10, with frame_rate.hpp)
- Smoke particle AI 0x608BB0: 89.89 (w/sbb0_best_89.89.cpp, EXTRA 0x608250=w/hs250.cpp and 0x6093A0=w/p6093a0.cpp). In both diffs the original uses the left operand as the destination: `fld; fild; fsubp` for `velocity.Z -= Gravity`, and `add eax,ecx` for `height_gl + j`.
- Spark particle AI 0x609540: 64.60, parked. The original calls the out-of-line ctors 0x434820 (two early coordinates) and 0x41B630 (the last one), and an inline ctor always expands at those sites. OWNER DECISION (reversible): add these to coord.hpp as declarations guarded per unit (an out-of-line UnknownCoord434820(int,int,int) and the TPoint3D ctor 0x41B630), carried in the shared/ overlay of the round that first lands one. The draft's file-local stand-in types must not land.
- Spark system AI 0x60B670: 86.56, parked (a 3-register rotation). Smoke system AI 0x60BB70: 37.95. The original calls DVC Add 0x60D050 out of line in the two inlined Spawn_Held_Particle sites and expands it at the last one; measure the /Ob2 budget at the first Add.
- check_plans refuses RA2_INVENTORY_PASSES inside its worktree, relative or absolute ("not in the subpath"). For pass-7 rows, state body_bytes and bound_evidence in the plan.

## Scout589 (2026-11-03, closed; 1,956 B landed: CampaignScoreClass::Presentation 0x466A50 with the Get_Item wrapper)
- Radar row 0x634670: 97.35 (w/best_634670_c1_97.35.cpp; Get_Item on the 0x7EE0AC GetDlgItem only). A scratch rotation is left in the two 0x7EE0CC id loads. Wrapping those two sites rotates the callee-saved registers instead (81.42).
- Diplomacy dialog 0x6340F0: 80.56 (w/best_6340f0_r7P_80.56.cpp; Get_Item everywhere plus Show_Window after the loop). ebx holds EnableWindow in the loop; the original keeps ShowWindow there.
- Video_Mode_Proc 0x543CF0, Main_Options_Proc 0x542590 and Select_Serial_Dialog 0x5CDF00: wrappers neutral or worse (loop-index ties or the /Ob2 budget). Parked. The 0x5CDF00 draft needs shared/session_state.hpp.

## Scout590 (2026-11-03, closed; 0 B; resume points in build/class-work/Scout590/NOTES.md)
- ShipLocomotionClass unaccepted rows: Draw_Matrix 0x676010, Process 0x6765B0 (77.65, w/pr_best_77.65.cpp), While_Moving 0x676F60 and Start_Of_Move 0x6785C0.
- While_Moving 0x676F60 (5,720 B; pass-7 bounds confirmed: prologue at 0x676F60, 7-entry jump table 0x67859C-0x6785B7) is TibSun's DriveLocomotionClass::While_Moving(bool). It scores 69.94, shape 97.19 (w/wm_best_69.94.cpp with HDR=Scout590/hdr), and the frame matches at 0xE4. Left: the -1 constant web in edi, then frame slot order.
- Start_Of_Move 0x6785C0 (8,373 B, ends `ret 0xc`) is TibSun drive.cpp 1402-2040. Not drafted.
- DriveLocomotionClass has the same While_Moving code at 0x4A1000, unbounded in every pass. Owner item when the Ship row lands.
- Header overlay (Scout590/hdr/shared/): ship_locomotion.hpp declares While_Moving/Start_Of_Move. foot.hpp: UnitTypeClass +0xBA4 `bool Passive` and UnitClass +0x5B9 `bool unknown_5b9`; both replace char padding (owner: accepted as proposed when a row lands).

## Scout591 (2026-11-03, closed; 4,915 B landed: Net_Join_Dialog 0x5BD070 with the Start_Joined_Game / 0x5C3B70 rename)
- Get_Join_Responses 0x5C08A0 (6,798 B): not drafted (seed Scout591/w/s5c08a0, TibSun netdlg2.cpp 2411-3304). Net_Join_Dialog declares it locally as __fastcall by @ref; reconcile when it lands. Scout593 holds it.
- Lobby refresh 0x5BBDD0: 82.76, unchanged; Get_Item had no effect.
- Net_Join_Dialog_005bd070.cpp has file-local @ref declarations to move to shared headers when their rows land: Host_Dialog_Proc 0x5BEFE0, Seat_First_Player 0x5C8CD0, 0x5EAC30, Version 0x712B50, session +0x63C, 0xA3F808/0xA3F818.

## Scout592 (2026-11-03, closed; 0 B; ShipLocomotionClass PARKED after two zero-byte lanes; resume in build/class-work/Scout592/NOTES.md)
- Draw_Matrix 0x676010 (1,189 B): 97.08, shape 100, call sequence exact (w/dm_best_97.08.cpp with EXTRA 0x675A60/0x675B50 rewrites). Ten frame-slot lines are left. The original has a per-branch tilt and temp, which needs about 170 more root IL units. The 0x675A60/0x675B50 rewrites (TibSun shape, no blend/ramp Matrix3D locals, CDTimer Value bound to 0x4A4D20) would land in the same plan, and every Ship row that inlines them would need rescoring.
- Start_Of_Move 0x6785C0 (8,373 B): first draft 57.48, shape 93.74 (w/som_best_57.48.cpp, HDR=hdr). The TPoint3D ctor 0x41B630 and Length 0x41B780 are out of line at early sites and inline at later ones (budget). Use RA2_COORD_TPOINT3D + RA2_COORD_LENGTH for the unit. The original merges 12 `return false` and 2 `return true` epilogues.
- Process 0x6765B0: 77.65 (more /Ob2 sites after Set_Slope in the original). While_Moving 0x676F60: 69.94.

## Scout593 (2026-11-03, closed; 6,798 B landed: Get_Join_Responses 0x5C08A0, __fastcall confirmed)
- Lobby refresh 0x5BBDD0: 82.76, unchanged after about 20 variants (import wrappers, MAKELONG, alias convention probes, orders). The residue is a one-step scratch rotation at the 0x4A8 column sends, then ebp/edi in the LobbyNameSet cleanup. Untried: the `game_index == 0` else-branch first, a helper for the 0x4A8 sends, the cell/LobbyNameSet layout.

## Scout594 (2026-11-03, closed; 0 B; resume in build/class-work/Scout594/NOTES.md)
- Dropship_Screen 0x4A6B90 (pass 7: one function, 10,797 B, 0x4A6B90..0x4A95BC plus 3 NOP; the old 0x4A9450 row is a fragment of it). It is TibSun dropship.cpp 281-1070. Draft 80.86, shape 99.44, 2962/2967 instructions, frame 0x660 exact (w/ds_best_80.86.cpp, no overlay; the caller's name Unknown_004A6B90 is kept). About 2 h of its 4 h box is left.
- Left: frame slot order (about 270 offset lines; IL-level weights, the slot table is in NOTES); `input` in edi where the original has esi; the out-of-line Surface ctor 0x49ED90 at the old_surface site (budget); register choices in the cross-dissolve and green-shape loops.
- Every other row of population-2427 is accepted.

## Scout595 (2026-11-03, closed; 0 B; resume in build/class-work/Scout595/NOTES.md)
- The brief was stale: 0x5C71F0, 0x5C7570, 0x5CA6C0 and 0x5C67C0 landed in Netshare390 r1 (7f2661471). netdlg2 is now population-3876.
- Open netshare gaps: 0x5C2DA0 (384 B), 0x5C3FF0, 0x5C5FF0, 0x5C69E0, 0x5C7EF0, 0x5CAE00 (450 B), 0x5CB170 (400 B), 0x5CBF20, 0x5CCA30 (1,297 B). Open netdlg2 gaps: 0x5BBDD0, 0x5BC940 (640 B), 0x5BCCF0 (416 B), 0x5BEFE0, 0x5C01D0 (1,006 B, 98.94). The pass-7 functions.jsonl holds only its 97 re-bounded rows, so find gaps from the catalog.
- Host_Dialog_Proc 0x5BEFE0 (2,507 B): 95.68 (w/best_5befe0_95.68.cpp with EXTRA 5bbd20=w/ssn.cpp). Send_Slot_Names 0x5BBD20, rewritten to copy from unknown_session_a3d298.Handle, is exact on its own and fixes 0x5BEFE0's AICount store; land both in the same plan. Only the WM_NCHITTEST tool tip is left: the order of the x/y subtractions decides the message/lparam ebx/edi assignment.
- Save_List_Selection 0x5C5FF0: 94.38. The inlined Grow's bucket-pointer temporary shares i's slot and pushes it to the bottom of the frame.
- 0x5C7EF0: 75.82 as __fastcall (the member form scores 73.37); it uses unknown_firewall_a71b18. Receive_Game_Options 0x5C3FF0: 64.86 (the if/else-if chain compiles identically because every section returns). 0x5BBDD0: 82.76.

## Scout597 (2026-11-03, closed; 1,006 B landed: Send_Join_Queries 0x5C01D0 via the session Handle/Games members)
- OWNER DECISION: the plan took the three one-byte atexit thunk rows 0x5C05C0/0x5C05D0/0x5C05E0 from pop-67 (as Iso418 did with 0x52C220). An @ref binding is refused because the function-local CDTimerClass statics emit the thunks in the unit.
- Build_Game_Options 0x5BC940: 89.37 (w/e1.cpp). 0x5BCCF0: 88.44. 0x5C2DA0 (TibSun _DrawMessage): 79.41. Host_Dialog_Proc 0x5BEFE0: 95.68 (a global message/lparam ebx/edi priority swap). 0x5CCA30: 73.63. 0x5CAE00: 46.15. 0x5CB170: not attempted.
- 2026-11-03 04:45Z reassignments: codex2 parks House.CPP (no landing since r2829 at 00:10Z) and takes ShipLocomotionClass. codex3 gets the Dropship unit (Mac drafts in coordination owner-reference/2026-11-03-*). OWNER DECISION on codex3 r277: take the 0x61ECC0 _$E41 seed row from pop-135 into the plan, as with the Scout597 thunks.

## Scout596 (2026-11-03, closed; 3,264 B landed: Skirmish_Command 0x6829F0; resume in build/class-work/Scout596/NOTES.md, CANDIDATES.md)
- The landed extent is the 3,255 B pass-7 body plus 9 bytes of 0x90 fill that VC6 keeps inside the function's own section after its switch tables.
- dllimport check: every hand-declared USER32/KERNEL32/WINMM/GDI32 import is already dllimport. The plain WSOCK32/IMM32/VERSION prototypes match the original's thunks.
- Unchanged: Radar 0x634670 97.35 (all 256 Get_Item subsets tried), Diplomacy 0x6340F0 80.56, Main_Options_Proc 0x542590 85.62, Video_Mode_Proc 0x543CF0 73.96. Unlock_Media 0x46F750: 89.92 (the two failure tails are laid out in the other order). Read_Scenario_Descriptions 0x670C50: 94.54 (a constant fold).

## Scout598 (2026-11-03, closed; 4,734 B landed: DSurface slots 13/19 and XSurface::Fill_Circle from TibSun dsurface.cpp/xsurface.cpp)
- TibSun's dsurface.cpp/xsurface.cpp are the RA2 shapes (TibSun DepthBuffer = RA2 ABufferPtr 0x839C6C, AlphaBuffer = ZBufferPtr 0x8315B4; rename table in Scout598/TRIAGE.md). All remaining DSurface members are compiler output. XSurface::Fill_Rect 0x7743C0 stays inline asm.
- Slot 14 0x4ABBA0 Draw_Depth_Glow_Line: 87.57 (needs an R spec for the TibSun signature, plus the h3 overlay). Slot 15 0x4AC650: 16.23 (frame 0xD4 vs 0xC4). Trail line 0x4AE9C0: 66.04. Plot_Line 0x773F00: 99.44 (exhausted). Draw_Ellipse 0x7746C0: 22.71. Scout600 continues the unit.

## Scout599 (2026-11-03, closed; 3,689 B landed: BuildingLight ctor 0x432FC0, IPXGlobalConn slot 17 0x524870, TechnoTypeClass::Load 0x6DE260)
- Resume list: Scout599/LIST.md. Scout601 continues it. Anim Next_Flaming_Guy_Coord 0x4237B0: 96.95. Foot Can_Reach 0x4C8730: 98.31 (TibSun bitfield bridge tests, header change untried). IPXGlobalConn Receive_Packet 0x5243D0: 80.65 (deferred pushes). BuildingLight AI 0x433970: 78.68. Overlay Mark 0x5DA970: 80.07.

## Scout600 (2026-11-03, closed; 2,754 B landed: DSurface slot 16 0x4ADE00, plus the slot 14 Draw_Depth_Glow_Line rename)
- DSurface is now population-3881 (pop-2657 is empty). Slot 14 0x4ABBA0: 99.60 (w/s14_best_99.60.cpp, HDR=h3). Three instructions are left at the top of the dy loop. Trail line 0x4AE9C0: 67.30. Slot 15 0x4AC650: 16.11 (frame 0xD4 vs 0xC4). Scout602 continues.
- OWNER DECISION: a shared src/shared/always.hpp with TibSun's min/max templates is accepted; it arrives with the first round that needs it.

## Scout601 (2026-11-03, closed; 0 B; resume in build/class-work/Scout601/NOTES.md)
- BuildingLight Draw_It slot 67 0x433380: 66.29 (w/e1.cpp, overlay regenerated by Scout601/ov.py into hbl/shared: TibSun Length/Distance_To/Distance under RA2_COORD_LENGTH_INLINE, techno.hpp +0x5B7). 0x434610 written as TibSun Sweep_Stage is exact in the joined unit. 6-7 extra root inline sites after the third distance give the original's call sequence (77.01); their natural source is unknown (a separate TibSun Coord type is the leading candidate).
- BuildingLight AI 0x433970: 78.88 (@ref for the -0.5 constant at 0x79C9B0). ObjectClass slot 73 Get_Render_Rect 0x5D31C0: 45.42. Next_Flaming_Guy_Coord 0x4237B0 96.95 and IPXGlobalConn Receive_Packet 0x5243D0 80.65: unchanged.
- Not attempted: Overlay Mark 0x5DA970, IPXManager Service 0x525F60, Hover Process 0x4FBFC0, Anim AI 0x421710 / draw 0x420E50 / Flaming_Guy_AI 0x423120.

## Scout602 r1 / Scout603 (2026-11-03; landed DSurface slot 14 0x4ABBA0 2,735 B with shared always.hpp; AnimClass Flaming_Guy_AI 0x423120 1,676 B and Draw_It 0x420E50 1,711 B from TibSun anim.cpp)
- Flaming_Guy_AI binds a body-less TibSun member `UnknownFacingDir &Direction(CoordStruct const &, CoordStruct const &)` to 0x423EF0 (facing.hpp overlay). The original calls it out of line there, and the /Ob2 budget never refuses the accepted ctor at that site.
- AnimClass::AI 0x421710: 85.74, shape 99.41 (Scout603 w/ai_best_85.74.cpp, HDR=h3); only register allocation is left. Scout604 holds Hover Process, IPXManager Service, Overlay Mark and Anim AI.

## Scout604 (2026-11-03, closed; 0 B; resume in build/class-work/Scout604/NOTES.md)
- HoverLocomotionClass::Process 0x4FBFC0 (2,229 B): 62.05 natural, 66.43 with probes. TibSun hover.cpp shape plus the RA2 additions. Process returns COM boolean (`mov al,7` for MOVE_NO); the overlay changes every locomotor's Process to unsigned char (OWNER: accepted when a Process lands). Start 0x4FED20 is exact only in the TibSun `bool arrived = ...` form.
- Recurring pattern: the original calls As_Cell 0x413770 / Cell::operator== 0x4FEF20 (Hover) and the coord helpers (BuildingLight Draw_It 0x433380, Scout601) out of line where ours inlines them. Both need about 5-8 more free root inline sites than our source has. The leading hypothesis is a TibSun-style Coord type separate from CoordStruct, converted at call sites (it would also explain Hover's X/Y-only copy). Scout605 tests it.
- AnimClass::AI 0x421710: 85.74, unchanged. Overlay Mark 0x5DA970: 81.69 at HEAD (Scout521 q101). IPXManager Service 0x525F60: seeded only (about 15 debug strings need @refs).
- Scout602 (closed, r1 landed as 92d228ac4): Draw_Trail_Line 0x4AE9C0 is at 89.22 (w/tl_best_89.22.cpp, overlay h5). The TibSun operator- clip form and `int zwidth = ABufferPtr->Width;` got it there. Only the second clip block's frame slots and the dz loop slots are left. Slot 15 0x4AC650: 28.79. New tools: mut.py/mut2.py/hc.sh (adjacent-statement swap hill-climb; check each pick against the original). Owner todo: main_loop.hpp should include always.hpp and drop its own `min`.

## Scout605 (2026-11-03, study lane, 0 B; evidence and model in build/class-work/Scout605/NOTES.md)
- Coord-type hypothesis: PARTLY SUPPORTED. TibSun has `Coord : TPoint3D<int>` for the game and `CoordStruct` only for COM/ILocomotion. RTTI shows VectorClass<TPoint3D<int>> in RA2. TibSun's own conversion bodies are charged (68/74 IL units), and no out-of-line 12-byte conversion exists in the binary. Base-copy conversions measure as free, so only free crossings fit.
- Model (guarded overlays h2/hT2): BuildingLight Draw_It gets 5 of its 6 missing sites (56.26 natural; frame 0xA0 vs 0xC4). Hover Process gets the out-of-line As_Cell/Cell== pattern (63.06). Neither is exact. Do not land the headers: RA2_TP3_TIBSUN drops the free CoordStruct ==/!= every unit uses.
- Should affect: Particle 0x609540 (Coord(int,int,int) 0x434820 over TPoint3D 0x41B630), Ship While_Moving/Start_Of_Move (codex2), BuildingLight AI 0x433970.

## Scout607 (2026-11-03, closed; 0 B; resume in build/class-work/Scout607/NOTES.md)
- BuildingClass Read_INI 0x44AB80 (1,649 B, pass 7): 99.79 (w/ri_best_99.79.cpp with EXTRA 44d3e0=w/to1.cpp 44d600=w/po2.cpp 43bce0=w/tf2b.cpp). The extras are TibSun-shape rewrites of accepted rows, exact in the joined unit: 0x44D3E0 is TibSun Turn_On, 0x44D600 is Power_On, 0x44FA40 is Adjust_House_Power, 0x43BCE0 is Set_Turret_Frame. Left: one SIB operand order in the inlined anim loop ([ecx+edi+0xd14] vs ours [edi+ecx+0xd14]).
- Slot 126 Do_MISSION_ATTACK 0x446920 (2,336 B, 11-entry jump table at 0x447214): 79.45 (frame 0x48 vs 0x58). 0x44B770 delayed fire: 60.27 (naming `int delay` in Create_Laser 0x446820 keeps it out of line).
- Slot 142 Mission_Missile 0x448400 (3,036 B, bound verified) and slot 53 Unlimbo 0x43D3A0 (3,777 B): not drafted. 0x43DC50 (1,393 B) is a bogus tail of Unlimbo.

## Scout606 (2026-11-03, closed; 0 B; DSurface trail line PARKED; resume in build/class-work/Scout606/NOTES.md)
- Draw_Trail_Line 0x4AE9C0: 89.22 (fragile; any extra live local flips it to 81). The block-2 slot fix (w/b1.cpp) swaps the green/blue slots and the Build_Hicolor_Pixel argument order (79-82). w/b8.cpp scores 87.61. The original must hold both states at once, so another source difference is left, most likely in the dz loop. feat.py counts mismatches per region. LineTrail::Draw 0x5395C0 still waits on it; LineTrail ctor/AI are already accepted.
- Slot 15 0x4AC650: 28.79 (frame 0xD4 vs 0xC4: 16 extra bytes).

## Scout608 (2026-11-03, closed; 1,649 B landed: BuildingClass::Read_INI 0x44AB80; BuildingClass is now population-3892)
- Unlimbo slot 53 0x43D3A0 (3,777 B): 88.71, shape 98.1 (w/ul5.cpp, EXTRA from E2.txt). It needs exact rewrites of 0x452BE0 Should_Fog (member TPoint2D<short>::operator+) and 0x442060 slot 52 (drop the file-local RA2_CELLSTRUCT_PLUS operator+) in the same plan. Left: Should_Fog's operator+ goes out of line in the original (about 60-70 free sites short); Sell_Wall's tail merge direction; particle-system argument order.
- Mission_Missile 0x448400: seeded only (w/seedmm). Mission_Attack 0x446920: 79.45. Delayed_Fire 0x44B770: 60.27.

## Scout609 (2026-11-03, closed; 25 B landed: Surface(int,int) 0x49ED90; triage in build/class-work/Scout609/TRIAGE.md)
- XSurface/BSurface member residue is only Plot_Line 99.44, Fill_Rect (inline asm) and Draw_Ellipse 22.71. The rest of the classes.md count is other units' functions that build a BSurface inline.
- RadarClass Compute_Background 0x630B70 (1,746 B, TibSun radar.cpp): 99.29 (w/rb_best_99.29.cpp). Left: `lea ebp,[eax+1]` vs ours `inc eax; mov ebp,eax` at surf_bottom.
- Read_PCX_File 0x60D110: the true body is 1,635 B (ends `ret 8` at 0x60D770; the inventory row says 360 B). 89.68 (TibSun pcx.cpp).
- SpotLightClass::One_Time 0x5DD760 (983 B): 37.01, shape 90.75. It needs a spot_light.hpp overlay and the exact Clear_All 0x5DDB40 rewrite w/ct1.cpp in the same plan.

## Scout610 (2026-11-03, closed; 825 B: Update_Laser_Fence_Connections 0x44DC40 landed, Docking_Coord 0x4440E0 landing; BuildingClass is now population-3894)
- OWNER DECISION: Docking_Coord keeps its file-local `operator+(CoordStruct const &, TPoint3D<int> const &)`, because DockingOffsets are TPoint3D<int>. It is a hypothesis helper; move it to coord.hpp when a second unit needs it.
- Mission_Missile 0x448400: 84.70 (w/mm8a.cpp, file-local Velocity class from TibSun velocity.h). It needs a `case 4:` to keep the 5-entry table; the dead-block form used now is not natural. Parked at its time box. Connect_Laser_Fence 0x44DFC0: 66.67. Barrel_Pitch 0x43B7E0: 72.32 (frame 0x3C vs 0x44). 0x4444B0: 34.78.

## Scout611 (2026-11-03, closed; 0 B; all three PARKED after two lanes each; resume in build/class-work/Scout611/NOTES.md)
- Radar Compute_Background 0x630B70: 99.29 (about 100 variants). Ours puts the min argument in ftol's eax (`inc eax`); the original merges it into ebp (`lea ebp,[eax+1]`). The lever is probably a use count or an earlier variable's lifetime.
- Read_PCX_File 0x60D110: 89.68. In branch 3 the original keeps width*height in edi and reloads file into esi at each loop top.
- SpotLight One_Time 0x5DD760: 37.01. The original never keeps 1 in a register for the whole function; the cause lies before the constant.

## Scout612 (2026-11-03, closed; 0 B; InfantryClass population-3236; resume in build/class-work/Scout612/LIST.md, NOTES.md)
- Five rows (about 10.6 KB) left, all at plateaus; codex3's drafts already follow TibSun (on the Windows mount codex3/infantryclass/<row>/). Per_Cell_Process 0x500AA0 (4,617 B): 93.45 (w/pd3.cpp); the capture test is left (find a building use the original has). Scatter 0x504120 (1,563 B; the inventory's 544 B is wrong): 91.44. Assign_Destination 0x501CE0: 84.93. JumpJet_To_Walk 0x508AB0: 69.52 (comip model). Tunnel_AI 0x5025C0: 56.50 (Coord-type model).
- Cross-cutting blockers now: the comip / COM-pointer model (JumpJet_To_Walk, Assign_Destination, SuperClass::Place, ComPtr297/299) and the Coord-type model (Scout605). Scout614 studies comip.

## Scout613 (2026-11-03, closed; 0 B; TechnoClass population-3893; resume in build/class-work/Scout613/LIST.md, NOTES.md)
- Five rows left: Draw_Pre_Render slot 65 0x6C3B30 82.90 (/Ob2: about 30 root IL units short, 0x41B630 call pattern 4/4/4/4/3 vs 4/4/4/3/3). Take_Damage slot 86 0x6CDC40 88.72 (w/td5.cpp, natural control flow, byte-identical to codex3's best; two `result` reloads and two late register choices left). AI slot 23 0x6C74C0 (codex3 66.05; frame 0x68 vs 0x44, try TibSun's named locals). Draw_Post_Render slot 66 0x6C2C40 (36.14). NoInit ctor 0x6C1F10 (409 B, not attempted). codex3's drafts: /Volumes/mike-gaming/ra2/w/codex3/build/class-work/codex3/techno-*/.

## Scout614 (2026-11-03, study lane; 0 B; VC6_MATCHING_NOTES "What counts as an /Ob2 site")
- Under the ComPtr299 comip model, Aircraft 0x416420 is exact via the position accessor (w/a1.cpp, HDR=build/class-work/ComPtr299/model). Comip regressions left: FootClass::Load 0x4C9D10 and Is_JumpJet 0x508D00 (true body 194 B, 78.57). Once both are exact the model can land and unblock JumpJet_To_Walk, Assign_Destination and SuperClass::Place. Scout616 holds it.
- Hover Process k1/k2/k3 (accessor and Contact wrapper candidates) are unscored; the k1 compile hung while the disk was full.
- 2026-11-03 ~05:00Z: the Mac main drive filled and wedged Wine; the host was rebooted. r99 was re-landed from a clean tree after a stale runner lock was cleared. The monitor now alerts below 30 GiB free.

## Scout615 (2026-11-03, closed; 3,526 B landed: TechnoClass::AI 0x6C74C0 from TibSun techno.cpp)
- TechnoClass::AI needed: techno.hpp unknown_376 as unsigned char; FlasherClass::Process 0x4BBF00 declared and bound; @refs for every vtable slot of a local DynamicVectorClass<ParticleSystemTypeClass const *> and its base (otherwise "Unsupported allocatable data section .rdata"); a file-local Is_Foot helper at two of the three sites.
- NoInit ctor 0x6C1F10: 67.89 (w/ni2.cpp). The original calls the three VectorClass base ctors out of line; about 3-4 natural sites after the DVC members are missing. Draw_Post_Render 0x6C2C40: not attempted (codex3 36.14).

## Scout616 (2026-11-03, closed; 0 B; comip model PARKED after three zero-byte lanes; resume in build/class-work/Scout616/NOTES.md)
- Model v1 rebased on HEAD (model/shared: com_ptr.hpp with the core renamed Query_From, the accepted 0x6591C0 name; locomotion.hpp checked operator->; UnknownFlyPtr a typedef; overlays in unit/). com_ptr.hpp now reaches 53 populations; 47 are object-identical under the model.
- Six still differ: FootClass::Load 0x4C9D10 85.41 (3 sites), Is_JumpJet 0x508D00 78.57 (1-3), UnitClass Per_Cell_Process 0x6FE610 85.65 (exactly 2 after the persist ctor), BuildingClass slot 141 0x447260 81.63 (budget already lower before the ctor), Fly Process_Landing 0x4BDFB0 64.78 (needs more budget), Print_CRCs 0x62A360 (one load; type-count sensitivity).
- When the model lands, 0x454BF0 and 0x454C70 (out-of-line Query_From) become new rows. Resume order: Per_Cell_Process, 0x508D00, Foot Load, Building slot 141, Fly; then popcmp.sh and check_plans over the 13 changed populations.

## Scout617 (2026-11-03, closed; 0 B; UnitClass population-3202; resume in build/class-work/Scout617/LIST.md, NOTES.md)
- Read_INI 0x706AE0 (1,147 B): 99.72 (w/ri5.cpp). Its local DVC<int> is ctor plus an inlined TibSun Clear(); TibSun's `CoordStruct coord;` site has to go to keep the VectorClass ctor 0x46D020 out of line. One instruction is left: the unit->Type load comes before `fild strength`.
- Draw_It slot 67 0x700E70: 87.96 (frame 0x48 vs 0x40). What_Action slot 28 0x703BD0: 63.42. Desired_Load_Dir 0x704730: 77.48. Plan_Route 0x707F60 (6,185 B): 87.44 with a small hp/shared overlay. Not attempted: Mission_Harvest 0x7025A0 (80.08), Draw_Shape 0x7005B0, Mission_Unload 0x701580, Can_Enter_Cell 0x703040, Draw_Voxel 0x6FF690, Tunnel_AI 0x6FAA30. Assign_Destination 0x7053F0 needs the comip model.

## Scout618 (2026-11-03, closed; 907 B landed: DisplayClass Active_Click 0x49E870, Passes_Shroud_Check 0x499390; population-3612)
- Passes_Proximity_Check 0x4991D0: 69.14 (a loop register tie). Mouse_Left_Release 0x49BB20: 79.53. Not started: Set_Cursor_Pos 0x4994D0, Calculated_Cell 0x49A700, Mouse_Left_Up 0x49B0F0, Read_INI 0x49CFD0. 0x49DC80 is a bogus row inside 0x49DB60. Scout620 continues.

## Scout619 (2026-11-03, closed; 0 B; UnitClass; resume in build/class-work/Scout619/NOTES.md)
- Read_INI 0x706AE0: parked at 99.72 (every health-local form gives the same fild/fimul order; Class_Of and Techno_Type_Class are virtual in RA2). Draw_It 0x700E70: parked at 87.96 (frame map confirms the radians-slot reuse). Plan_Route 0x707F60: 88.17 (w/pd.cpp, overlay hq/shared; the parameter is the reassigned destination). Mission_Harvest needs the comip model.
- 2026-11-03 ~13:00Z: Wine compiles hung again (CL.EXE idle in state S; disk fine). A plain `wineserver -k` does not reach them: the project uses its own prefixes (private/tools/wine-prefix, -interactive, -w3; set in private/original-target.*.json). The fix is `WINEPREFIX=<prefix> wineserver -k` for each. Lanes cannot kill processes (auto-mode denies it), so the user runs it.

## Scout621 (2026-11-03, closed; 0 B; UnitClass PARKED after three zero-byte lanes; resume in build/class-work/Scout621/NOTES.md)
- Plan_Route 0x707F60: 88.26 (w/pj.cpp, overlay hq). w/pk.cpp reuses `last` (as TibSun reuses tospot) and gets all 30 Unknown_005502E0 result slots right (loose 97.11, main 85.97); left is which duplicated legs.Add tails VC6 merges.
- Draw_Shape slot 311 0x7005B0 (2,236 B): 89.36 (w/sg.cpp; one-expression Rotate_Z fixes the 0x118 frame; w/sl.cpp 89.29 uses the 0x79D090 extern). Six small differences left. Mission_Unload slot 137 0x701580: 79.88 (overlay ov1). Can_Enter_Cell 0x703040: not started.
- Wine note: a 180 s diff_candidate timeout can be a slow compile, not a hang (one took 155 s while the host was loaded).

## Scout620 (2026-11-03, closed; 438 B landed: Passes_Proximity_Check 0x4991D0; DisplayClass is now population-3901)
- Set_Cursor_Pos 0x4994D0: 72.04 (needs a non-virtual RadarClass `Cell unknown_slot51(Point2D const &)` in map_view.hpp, overlay hdr/shared). Calculated_Cell 0x49A700: 80.23 (needs an R spec: arg5 becomes bool in display.hpp and map_view.hpp, plus RA2_POINT_LENGTH for the unit). Read_INI 0x49CFD0 (2,358 B): not attempted (about 40 callees, Straw/Pipe COMDAT takeovers, slot 32 rename).

## Host limits (2026-11-03, after two reboots)
- 05:12 and 08:52 local: the drive filled, then memory ran out (three overlapping full builds on the 16 GiB Mac).
- One full build at a time: private/tools/fullbuild_lock.sh, taken by runq.sh around every landing and by the lane wrapper build/owner-watch/fullbuild.sh. The lock is pid-checked and cleared when its holder is gone.
- Lanes score one compile at a time and stop under 20 GiB free disk or over 1.5 GB swap (LANE_BRIEF "Host limits"). Wine reset: private/tools/wine_reset.sh. The monitor heartbeat is in build/owner-watch/last.txt.
- Windows workers never block their goals (WORKER.md 5a, assignments/fallback.md).

## Scout622 / Scout623 (2026-11-03; landed ObjectClass Get_Render_Rect 0x5D31C0 796 B and the Calculated_Cell bool rename)
- Get_Render_Rect gets the two /Ob2 sites the original has after the first Get_Frame_Rect: a file-local Object_Is_Building at the bib test, and a `Point2D position(x, y)` the Rect is built from. 0x5D3060 defines RA2_DRAW_SHAPE_OPERATIONS.
- Aircraft Fire_At 0x415790: 95.79 with no probes. A TibSun `Coord(int,int,int=0)` wrapper on each shroud-probe offset (file-local OffsetCoord) supplies the sites. Frame 0x64 vs 0x6c is left. Scout625 continues.
- DisplayClass Calculated_Cell 0x49A700 81.06 and Set_Cursor_Pos 0x4994D0 78.48: parked. Read_INI 0x49CFD0: Scout625.
- Fallback queue item 1 (DisplayClass mouse rows) is still open. Get_Pitch 0x41B6E0 97.14, Techno slot 65 83.54 and Foot Can_Reach 98.31: one attempt each, parked.

## Scout624 (2026-11-03, closed; 0 B; Sidebar.CPP population-3302; resume in build/class-work/Scout624/NOTES.md, LIST.md)
- Add 0x67C530 (788 B) and the emptied-tab handler 0x67CA50 (884 B) are one /Ob2 puzzle. With probes both are exact in-unit (recipe in NOTES: ca50_5's branch order, exactly two free sites in Select_Tab between F730 and Activate_Tab, 0x6820F0 over 40 IL, C850 comparing a free inline that computes Unknown_006820A0()*2). AI 0x67DC90 (1,315 B) and Recalc 0x6802D0 (1,732 B) hang on the same tree, about 4.7 KB in all. No natural source found yet. Next: measure real IL sizes (InlineLab518 x/meas.py, x/model.py).
- StripClass::Draw_It 0x67F800: 90.46. SelectClass::Action 0x6809F0: 66.98 (call sequence identical). Slots 54 0x67E210 and 34 0x6819A0 were skipped (listed for codex3 on BOARD).

## Scout625 (2026-11-03, closed; 2,358 B landed: DisplayClass Read_INI 0x49CFD0)
- OWNER DECISION (reversible): Read_INI's declarations in display.hpp and map_view.hpp sit behind RA2_DISPLAY_READ_INI, which only header statics 0x498760 define, because any new declaration there moves one load in Print_CRCs 0x62A360. This is the same pattern as PCX_CACHE_DECLARE_LOADS. Scout627 is studying how to harden Print_CRCs, Pick_Lobby and Refresh_Wonline_Players so the guards can go.
- Fire_At 0x415790: 99.81 (w/n1.cpp, overlay hB with the TibSun BulletVelocity copy and 3-double ctors; the 8 dead bytes are the unused Z of a 24-byte temporary). One instruction is left: the ROT1 Set_Yaw radian low-dword load order. It needs the w/s1.cpp re-landing of 0x4185B0.

## Scout626 (2026-11-03, closed; 0 B; Sidebar /Ob2 puzzle PARKED after two zero-byte lanes; resume in build/class-work/Scout626/NOTES.md)
- Natural pieces found: C850 without braces (w/c8w_nb.cpp, 168 -> 162 IL, byte-exact) and CA50 searching the strips itself (w/ca50_h2.cpp, removes the 70-unit 0x681980 site). The original's Recalc shows C850 calls 0x6820F0, which must be 42-46 IL units (`return Unknown_006820A0() * 2` in a natural form).
- With probes, CA50 and Add are both exact (`CA=ca50_h2 ./g.sh ps2x c8w_nb f0n/dg2`). Still open: two free sites (or one plus a larger Deactivate) in Select_Tab between F730 and Activate_Tab, and a natural 42-46 unit F0. IL sizes are in the NOTES table (cap about 175). sim.py predicts every compile tried.

## Scout628 (2026-11-03, closed; 461 B landed: Tactical Get_Selectable_Object 0x6AA990)
- Tactical Pixel_To_Cell 0x6A6BD0: 42.06. Our 0x6A27A0 is a free callee (40 IL units or less) that the original calls out of line twice, so the original 27A0 is larger or not an /Ob2 site. Next: measure with Scout626 mu.py. Draw_Wall_Placement 0x6A6290: 78.49 (0x6A2740 is a Point2D-by-value ctor; it needs Point2D::operator-= 0x6AC850 in the plan). Draw_Fence_Placement 0x6A5D70: 48.79.
- BulletClass Shrapnel 0x462C50 needs a merged BulletVelocity API at HEAD (10 accepted users); Scout629 is building it.

## Scout627 (2026-11-03, study; landed Pick_Lobby hardening 9c4945b18, 0 B)
- The PCX_CACHE_DECLARE_LOADS guard now protects Print_CRCs, not 0x73FEE0. Removing it breaks Print_CRCs at +0x9A9, and 12 natural re-rolls failed. RA2_ABSTRACT_FLAGS_UNNAMED is no longer defined anywhere; the `#else` branch in abstract_class.hpp can go.
- Accepted UnknownPathEstimator 0x428370 scores 99.06 in diff_candidate. Generate_Rural/Urban_Buildings 0x589AC0/0x587CF0 are no longer accepted rows (check).
- 2026-11-03: Time Machine local snapshots keep deleted build output on disk, so freed space doesn't return. Ask the user to thin snapshots and exclude build/ (and optionally private/).

## Scout629 / Scout631 (2026-11-03; landed the shared TibSun BulletVelocity model a4fea42dc, 0 B; Shrapnel and Fire_At PARKED)
- OWNER DECISION: bullet.hpp uses the TibSun velocity names (Set_Yaw, Set_Pitch, Set_Speed, Speed, Horizontal_Speed, Nonzero_Check, Get_Pitch). 0x41B6E0 stays unaccepted (the out-of-line copy of the inline Get_Pitch member). Some bullet.hpp variants flip Print_CRCs; probe before changing it.
- Shrapnel 0x462C50: 88.69 (Scout631 w/shrapnel_best_88.69.cpp). The original shares one slot for the first loop's Cell temporary and Create_Bullet's inlined `bullet` spill; ours keeps two (frame 0xB0 vs 0xA8). The FP term orders follow VC6's sort, not the source. Fire_At 0x415790: 99.81 (the angle low-dword reload after fstp: a store/load aliasing order).
- 2026-11-03 17:00-17:30Z: codex1 r932 was refused on Print_CRCs (+0x639) after a4fea42dc; codex1 is redoing it with a guard. Two retries left 31 GB of build/original-target-* outputs (disk fell to 16 GiB). land.sh now prunes on failure too.

## Scout630 (2026-11-03, closed; Init_Map 0x57AE00 4,175 B landed, Build_Corner_Ramp_NW 0x574E50 1,426 B landing)
- Map generator: NE corner 0x574930 82.91 (calls line up), SE corner 0x5743F0 64.98 (the original inlines Set_Cell_Region_Index 0x56E970 in both Assign expansions; a smaller 0x56E970 breaks the accepted SW corner), Seed_Lake 0x57E100 82.45 (block layout). Not attempted: Place_Tile_Patch 0x586340, Generate_Rural_Roads 0x58A1B0, Grow_Water_Region 0x5820B0. Drafts in Scout630/keep/.
- 0x587CF0 Urban / 0x589AC0 Rural were retired by the user's 2026-10-31 decision as counter-fragile rows (period-64 declaration counter). Rural is byte-exact again in codex1's R592 sources; re-adding it needs the user's decision. Left retired.
- USER DECISION (2026-11-03, in chat): re-add Generate_Rural_Buildings 0x589AC0 even though it is counter-fragile ("I'm fine re-adding it"). Scout633 delivers it and adds it to the fragile probe list. Urban 0x587CF0 is an ordinary miss at 90.73.

## Scout632 (2026-11-03, closed; 0 B; TechnoClass population-3899; resume in build/class-work/Scout632/NOTES.md)
- New Coord model (overlay hA/shared/selection_coord.hpp): `class Coord : public CoordStruct` with `Coord(int,int,int)` and `Coord(CoordStruct const &)`, and 0x41B630 bound as `??0CoordStruct@@QAE@HHH@Z`. Evidence: the original's inlined brackets call CoordStruct::operator+ 0x69ECF0 and operator/ 0x6D9770 out of line. Draw_Double_Selection_Bracket 0x6C3950 stays exact under it. The fragile probe has not been run yet.
- Draw_Pre_Render slot 65 0x6C3B30: 95.68 with the Coord model (call pattern exact; one color/dim register tie left). Draw_Post_Render slot 66 0x6C2C40: 42.79 natural, 74.93 with two probe sites (needs the single bracket inline before it plus an emitted 0x6C3A90 row). NoInit ctor 0x6C1F10: 67.89, parked (needs charged IL between the StageClass base and the DVC members, not extra sites).

## Scout633 (2026-11-03, closed; landed Rural 0x589AC0 1,081 B and Seed_Lake 0x57E100 2,839 B)
- OWNER DECISION (reversible): Seed_Lake took over Map_Clamped_Gaussian 0x5798F0 from hand-written population-2543 with allow_split. None of the four rows left in 2543 uses it, and the full build passes.
- The shared fragile probe is now build/class-work/Scout633/fragile_probe.py, with 0x589AC0 added; LANE_BRIEF points to it.
- NE corner 0x574930: 99.26 (keep/ne_574930_9926.cpp; one X-sum operand order). Grow_Water_Region 0x5820B0: 67.01 (the original calls operator+ 0x42ADD0 and ??_GUnknownVeinHeap 0x58DB20 out of line; it needs 0x5798D0 taken from population-953). Not attempted: 0x58A1B0, 0x586340, SE 0x5743F0, Urban 0x587CF0.

## Scout634 (2026-11-03, closed; 0 B; Coord-model rows PARKED after Scout632/634)
- Verdict: Coord (`class Coord : public CoordStruct` with base-copy conversions) belongs in opt-in selection_coord.hpp (overlay Scout632 hA). Appending it to coord.hpp flips Print_CRCs (+0x638, +0x9A8) and Pick_Lobby (+0x2AA) through the declaration counter. coord.hpp's UnknownCoord434820 (20 users) is the same class with a member-wise conversion; merging them needs a full build.
- Draw_Pre_Render 0x6C3B30: 95.68 (w/u3.cpp with `CoordStruct const &lepton = ...; ::Coord dim = lepton;` is one natural late free site short; u3i 95.55). BuildingLight Draw_It 65.85 and Hover Process 62.05: the model gives no sites there (derived-to-base is not a site). Fire_At 99.81 with ::Coord replacing the file-local OffsetCoord.

## Scout636 (2026-11-03, closed; Wave Set_Laser_Pixel 0x721B00 240 B landing)
- Stale entries: Init_Theater 0x519E70 and 0x516E70 were accepted in NearMiss392 r1 (a9c348882), Terrain slot 63 0x6E4430 in Scout522 r3 (697365b19). Ignore their older miss lines.
- Allocate_Surfaces 0x519500: 71.67, parked. The DSurface ctor 0x4AA4A0's third parameter is really bool (compared as a byte), so don't build the int rename. Wave Load 0x7221D0: 79.67 (TibSun layout; about 3 natural sites short after the NoInit ctor). Brighten_Pixel's file-local min can't share a unit with always.hpp, so the Wave unit uses a guarded MIN macro.

## Scout635 (2026-11-03, closed; Set/Get_Cell_Data_Spread 0x5818E0/0x581910 81 B landing)
- Grow_Water_Region 0x5820B0: 81.86 natural (keep/grow_water_5820b0_8186.cpp, overlay keep/hW3). operator+ 0x42ADD0 is a nested site inside Adjacent_Cell, refused only when root sites follow the call. Exact call sequence with one probe after Adjacent_Cell (84.97). It needs 0x5798D0 from pop-953 (allow_split, as approved for 0x5798F0). TibSun mapgen.cpp:7216.
- NE corner 0x574930: 99.26 (the only exact form computes both sums twice: steering, not delivered). Urban 0x587CF0: 90.41, parked (`cells` reload position). Set/Get_Cell_Data_Region 0x581870/0x5818A0 are exact in TibSun form but already accepted seeds of hand-written pop-45 (0 bytes, would need allow_split).

## Scout637 (2026-11-03, closed; landed IsUnderBridge accessor rename and Preview_Cell_Color 0x4710D0 plus accessor 0x4788D0, 502 B; survey in build/class-work/Scout637/TARGETS.md)
- TARGETS.md: about 23 fresh rows over 400 B with TibSun counterparts. Scout639 works it.
- Cell rows must be scored in the whole unit (Scout637 join.py). Find_Object 0x471760 inlines at every depth-1 site; the original reaches it through the unit's inline wrappers (Cell_Building 0x4717B0, Cell_Terrain 0x4717E0), which put it at depth 2.
- Cell_Color 0x4712C0 (924 B): 60.93 (w/keep/). Theaters[].unknown_50/54 are TibSun's radar brightness tables.

## Scout638 (2026-11-03, closed; 0 B; map generator PARKED, three /Ob2 budget plateaus; resume in build/class-work/Scout638/NOTES.md)
- Grow_Water_Region 0x5820B0: 84.09 (keep/gw_m3_8409.cpp; member Get_Cell_Data helpers put operator+ and ??_G out of line; the frontier's nested Get_Cell_Data is still refused). Place_Tile_Patch 0x586340: 51.10 (overlay keep/hI, TibSun bool Insert). Generate_Rural_Roads 0x58A1B0: 50.51 (needs pop-2900's two Link ctors 0x58B140/0x58B160 via allow_split, OWNER: approved if a round goes exact; the event.hpp QueueClass ctor overlay needs a fragile probe).
- Next for this unit: measure the IL sizes of the shared helpers (UnknownVeinHeap Insert, Get_Cell_Data, the Link ctors) with Scout626 mu.py before drafting more shapes.

## Scout639 (2026-11-03, closed; DriveLocomotionClass::Process 0x4A05F0 1,483 B landing)
- The Drive unit now uses Ship's COM Move_To (RA2_SHIP_MOVE_TO_VALUE, RA2_SHIP_CELL_ACCESSORS). Drive Move_To 0x49FE30 takes COMCoordStruct and stays exact.
- MapClass Zone_Reset 0x54EBD0: 81.49, shape 99.18 (w/keep/zone_reset_8149.cpp). The real body is 1,646 B (pass 5's 737 B is truncated). It returns bestzone, so it needs an R spec `...QAEXXZ` -> `...QAEHXZ` first. Register and slot pairing are left.
- Drive Draw_Matrix 0x4A0050: 83.48 (Ship twin plateau). Fly Nearing_Target 0x4BE720: not drafted (IFlyControl held pointer, out-of-line query 0x4BFC20). 0x473F20 is RA2-only.
- Owner tooling item (2026-11-03): codex1 r945 (DynamicVectorClass<HSVClass> ctor 0x6051F0 typed-identity rename, 0 B) is blocked because apply_rename does not regenerate population-36's closed compiler-output policies (rows 0x59FFE0, 0x6051F0, 0x621FA0, 0x682580). Deferred. It only unblocks PaletteName::Load 0x603380 (88.45).

## Scout641 (2026-11-03, closed; Zone_Reset int-return rename landed e3675bec6)
- Zone_Reset 0x54EBD0: 84.41 (w/keep/zone_reset_8441.cpp, EXTRA 54fab0=fab0a.cpp, overlay hZR, RA2_MAP_ZONE_RESET; body_bytes 1646). Left: register and slot choices coupled to the block layout of the inlined 0x54FAB0 clamp.
- House 0x4F5D30 (wall planning around ProtectWithWall buildings): 93.18 fresh. About 90 IL units short at the 6th insert (0x4F6BE0 may be a BaseNodeClass(int, Cell const &) ctor). Hover 0x4FCBC0 is TibSun's While_Moving (3.7 KB): not drafted.
- OWNER DECISION: codex4 r106 retires the bogus one-byte row 0x75272B inside its complete atexit cleanup 0x752710. Bogus rows wholly inside an independently bounded body may be retired in the plan.

## Scout640 (2026-11-03, closed; 6,897 B landed: Place_Down 0x54AB70, Pick_Up 0x54AF70, Repair_High_Bridge_Span 0x54B560, Repair_Train_Bridge 0x552570)
- New shared headers: map_overlay.hpp (OverlayClass stand-in), map_cell.hpp +0x140 flags union and TibSun Get_Bridge_Deck_Cell, map_adjacent.hpp Facing_Add/Facing_Sub.
- Repair_Bridge 0x555A60: 63.60 (one tail merge; frame 0x54 vs 0x48). Damage_Train_Bridge 0x5539B0: codex2 66.45. Likely quick: Repair_Train_Bridge_Span 0x54BE80 (codex2 86.94, the train twin of 0x54B560) and 0x553570 (needs Get_Bridge_Deck_Cell, which now exists). Scout643 continues.

## Scout642 / Scout643 (2026-11-03; landed the BaseNodeClass ctor rename, House wall planner 0x4F5D30 1,399 B, Repair_Train_Bridge_Span 0x54BE80 2,328 B)
- OWNER DECISION (reversible): 0x4F6BE0 is `BaseNodeClass(int, Cell const &)`, declared only in the House unit (RA2_BASE_NODE_FULL_ARGUMENTS). TibSun's member operator> 0x42BF60 is declared outside its guard so the declaration counter keeps Print_CRCs exact (only offsets -2..0 around HEAD are good). Option: Make_Base_Nodes 0x4EF890 stays exact with the 2-arg ctor, so the hypothetical 4-arg ctor could be retired.
- House 0x4F2350: 68.39. AI takeover 0x4F4070: 70.90 (not a plain budget shortfall; look for an inline wrapper at the second 0x4F52F0 site). 0x4F03C0 Where_To_Place_Building: codex2 60.23.
- Bridge walk-loop rows: 0x553570 61.84, 0x555A60 63.60, 0x5539B0 66.07 share one residue (the original hoists only &AdjacentCell[step&7]). Scout645 is studying it. 0x553000 (codex2 78.63) not started.
- IL sizes measured (Scout642): Cell(int,int) 42, operator+ 66, body-assignment ctor 64, init-list ctor 54, Insert_After 200.

## Scout644 / Scout645 (2026-11-03; landed TechnoClass slot 174 0x6C1380 592 B and Destroy_Train_Bridge_Connections 0x553570 1,088 B)
- Techno slot 186 0x6CD340: 80.18. Tunnel depth 0x6CFB60: 49.84. DistributedFire 0x6D4400: not drafted (four DVC vtables). Scout646 continues them. Tactical 0x6AB360 and PlanMgr 0x617340 wait on the TacticalProjection and Rect-family /Ob2 models; don't assign them yet.
- Repair_Bridge 0x555A60: 99.75 (one Y-sum operand order). OWNER DECISION: the redundant `if (X >= n) { while (X >= n) ... }` guard is accepted. Destroy_Train_Bridge_Span 0x553000: signature to settle first (Map405 76.36). Damage_Train_Bridge 0x5539B0: 66.07. Scout647 continues them.

## Scout646 / Scout647 (2026-11-03; landed TechnoClass DistributedFire 0x6D4400 673 B; bridge rows below 0x556000 PARKED)
- Repair_Bridge 0x555A60: 99.75. Its Y sum is origin-first; every accepted hoisted-address loop is table-first, and the only other origin-first case is 0x55730D in Destroy_Low_Bridge2_Span 0x557090. Copy that shape when 0x557090 goes exact. Destroy_Train_Bridge_Span 0x553000: 78.79 (signature stays `(Cell const &, FacingType, Rect *)`). Damage_Train_Bridge 0x5539B0: 66.07.
- Scout647 w/scan_all.txt lists 73 original loops with a hoisted AdjacentCell address.
- 2026-11-03 ~01:00Z (Nov 4): Map.CPP 0x556000-0x56CEF0 moves from codex1 (now on FlyLocomotionClass) to the Mac lanes.

## Scout646 (2026-11-04, closed; TechnoClass DistributedFire 0x6D4400 673 B landed)
- Slot 186 0x6CD340: 80.18, parked after two lanes. Its overlay (w/h1: foot.hpp UnitTypeClass `bool IsSimpleDeployer` at +0xBAB, building_type_class.hpp `bool unknown_45ec40() const`) is probe-clean and accepted.
- Tunnel depth 0x6CFB60: 80.77 (w/x1.cpp; `Map[Adjacent_Cell(cell, facing)]` for all six sums plus named MapCoords copies before each sum). Left: the first step's X-into-position store order and one esi/edi swap.

## Scout649 (2026-11-03, closed; 0 B; InfantryClass PARKED)
- Scatter 0x504120: 94.14 (w/s1.cpp; one spot left, `mov eax,[0xA41130]; imul eax,edi` vs ours `imul edi,[mem]`; the accepted UnitClass twin 0x7072D0 gets the original form). Per_Cell_Process 0x500AA0: 93.45 unchanged after 227 compiled mutations; only side-effect-breaking reorders flip the allocation (w/t1.cpp 99.24, not landable).
- Correction: diff_candidate.py has no remote path; only full builds (check_plans --build, landings) compile remotely. Scoring stays in local Wine, one compile at a time.
- Date correction: entries above dated 2026-11-04 happened on 2026-11-03 around 22:00Z.

## Scout648 (2026-11-03, closed; Destroy_High_Bridge_Connections 0x558BD0 1,066 B landed; table in build/class-work/Scout648/LIST.md)
- Near misses: Destroy_Low_Bridge2_Span 0x557090 and twin 0x556520 99.54 (one end-walk X sum), Repair_Bridge 0x555A60 99.75, 0x566C30 98.96, Damage_Low_Bridge family (4 rows, 5,220 B) 98.73, Place_Wall 0x56A660 96.62.
- Finding: which operand of a 16-bit Cell sum loads first does not follow source order. Dead locals shift it with period 8 (position irrelevant); extern declarations before the function have no effect; a `(Cell)` cast counts as one symbol. Scout651 studies it.

## Scout650 (2026-11-03, closed; 0 B; resume in build/class-work/Scout650/NOTES.md, drafts w/keep/)
- Overlay Mark 0x5DA970 (3,251 B): 99.30, shape 100 (one place-loop Y operand order). IPXManager Service 0x525F60 (2,704 B): 97.99 (0 cached in ebp shared with the final loop index). Hover While_Moving 0x4FCBC0 (3,696 B + 32 B table): 86.93 first draft.

## Scout651 (2026-11-03, closed; 4,466 B: bridge span twins 0x556520/0x557090, Place_Wall 0x56A660, Unregister_Subzone_Connection 0x566C30)
- Repair_Bridge 0x555A60: 88.86 at HEAD headers (the 99.75 no longer reproduces; w/keep/rb1.cpp; one spot at +0x371). Damage_Low_Bridge family (5.2 KB): 98.73 (w/keep/de2.cpp, fcc.cpp); landing it means re-landing the four Spring/0x55FA60/0x55FB90 sources.

## Scout652 (2026-11-03, closed; OverlayClass Mark 0x5DA970 3,251 B landed with atexit thunks 0x5DB630-0x5DB660)
- OWNER DECISION: Mark keeps `TPoint2D<short> next = Adjacent_Cell(work_cell, direction); work_cell = next;`. It is a used local, which the process treats as ordinary iteration, not steering, though TibSun has no twin for it.
- Hover While_Moving 0x4FCBC0: 92.56, shape 98.90 (w/keep/hover_while_moving_9256.cpp, w/keep/hs2.cpp; the whole Hover unit is 45/45 under RA2_COORD_AS_CELL, RA2_SHIP_CELL_ACCESSORS, RA2_CELL_AS_COORD, RA2_COORD_FROM_CELL_INLINE). Real code left only at 0x2FF-0x344. The clean fix types tube EnterCell/ExitCell as TPoint2D<short> in tube.hpp (fragile probe first). IPX Service 0x525F60: 97.99, parked (why T skips edi is unexplained).

## Scout654 (2026-11-03, closed; 5,973 B: Hover While_Moving 0x4FCBC0 + table, Stop 0x4FDA50, Process 0x4FBFC0; the Hover unit is complete)
- OWNER DECISION: `RA2_PROCESS_COM_BOOLEAN` makes Process return `unsigned char` (`mov al,7`) for the Hover unit only, so other units' declaration counters stay put. Retyping every override is a later 12-row rename.
- OWNER DECISION: tube.hpp stays untyped. Typing EnterCell/ExitCell refuses Can_Enter_Cell 0x503190 and five TubeClass rows at full build (the fragile probe was clean) and moves While_Moving's Cell-sum phase; the Hover draft binds `TPoint2D<short> const &enter = tube->EnterCell;`.
- Ship While_Moving 0x676F60: 70.20, shape 97.40 (Scout654 w/keep/sw0.cpp). Drive twin 0x4A1000: 68.94 (w/keep/dw0.cpp). One residue in both: ours caches -1 in edi from the first `unknown_58 == -1` through the acceleration block, the original compares with an immediate and starts -1 at the tube test. About 20 variants had no effect (NOTES.md). Untried: one more inline level around the Coord difference (`mov esi,edx` at 0xFB), possibly a TPoint3D operator-. Start_Of_Move 0x4A2670 / 0x6785C0 not attempted.

## Scout653 (2026-11-04, closed; 1,841 B: Get_Bridge_Zone_Connection_Cell 0x564F70, Find_Nearby_Shroud 0x5629D0; resume points in build/class-work/Scout653/NOTES.md, drafts w/keep/)
- Damage_Low_Bridge family (5,220 B): 98.73 (de2). Site +0x16F does not move over the full T mod 8 cycle, 65 declaration offsets, Union forms or parity forms; it flips only when a whole Damage call, the U2 statement or both Map[] lines go.
- Repair_Bridge 0x555A60: 90.89 (rb2; rb1 88.86 with 4 diffs is the fallback). +0x371 and W are fixed; op+ at 0x5C2 needs a charge over 40 between the walk and 0x5C2 with no new site.
- 0x558660 76.61 (dh1; dh2 fixes the frame by homing the Rect but moves `dir` into ebx). 0x567710 84.49 (mf3, overlay h3; the original refuses region_cells.Add). 0x55D640 75.88 (pv, overlay h4; block layout only). 0x568B00 76.62 (wb2 plus a cast; second first-step op+ must be refused). 0x5653C0 68.87 (sc2; original keeps a duplicate test ours merges).

## Scout655 (2026-11-04, closed; 0 B; Ship and Drive While_Moving PARKED after two lanes; build/class-work/Scout655/NOTES.md)
- Ship While_Moving 0x676F60: 74.75, shape 97.71 (w/keep/sw_x4.cpp, cleaner sw_u2.cpp 72.90; both need overlay ov/shared/{rect,locomotion,coord}.hpp, which has no fragile probe or full build yet). About 150 real diff lines stay even with the -1 web out of the way (probe sw_g4_headprobe.cpp 75.75, not landable). Resume: one real pseudo at the peak 0x104-0x135 that compiles to nothing. Also open: frame order, occupier join 0x978-0x995, Adjacent_Cell phase 0x46B, `partial` temp slots, zero web from 0xF97.
- Drive 0x4A1000 still 68.94: re-port once Ship goes exact. Start_Of_Move 0x4A2670 / 0x6785C0 still not attempted.
- OWNER DECISION: RA2_COORD_TPOINT3D and RA2_TRACK_POINT_STRUCT are not adopted for the Ship and Drive units yet, because both change every accepted row there. Decide when a row needs them for exact.

## Scout656 (2026-11-04, closed; 2,146 B: Spring_Bridge_Destruction_Triggers 0x558340, Get_High_Ground_Mask 0x55BD70; drafts in build/class-work/Scout656/w/keep/, Scout658 continues)
- 0x564B60 98.20 (zc_9820.cpp, overlay zc_h; registers only at +0x1B6..0x1D6). 0x565EB0 93.83 (br_9383.cpp; two ties). 0x565A50 87.74 (ra_8774.cpp; Cell ctor at site 4 must be refused). 0x5689D0 60.00 (ce_6000.cpp; frame 0x10 vs 0xC). Damage_High_Bridge 0x559000 51.10 (dh_5110.cpp; the original holds ebx=cell, ebp=this throughout, ours spills them).
- Not attempted: 0x563D80, 0x564290, 0x566340, 0x569320 (7,858 B).

## Scout657 (2026-11-04, closed; 3,988 B: ParticleClass ctor 0x608440, Motion_Capture 0x53F490, Railgun AI 0x60C050 with Spawn_Particle 0x60B190; drafts build/class-work/Scout657/w/keep/)
- OWNER DECISION: `Velocity_Limit` (file-local one-line inline, the only form that gives `fld st0; fld mem; fcompp`) stays as landed; make it a ParticleSystemTypeClass member when that class is typed. The file-local `operator+=(Vector3 &, Vector3 const &)` moves to vector3.hpp when that header is next opened.
- Spark AI 0x60B670 86.56 (s0.cpp + b190t.cpp; register rotation, 64 toggles flat). One_Time 0x521A90 94.19 (ot0.cpp; ot3.cpp has the shape, `mirror` outranks `row` for ecx). Audio_Remove_Devices 0x403210 88.51 (rdv9.cpp). Video_Mode_Proc 0x543CF0 73.96 (vm0.cpp) and Main_Options_Proc 0x542590 85.62 (mo0.cpp): one family, original keeps the index in a register and spills the other value. LdPrgMgr draw 0x535BF0 63.42 (ld0.cpp + d30.cpp; not iterated, frame slots dominate).
- Rows parked before Scout651 are worth one retry with the T probe and the fcompp and CSE forms.

## Scout658 (2026-11-04, closed; 1,999 B: Register_Zone_Connection_Entries 0x564B60, ring collector 0x565A50; drafts build/class-work/Scout658/w/keep/, Scout660 continues)
- 0x565EB0 99.73 (br_u3.cpp, overlay w/h1; one `inc edx` swap; br_s1.cpp fixes it but flips the Y sum at +0x2DC for every k, caused by dropping `writeptr`). 0x563D80 75.56, shape 93.09 (a5.cpp + opa_named.cpp, overlay w/h2; the 0x56C2E0 edit needs a full check). 0x566340 49.75 (c_e_4975.cpp; second FAF0 must be refused). 0x564290 no score (needs a rewrite from TibSun). 0x569320 not started (codex 38.88).
- The inline `SubzoneConnectionStruct::operator=` cannot land: it emits ??4 and resizes four Resize rows, 0x566C30 and 0x566F90.

## Scout659 (2026-11-04, closed; 0 B; drafts build/class-work/Scout659/w/keep/)
- PCX Draw 0x68CF90: 99.55, shape 100 (cf90_u7_99.55.cpp + ov4/, pcx_cache.hpp with bool return; 0x186 first Unlock uses edx, original eax). Exact needs the bool rename (caller 0x5FED10) and Blend_Color in a small header. Scout661 continues.
- Radar 0x634670 97.35 (any wrapper adding a result temp fixes scratch registers but flips the callee-saved trio). Diplomacy 0x6340F0 82.63. Save_List_Selection 0x5C5FF0 94.38 (`name`, `i` slots swapped). One_Time 0x521A90 94.19 (`center-row` computed once with no extra pseudo; every source form normalises it away). Lobby refresh 0x5BBDD0 82.76 (population 3945). Spark 0x60B670 86.56 (population 3963, needs no EXTRA). 0x5CBF20 43.91 (compiles in population-3760). 0x5C69E0 still needs the slot-3 rename. 0x403210 needs the population-3592/3648 merge.

## Scout660 (2026-11-04, closed; Build_Reachable_Subzones 0x565EB0 1,166 B; drafts build/class-work/Scout660/w/keep/, overlay w/h2; Scout662 continues)
- OWNER DECISION: `visited[ax][ay]++` and the named `slot` local in 0x565EB0 are real semantics and count as ordinary iteration, not steering.
- 0x569320 73.73, shape 95.08 (d_7373.cpp; last Map[] needs more charge, tile read order, arm temporaries, `return true` placement). 0x563D80 76.89 (a6_7689.cpp + opa_named.cpp; zero cached in ecx across the loop). 0x564290 42.47, shape 92.36 (b_4247.cpp; begin ebx, end esi, walker edi in the original; uses Span_Pack* because Zone_Pack* is file-local in 0x564B60's source, so landing needs a shared helper or rename). 0x566340 49.75 unchanged (c_e_4975.cpp; TibSun-flow rewrite from line 10900 is next).

## Scout661 (2026-11-04, closed; Place_Tile_Patch 0x586340 1,073 B; drafts build/class-work/Scout661/w/keep/; Scout663 continues the corners)
- SE 0x5743F0 99.51, SW re-roll 95.96, NE 0x574930 99.26 are one round of about 4 KB around one X-sum operand site: they need Mark's aux copy in TibSun Set_Region form, SW with `first-Cell(3,0)` and `second-Cell(2,0)`, an NE fix like SW's (61.20 under the new Mark until then), and a full check. `unknown_005743f0` is overlay-only in h_se and still needs a fragile probe.
- PCX Draw 0x68CF90 99.55 (one tied pair of vtable temps, about 40 variants flat; bool rename not applied). Urban 0x587CF0 90.73 (Scout635 keep; original reloads ebx in the latch). Grow_Water 0x5820B0 84.24 natural, 85.67 with probes (not landable; budget 480 too high at the end). Rural_Roads 0x58A1B0 50.51 (rr0.cpp, overlay h_rr; not iterated).
- OWNER DECISION: the double `unknown_00574930` call in Connect_Regions_With_Ramp stays as landed.
- Lane traps: pass-7 rows need `body_bytes` and `bound_evidence` on the plan row, and RA2_INVENTORY_PASSES must not be set for check_plans. Populations renumber at every landing, and a stale id joins an empty unit and gives garbage scores with no error.

## Scout662 (2026-11-04, closed; 0 B; drafts build/class-work/Scout662/w/keep/, overlay w/h2; Scout664 continues)
- OWNER DECISION: `switch (found) { case false: S; break; default: F; }` on a bool is acceptable source: it is semantically plain and the normal iteration the process allows. `Is_Span_EW(overlay, base)` stays as a file-local helper if 0x569320 lands; its name is a hypothesis.
- 0x569320 99.49, shape 100 (d_9949.cpp; `search` lands in [2c], the original has [14]; needs a join that survives until tail merge without adding refs to `search`). 0x566340 51.41, shape 97.61, calls equal (c_5141.cpp; ebx/edi swap plus spill order; `Cell_Passability` must become a MapClass inline under RA2_MAP_BRIDGE_PIECES before landing). 0x564290 42.47 and 0x563D80 76.89 unchanged.

## Scout663 (2026-11-04, closed; 3,975 B: corner ramps SE 0x5743F0, NE 0x574930 with SW re-rolled; Generate_Rural_Roads 0x58A1B0; drafts build/class-work/Scout663/w/keep/)
- OWNER DECISION: `Road_Tile_Set`, a file-local one-line `tile!=0xffff` helper in Rural_Roads, stays as landed: real semantics, name unevidenced, it supplies two free /Ob2 sites. The named `top` plus written-out Rect height is ordinary iteration.
- Find_Dirt_Road_Tile 0x58A6E0 (736 B): 96.60, shape 99.51 (find_58a6e0_9660.cpp + Map_Clamped_g1.cpp; loop count and walker eax/ecx swapped; needs 0x5798F0 re-rolled to `mean-deviation>maximum`, not fully checked). Urban 0x587CF0 90.73, Radar 0x634670 97.35 (7 init-order forms flat), Save_List_Selection 0x5C5FF0 94.38 (slot order follows surviving references) stay parked.

## Scout664 (2026-11-04, closed; 0 B; Map.CPP continuation PARKED after two zero-byte lanes; build/class-work/Scout664/NOTES.md lists what was ruled out)
- 0x569320 99.49: about 60 variants, plateau. Only a real source-level idea reopens it (a join block that survives tail merge and emits nothing; rotated loops give [14] but the head copies never merge). 0x566340 64.37, shape 98.45 (c_6437.cpp; register-clean, frame slots left; `Cell_Passability` still to move). 0x564290 42.47, 0x563D80 76.89 unchanged.

## Scout665 (2026-11-04, closed; 4,523 B: Build_East_Ramp 0x573040, Build_West_Ramp 0x573D40, Plan_Paved_Road_Junction 0x588560, Plan_Paved_Road 0x588850; drafts build/class-work/Scout665/w/keep/, LIST.md; Scout667 continues)
- OWNER DECISION: `RA2_POINT_ADD_IN_PLACE`, `Adjacent_Road_Cell` in Junction, and `Rect const &area = rect` in both Plan rows stay: real semantics, no TibSun evidence for the alias. Reopen them when Generate_Urban_Roads shows the caller. Both Plan rows are free `__stdcall` for now, as ECX is not read; the member form stays open until then.
- South ramp 0x5729F0 97.01 and North ramp 0x573680 97.14, shape 99.90 (one hunk: original `sub ax,[span]; sub ax,[edi]`, ours goes through esi; only rows reading the X field at offset 0). Find_Dirt_Road_Tile 0x58A6E0 96.60 parked (19 more forms flat; 0x5798F0 re-roll unchecked).
- Untouched: Create_Resources 0x583B80, Seed_Hill_Heights 0x584730, Generate_Vegetation 0x5852C0, Generate_Urban_Roads 0x587330, Connect_Regions_With_Bridge 0x570BC0. 0x58AD90 has no TibSun source. Inventory rows 0x581EE0, 0x579960, 0x585DC0, 0x586B40, 0x57D3A0 are truncated bounds, not real sizes.

## Scout666 (2026-11-04, closed; 0 B; drafts build/class-work/Scout666/w/keep/, LIST.md 266 rows; Scout668 continues)
- OWNER DECISION: slot 218's third parameter becomes bool across Techno, Aircraft, Building, Infantry and Unit when Can_Fire is ready to land, as an atomic rename. A second `if (weapon == 0) goto CANT;` that folds away is dead source kept only for block order and is not accepted; find a live form. File-local `Coord_Size` may land in Evaluate_Object if it goes exact.
- Evaluate_Object 0x6C5570 (2,998 B) 91.70, shape 99.84 (eo_9170.cpp; the `method` read for the 0x800 test is a separate eax load, the original keeps one edx web over all five tests). Can_Fire slot 218 0x6C9260 (2,089 B) 82.58, shape 98.88 (cf_8258.cpp; register rotation from 0x33E). Area_Modify 0x6C5270 96.38 (fourth-ring operand order). Is_Clear_To_Build 0x4718B0 51.04 (Find_Object(0x24) must stay a call).
- Best untouched twins: Draw_Pips 0x6D4920, Can_Build 0x4E3660, IsometricTileTypeClass::Init 0x52A790. Overlay w/h has not had a fragile probe or full check.

## Scout667 (2026-11-04, closed; 4,413 B: Create_Resources 0x583B80, Generate_Vegetation 0x5852C0, Seed_Hill_Heights 0x584730; drafts build/class-work/Scout667/w/keep/; Scout669 continues)
- OWNER DECISION: the one-line helpers `Cell_Distance`, `Rich_Starts`, `Start_Count`, `Overlay_Is_Clear`, `Set_Overlay` and `Hill_In_Radar` stay as landed (real semantics, names unevidenced). Seed_Hill's `double const &h = data.f; data.f = h;` stays: the original emits that store, and a plain self-assign vanishes.
- Source order: r2 and r3 sit after Rural 0x589AC0 in plan order because their declarations put Rural in its failing counter window. Later new rows before Rural need the same (Scout667 fz.sh AFTER/MOVE).
- Generate_Urban_Roads 0x587330 78.56, shape 98.12 (urban_roads_7856.cpp, overlay h1, junction_member.cpp, plan_member.cpp; zero web lands in esi and splits around the fill loop, original keeps ebp; removing every 3 in the horizontal part is the lead). Plan rows are members: the caller sets ECX=this; both stay exact as members, Plan_Paved_Road with Adjacent_Road_Cell at all three sites. Land with Urban; h1 has had no probe or check. Connect_Regions_With_Bridge 0x570BC0 72.04, shape 79.47 (bridge_7204.cpp; first pass). South/North ramps not attempted here.

## Scout668 (2026-11-04, closed; Can_Fire 0x6C9260 2,089 B plus the slot 218 bool rename; drafts build/class-work/Scout668/w/keep/; Scout670 continues on TibSun twins)
- Evaluate_Object 0x6C5570 91.70, parked after two lanes (eo_9170.cpp; the memory test `test byte [esp+0x40],0x40` at 0x901 splits the method web; `mask&0x40` there scores 99.67 and only that operand differs; resume needs a memory test that does not count as a ref of that live range). Overlay w/h has had no probe or full check.
- Area_Modify 0x6C5270 96.38, parked (site 4 `ADD y,[ptr].Y` reversed; source operand order does not reach it).
- Draw_Pips 0x6D4920 55.09, shape 91.09 (dp_5509.cpp; frame 0x7C vs 0x64, X/Y induction swapped). Can_Build 0x4E3660 and IsometricTileTypeClass::Init 0x52A790 not started.
- Tool idea: Scout668 t/check_both.py lifts the rename-plus-plans refusal in check_plans, so a lane can check a post-rename plan before the rename lands.

## Scout670 (2026-11-04, closed; Can_Build 0x4E3660 2,608 B with the rename; build/class-work/Scout670/NOTES.md; Scout671 continues)
- OWNER DECISION: file-local `House_Owner_Bit` stays as landed. It exists mainly to supply two root inline sites, and as a house_type.hpp member it broke Print_CRCs and Generate_Rural_Buildings.
- Row 0x52A790 is bogus: the true function is 0x529870, 6,762 B (pass-7 bound), fastcall (int theater, bool from_ccfile), TibSun Read_Control_File, 40.3, shape 96.8 (keep/ii_tmpl.cpp + gen_ii.py; ii_4006_nop5.cpp has probes and must not land). Also bound as Read_Tile_Control_00529870 in Init_Map 0x57AE00: unify when it lands.

## Scout669 (2026-11-04, closed; 8,305 B: South 0x5729F0, North 0x573680, Connect_Regions_With_Bridge 0x570BC0, Generate_Neutral_Tech_Buildings 0x58AD90; drafts build/class-work/Scout669/w/keep/; Scout672 continues)
- OWNER DECISION: `Pick_Region_Cell`, `Region_Size`, `Cell_Is_Free`, `Is_List_End` and `Cell_Height` stay as landed. The member Plan rows keep waiting for Urban.
- Generate_Urban_Roads 0x587330 99.06, shape 99.84 (urban_roads_9906.cpp, overlay h1 fragile-clean, no check_plans yet, junction_member.cpp, plan_member.cpp, scorer eu.sh). Residue: the horizontal width test, original `movsx ecx,cx; movsx edx,ax; sub edx,ecx; cmp edx,6`. `end.X>=start.X+6` gets the registers but emits `add ecx,6; cmp edx,ecx`; `end.X-start.X>=6` scores 87.22. Source must follow 0x570BC0 in plan order (Place_Tile_Footprint defaults).
- Find_Dirt_Road_Tile 96.60 and Urban Buildings 0x587CF0 90.73 unchanged. A landing can tear the catalog mid-read (ValueError "torn"); wait and rerun.

## Scout672 (2026-11-04, closed; 2,965 B: Generate_Urban_Roads 0x587330 with member Plan rows, 0x582FD0; drafts build/class-work/Scout672/w/keep/; Scout673 continues)
- OWNER DECISION: `bool valid` / `int first` in Urban Roads stays as landed: the flag is live and semantically plain, the same class as `if (placed && success)`.
- Seed_River 0x57ECF0 (4,386 B) 42.25, shape 91.14 (seed_river_57ecf0_4225.cpp, overlay h2 with no probe yet, rv.sh, nd.py; mostly frame offsets, needs 8 more frame bytes and `this` in memory with zero in edi). 0x57C780 68.93 (land_mass_57c780_6893.cpp; original keeps zero in esi, `this` in edi, maximum in memory). Find_Dirt_Road_Tile 96.60 and Urban Buildings 90.73 unchanged.
- Not attempted: 0x57C9E0 (1,231 B), 0x576420 (925 B), Place_Waterfall 0x57FF20 (6,413 B), 0x58B420 (58 B static init), Grow_Water 84.24. Drop from lists: 0x5824D0 (Grow_Water tail), 0x579D30 (Read_Settings tail); 0x576000 and 0x5760F4 look like bad bounds.

## Scout671 (2026-11-04, closed; 2,903 B: Cell_Color 0x4712C0, Get_Height 0x4706C0; drafts build/class-work/Scout671/w/keep/; Scout674 continues)
- Place_Tiberium 0x47C3A0 98.91, shape 100 (one eax/ebx pair at +0x3CC). Fixup_LAT 0x471D10 97.74 with 6 Nop probes, clean 69.63 (needs a rename to bool Fixup_LAT() and 6 real root sites). Is_Clear_To_Build 0x4718B0 71.99 (needs 0x471830 rewritten so it auto-inlines). Optional rename: unknown_4706c0 to Get_Height.

## Scout673 (2026-11-04, closed; Seed_River 0x57ECF0 4,386 B, the largest open map generator row; drafts build/class-work/Scout673/w/keep/, overlay h2 with bool Place_Waterfall; Scout675 continues)
- OWNER DECISION: `Clear_River_Region(int region, int const &height_source)`, the written-out Gaussians, `unsigned char success` and `unknown_lake_chance_7a5cb0` stay as landed. Retyping Unknown_0055C2C0 to bool is a later rename.
- Place_Waterfall 0x57FF20 (6,413 B) 33.08, shape 59.54; resume from waterfall_57ff20_rect_ctor.cpp (22.55, closer register pattern); the four inner cases 0x1000-0x2400 are most of the diff; return type bool. 0x57C780 70.06 (land_mass_57c780_7006.cpp; while form 66.29 has correct jumps). 0x57C9E0 53.92, shape 94.04 (arm 2's `Width` needs ebx; frame 0xb0 vs 0xb8). 0x576420 not attempted (stack IndexClass with qsort; no TibSun twin). Grow_Water 84.24 unchanged.

## Scout674 (2026-11-04, closed; AI takeover 0x4F4070 2,731 B; drafts build/class-work/Scout674/w/keep/; Scout676 continues on House)
- OWNER DECISION: file-local `Is_Network_Computer` in 0x4F4070 stays until the real member is identified. The swapped `power+=`/`drain-=` order and reused power locals are plain source order.
- Place_Tiberium 98.91, Fixup_LAT 69.63 clean (97.74 with Nop probes, not landable), Is_Clear_To_Build 71.99 (7 false-epilog copies vs our 10): boxes spent, parked. Place_Veins 0x47AD00 78.39, shape 98.66 (place_veins_7839.cpp + vein_frame_47a5a0.cpp; TibSun twin; ebx/ebp swap, draft carries `Is_Solid_Vein`, a site-supplying helper to review before landing; the 0x47A5A0 rewrite is unproven in the population). House perimeter 0x4F2350 68.39, shape 95.93 (wall1.cpp; mostly frame slots). 0x4F03C0 60.23 not reached. 0x4EEE10's decompile is garbage from an entry overlap: check its bound first.

## Scout675 (2026-11-04, closed; 0 B; drafts build/class-work/Scout675/w/keep/, overlay h2; Scout677 continues Waterfall)
- OWNER DECISION: retyping Unknown_0055C2C0 to bool is approved as a rename round when Waterfall needs it (no probe or check yet; Seed_River, Seed_Lake and Initialize_Region_Map call it).
- Place_Waterfall 0x57FF20 58.20, shape 90.01 (waterfall_57ff20_5820.cpp; 268 of 1,626 normalized diffs; most follow from why pre_x spills). 0x57C9E0 53.92 (two_rect_57c9e0_v2_norm39.cpp has best statements; Width must reach ebx). 0x57C780 70.06. All three want a loop-crossing pseudo in memory where ours keeps a short register stretch, so a statement diff may still hide in each. 0x576420 and Grow_Water not attempted.

## Scout676 (2026-11-04, closed; 0 B; drafts build/class-work/Scout676/w/keep/; Scout678 continues)
- OWNER DECISION: House.CPP gets a small unit-scoped house_adjacent.hpp with the cell-left Adjacent_Cell (TibSun inline.h) in place of file-local Wall_Adjacent and Step_Cell; infantry.hpp's offset-left form stays as it is. `Facing_Offset : Cell` and Coord_Span in 0x4F03C0 are provisional; revisit them when the row is near exact. Rename unknown_func_4f4b20 to Update_Present_Super_Weapons when 0x4F4B20 lands.
- AI_Build_Wall 0x4F2350 88.82, shape 98.74 (wall_8882.cpp; TibSun twin at house.cpp:8196; one misplaced block). Where_To_Place_Building 0x4F03C0 60.61, shape 98.10 (wp_6061.cpp, scored with no @refs, so it understates; `offset` slot 0x3c vs 0x94). Update_Present_Super_Weapons 0x4F4B20 87.59, shape 96.71 (super_x5_8759.cpp; original keeps `test bl,bl` that our threader removes). AI_Building 0x4E9660 99.42 (one scheduling block; all 24 copy-ctor orders swept).

## Scout677 (2026-11-04, closed; Place_Waterfall 0x57FF20 6,472 B with the bool rename; drafts build/class-work/Scout677/w/keep/)
- OWNER DECISION: `int seg = 0; if (seg < H) { ... do ... }` stays: it is live source, slightly better than `if (H > 0)`.
- 0x57C780 96.59, shape 100, zero normalized diffs (land_mass_57c780_9659.cpp; only `placed`/`attempts` slots swapped; 9602 has the right store order). 0x57C9E0 54.55 (two_rect_57c9e0_5455.cpp; frame 0xb0 vs 0xb8). 0x576420 45.80 (true extent 993 B, needs body_bytes; the original calls Destroy_Cell_Regions and Generation_Cell_In_Bounds out of line, so it may be a separate TU).

## Scout678 (2026-11-04, closed; AI_Build_Wall 0x4F2350 2,405 B; drafts build/class-work/Scout678/w/keep/; Scout680 continues)
- OWNER DECISION: `Rect &area` with the direct tail assign stays, the same class as the earlier reference alias. `house_adjacent.hpp` landed as a FacingType overload because the RA2_ADJACENT_CELL guard is already set in this population.
- Rename unknown_func_4f2350 to AI_Build_Wall pending (Scout680). Update_Present_Super_Weapons 0x4F4B20 87.59 (super_c0_7939.cpp is structurally closest; the threader sees through flags, only a path with the flag unknown keeps the test). AI_Building 0x4E9660 99.42 (schedule is alias-driven: no legal form yet). Where_To_Place_Building 0x4F03C0 63.99 with @refs bound (wp_w0_6399.cpp; wp_y1_rectfields.cpp has the original statement order, frame 0xdc). Place_Veins 78.39 unworked.

## Scout680 (2026-11-04, closed; Where_To_Place_Building 0x4F03C0 2,629 B with atexit thunks and the AI_Build_Wall rename; drafts build/class-work/Scout680/w/keep/, LIST.md has twins for 44 rows; Scout681 continues)
- `Facing_Offset`, `Coord_Span` and `Coord_Span2` stay provisional file-locals; Coord_Span2 is probably the inlined second site of one Length. 0x4F8C60 is really IndexClass<int,Cell>::Increase_Table_Size, bound by @ref, renaming touches many populations, so left.
- Redraw_Veins 0x47A7A0 77.77, shape 98.06. Place_Veins 78.39 parked (`Is_Solid_Vein` unjustified, without it 68.91). Random_Cell_In_Zone 0x4ECA50 53.51. Expert_AI 0x4E8990 62.21.

## Scout679 (2026-11-04, closed; 9,604 B: Draw_Pips 0x6D4920, Read_Control_File 0x529870; build/class-work/Scout679/NOTES.md; Scout682 continues on Ship and Drive)
- OWNER DECISION: all stay as landed: `int full = 1; int empty = 0;` pairs, `Expanded_Intersect`, `Point2D::operator*` under RA2_POINT2D_SCALE_OPERATOR (unguarded it breaks Print_CRCs and Pick_Lobby), `CDTimerClass<SystemTimerClass> fresh(4); callback_timer = fresh;`, and `char suffix[10]` at function scope. All are live source; none has TibSun evidence beyond the match.
- Later rename: unify ?Unknown_00529870@@YIXH_N@Z and Read_Tile_Control_00529870 in Init_Map 0x57AE00 as Read_Control_File.

## Scout681 (2026-11-04, closed; 2,455 B: Railgun_Beam_Damage 0x6D6ED0, Draw_Rally_Points 0x6AAFD0 with Point2D::operator-= COMDAT, Rectangular_To_Isometric rename; drafts build/class-work/Scout681/w/keep/; Scout683 continues)
- OWNER DECISION: `Point2D offset` stays as landed (live and natural source). Railgun's file-local Vector_Length, Percent_Chance and Vector3 operators move to shared headers when convenient.
- 0x6A2740 is `Point2D __fastcall Rectangular_To_Isometric(Point2D)`, not a TacticalProjection ctor, which reopens rows parked on that model (0x6AB360, PlanMgr 0x617340).
- Draw_Waypoints 0x6AB360 63.61 (waypoints_6361.cpp holds a Nop and a Shape_At wrapper: not landable). In_Range 0x6C4BB0 46.61 (about 6 real sites missing; rename unknown_6c4bb0 and a pointer-to-reference coord change go with it). Message_Handler 0x532A60 82.43 (last-site Put must stay a call). Trackball 0x622690 77.73 (needs @ref ??0Vector3@@QAE@MMM@Z=00437690). Draw_Placement 0x6A5670 depends on open rows 0x6A5D70, 0x6A6010, 0x6A6290. Redraw_Veins untouched.

## Scout682 (2026-11-04, closed; 0 B; drafts build/class-work/Scout682/w/keep/, overlay ov/shared, NOTES.md; Scout684 continues)
- Ship While_Moving 0x676F60 86.73, shape 99.10 (sw_8673.cpp, macros hs4.cpp). Drive 0x4A1000 83.63, shape 98.86 (dw_8363.cpp, macros dm.cpp; one T phase off from Ship through its `maxspeed` local). Residues: 0x7F6-0x855 `lea edx` with no copy; 0x997 test eax vs esi; frame 0xE8 vs 0xE4 (T386, the Set_Current dir temp, sits alone).
- Provisional and needing review before landing: `Cell here`, `object`, `CoordStruct(coord)`, `Object_Coord` for oldcoord, the Scout590-era helpers, and `Length`, an overlay macro whose form disagrees with accepted 0x41B780. Overlay rect.hpp predates RA2_POINT2D_SCALE_OPERATOR, so rebase it. No probe or full check yet. Start_Of_Move and Draw_Matrix not reached.

## Scout683 (2026-11-04, closed; Draw_Waypoints 0x6AB360 1,196 B; drafts build/class-work/Scout683/w/keep/, overlay h/; Scout685 continues)
- OWNER DECISION: file-local `Print_Label` and `Dash_Entries` stay as landed (live, plain source, no TibSun evidence). Get_Mouse_Start and Get_Mouse_Count stay behind RA2_MOUSE_FRAME_QUERIES; unguarded they break Do_Reinforcements 0x639970, which is another fragile row.
- Message_Handler 0x532A60 90.21 (mh_mh2_9021.cpp; ecx/edx rotation from the M double-click block; needs table-inclusive body_bytes). Draw_Wall_Placement 0x6A6290 92.79 (wall_z1.cpp; `15*h` tie). Draw_Fence_Placement 0x6A5D70 63.24 (fence_fa_6324.cpp). Trackball 77.73. Not attempted: Firestorm 0x6A6010, Render 0x6A45A0, Draw_Placement, In_Range. PlanMgr 0x617340 depends on the Planning Rect model (Scout583), not the projection.

## Scout684 (2026-11-04, closed; 0 B; drafts build/class-work/Scout684/w/keep/, overlay ov/shared; Scout686 continues)
- OWNER DECISION: `Length` here stays a separate inline, not unified with 0x41B780 (x,y,z with x*x+(y*y+z*z) is required; the accepted form scores 98.64). `a0`/`b0`, `gate`, `object` and `Cell here` are provisional until the row is exact.
- Ship While_Moving 0x676F60 99.32 (y4k5_9932.cpp, 90.84 without its `int probeN` T-phase locals). Drive 0x4A1000 99.17 (dz_k4_9917.cpp). Neither is landable until the probes are replaced by real locals (Ship needs 3 fewer or 5 more, Drive 4 either way). Two shared residues: 0x92D-0x94A Y and Z reads hoist above the X store; 0x995 original `mov esi,eax; test esi,esi`, ours `test eax,eax; mov esi,eax`, a sequence found only at these two sites in .text. RA2_COORD_SELF is probe-only; remove it and Cell_Occupier. RA2_COORD_TPOINT3D and RA2_TRACK_POINT_STRUCT are still unchecked against accepted rows.

## Scout685 (2026-11-04, closed; 4,444 B: Message_Handler 0x532A60, Draw_Wall_Placement 0x6A6290, In_Range 0x6C4BB0, Draw_Placement 0x6A5670; drafts build/class-work/Scout685/w/keep/; Scout687 continues)
- OWNER DECISION: In_Range's file-locals (`Coord_XY`, `As_Building`, `Distance_3D`, `Length_3D`, `Length_2D`, `Length_XY`), the locals `arcrange`, `speed`, `inrange`, `clear`, and Wall's `Point2D offset(0, -1 - height)` with two-step `zoff` stay as landed. Optional renames: unknown_6c4bb0 to In_Range, 0x532120 to Stop_Execution. Stale comment in WWKeyboardClass_Put_Char_005326a0.cpp.
- Firestorm 0x6A6010 98.93 (firestorm_gm_aef_9893.cpp; Y order at the first Adjacent_Cell). Fence 0x6A5D70 83.24 (fence_fo4_8324.cpp; fence_fk5_9892_probes.cpp has probes). Render 0x6A45A0 41.62, shape 89.65 (render_rn3_4151.cpp; rebase overlay hr/).

## Scout686 (2026-11-04, closed; 11,456 B: Ship While_Moving 0x676F60 5,720 B, Drive While_Moving 0x4A1000 5,736 B; build/class-work/Scout686/NOTES.md; Scout688 continues with Start_Of_Move)
- OWNER DECISION: `ObjectClass *&ref = object;` stays in both rows: plain live C++, the only form found that gives the bytes, no semantic job known. The phase-setting named locals (`unit`, `cell`, `ttype`, `target`) stay too: they are used and forward-substituted, their count is what T phase demands, and which ones were real is unknown. `a0`/`b0`, `gate`, `object` and `Cell here` stay. RA2_COORD_TPOINT3D and RA2_TRACK_POINT_STRUCT are adopted for both units; all accepted rows proved exact.
- Start_Of_Move 0x4A2670 / 0x6785C0 not started (Scout592 57.48; codex2 73.71).

## Scout687 (2026-11-04, closed; 1,552 B: Firestorm 0x6A6010, Contains_Selectable_Buildings 0x6AA180, Add_Buildings_To_Selectable 0x6AA300; drafts build/class-work/Scout687/w/keep/; Scout689 continues)
- OWNER DECISION: Firestorm's `zheight`, `px` and `py` stay as landed, and dropping TibSun's `if (range <= 0) continue;` is accepted (behaviour unchanged, `found` stays false). Redundant @refs for 0x6A6010 in Draw_Placement can go later. tactical.hpp declares two Unknown_006A66B0 overloads at one entry: resolve when that row is worked.
- The old "dead X store" projection parking is stale: 0x6AA180 went exact on the first draft. Retry 0x6A29D0, 0x6A8560, 0x6A92A0, 0x6AC420, 0x6A7350, 0x6A93F0.
- Fence 0x6A5D70 84.05 (285 variants, box spent). Render 0x6A45A0 41.51; resume from render_d.cpp (41.05, frame 0xFC vs 0xF8). Draw_Placement_Cursor 0x473F20 70.18 (cursor_c6.cpp; cursor_c7_promoted.cpp has frame 0x20). 0x6A66B0 53.12, 0x6AADD0 30.41 (a budget issue). cell_object_lp.cpp may unlock Is_Clear_To_Build 0x4718B0 (scored only).

## Scout688 (2026-11-04, closed; 0 B; drafts build/class-work/Scout688/w/keep/, overlay ov/shared, NOTES.md; Scout690 continues)
- OWNER DECISION: slot 302 takes `Cell const &` (TibSun Overrun_Square) as a rename round covering 0x41B530, 0x705160 and their callers, replacing the file-local `Overrun_Square_SOM`.
- Ship Start_Of_Move 0x6785C0 86.62, shape 97.89 (o11_ship_8662_k4.cpp). Drive 0x4A2670 86.00, shape 97.50 (dr1_drive_8600_k4.cpp). 8,373 B each; Drive's bound needs an independent check. Frame 0x4C and call sequence match. Both carry 4 phase probes, SOMNOP free sites (k>=3 after site 5) and RA2_SHIP_SOM scoping: not landable yet. Provisional: `here`, `under_bridge`, `Adjacent_Coord_SOM`, free `operator+(CoordStruct, Point2D)`. Draw_Matrix 0x676010 / 0x4A0050 not reached.

## Scout689 (2026-11-04, closed; 336 new B: Draw_Render_Hooks 0x6A92A0, plus Coord_To_Pixel 0x6A29D0 re-sourced with no new bytes; drafts build/class-work/Scout689/w/keep/; Tactical budget family PARKED for now)
- OWNER DECISION: do not adopt the wordy 0x6A2970; it breaks Draw_Placement and Draw_Waypoints. Try a 0x6A6800 or 0x6A2740 form first. Keep the unused Unknown_006A66B0(Point2D const &) declaration (dropping it changes Print_CRCs at +0x638). Slot 65 stays (int,int) for now.
- 0x6A66B0 256 B is exact locally but needs that 0x6A2970 form, 0x6A6640's `Point2D chosen`, and a merge of population-2821 into Tactical (rows_r3_draft.txt). Draw_Overlays 0x6A7350 94.41 (overlays_n1c_9441.cpp). Draw_Radial_Indicators 0x6AC420 77.41. Draw_Tiles(Cell) 0x6A8560 59.62, (Rect) 0x6A7BA0 50.11. Flag_Cell 0x6AADD0 30.41. Is_Clear_To_Build retry failed (55.22 with cell_object_lp). Draw_Objects 0x6A93F0, Render, 0x473F20 not reached.

## Scout690 (2026-11-04, closed; 16,746 B: Ship Start_Of_Move 0x6785C0, Drive Start_Of_Move 0x4A2670, with the slot 302 Overrun_Square rename; build/class-work/Scout690/NOTES.md; Scout692 continues with Draw_Matrix)
- OWNER DECISION: `here`, `next`, `unit`, `found` with `bool &result = found`, the scoped `center`, phase locals `overlay`, `ttype`, `dist`, `Adjacent_Coord_SOM` with free operator+(CoordStruct, Point2D), `Length_YZX`/`Distance_YZX` and the `(CellClass const *)` cast stay as landed. All live source; no natural reason known for the YZX forms.
- Draw_Matrix 0x676010 (97.08) and Drive 0x4A0050 (83.48) not reached.

## Scout692 (2026-11-04, closed; 0 B; drafts build/class-work/Scout692/w/keep/, NOTES.md; Scout693 continues)
- Ship Draw_Matrix 0x676010 95.91, shape 100, zero non-frame lines (f3.cpp, srE.cpp, hs.cpp, overlay ov_f3/; frame groups B0/E0, 110/170, 1D0/200 swapped). Scout592's 97.08 needed unlanded helper rewrites. It would need a Matrix3D unit guard with no user copy ctor, a rename to by-value Get_Slope_Matrix, and Slope_Ratio's unevidenced srE form. Drive 0x4A0050 not ported.
- Jumpjet Move_To 0x52F600 94.10, loose 99.43 (j10.cpp + jdef.cpp; X reload order). Tunnel 0x6F0730 96.31. Rocket Move_To 0x63EA80 60.00 (202 B body). Mech 0x5919A0 76.73. Not reached: Rocket 0x63DE10, Tunnel Stop_Moving 0x6EFDE0, Walk 0x71E220. Ship and Drive have no other gaps; Hover has none.

## Scout691 (2026-11-04, closed; 4,312 B: Draw_Post_Render 0x6C2C40, Draw_Pre_Render 0x6C3B30, 0x6C3A90 re-sourced as Draw_Single_Selection_Bracket; drafts build/class-work/Scout691/w/keep/; Scout694 continues)
- OWNER DECISION: `Flag_380`, `Is_Selected`, `Talk_Owner`, the named refs `lepton` and `position`, and the mixed halving forms stay as landed. RA2_COORD_DIVIDE_SOURCE goes only with the health bar row.
- Take_Damage slot 86 0x6CDC40 (4,412 B + 20 B table) 93.44, shape 99.53 (td6_9344.cpp). Health bar slot 248 0x6C3F00 49.73 (hb_hd1_4973.cpp; about 8 real sites, frame 0x40 vs 0x48). LdPrgMgr 0x535BF0 63.76 (ld_h5_6376.cpp; frame 0x1180 vs 0x1184). Tunnel depth 0x6CFB60 80.77, box spent. Not attempted: NoInit 0x6C1F10, slot 186 0x6CD340, PlanMgr 0x6130B0, IPX 0x525F60, Radar 0x630B70, Read_PCX 0x60D110.

## Scout693 (2026-11-04, closed; Jumpjet Move_To 0x52F600 852 B; drafts build/class-work/Scout693/w/keep/)
- Mech 0x5919A0 79.76, shape 98.35 (e1.cpp + mdef5.cpp; 14 of 138 bad; not a T problem). Walk 0x71E220 55.78 (ours `and esp,-8` over frame 0x6C, original `sub esp,0x38`). Rocket Move_To 0x63EA80 59.32, Rocket 0x63DE10 88.89 (removing `inline` from the Process row drops Process to 98.47), Tunnel Stop_Moving 0x6EFDE0 83.47 at body_bytes 544. Drafts carry `T *&type`, `Adjacent_Tube`, `Flat`, `Distance2`: none landed.

## Scout694 (2026-11-04, closed; 3,021 B from the promotion queue: UnitClass Draw_Shape 0x7005B0 from codex3's 99.70, Trackball 0x622690 from codex3's 91.55; drafts build/class-work/Scout694/w/keep/; Scout696 continues the queue)
- OWNER DECISION: `Unit_Negated_Vector_007005b0`, the SHAPE_FILE_EMPTY_RECT define, `Trackball_Length_00622690`, `Quat_Vector_Length` and the file-local operator- stay as landed. The `@ref ??0Vector3@@QAE@MMM@Z=00437690` binding stays; it was a caller hypothesis of codex3's. Landing messages used `codex3 r288 draft` as a credit label though r288 is a separate round.
- Take_Damage 0x6CDC40 93.44 parked (about 50 variants; the case-1 reload at 0xB2F is unique in the exe). Slot 186 0x6CD340 81.96 parked. Unlimbo 0x43D3A0 97.61 (ul_c2_9764.cpp root). Health bar 0x6C3F00 and NoInit 0x6C1F10 not attempted.

## Scout695 (2026-11-04, closed; BuildingClass AI 0x43C930 2,661 B from codex2's 99.60 draft; drafts build/class-work/Scout695/w/keep/; Scout697 continues; real Building state is in codex2's building/NOTES.md and RESUME.md on the PC)
- OWNER DECISION: RA2_COORD_TPOINT3D for the Building population is allowed only if every accepted row, Docking and Deconstruction included, proves exact at a full check; try it as its own step.
- Missile 0x448400 97.75 (codex2 proof 99.77; mm.cpp; two ties). Draw_It 0x43A5E0 97.70, shape 100 (di.cpp; `cell`/`shape` slots swapped, a counterexample to reference-count ordering). Cloak 0x44FB50 98.30 (needs h3/ and a rebuilt Do_Destruction). Editor_Draw_It 0x43A380 96.30. Draw_Extras 0x43ABD0 87.48. Take_Damage 0x43EE70 81.73. Not attempted: Mark 0x43BFC0, Captured 0x444660, Mission_Attack 0x446920, Barrel 0x43B7E0, 0x43DC50.

## Scout696 (2026-11-04, closed; Buddy list refresh 0x755180 2,892 B from codex4's draft; drafts build/class-work/Scout696/w/keep/, LIST.md; Scout698 continues)
- Dropship_Screen 0x4A6B90 (10,797 B) 99.83 (ds_c4_9983.cpp; 3 sum orders at 0x1171, 0x11C6, 0x2444 and a reload at 0x1508; carries `Read_Dropship_Clock`; all direct scores 88.26). peer 0x74E5E0 99.85 (needs a timer Value form in cd_timer.hpp). OnUserList 0x760C00 99.73. Session ctor 0x66E380 99.72. HouseAI_Building 0x4E9660 99.42. UnVQ2_TRANS 0x77D940 99.16. Locale 0x751190 98.20. Get_Obstacle 0x4BBAF0 97.38. ServerWait 0x751C30 96.21. Build_Schemes 0x604540 95.82.

## Scout697 (2026-11-04, closed; 4,198 B: Draw_It 0x43A5E0, Draw_Extras 0x43ABD0, both codex2 drafts; drafts build/class-work/Scout697/w/keep/; Scout699 continues)
- OWNER DECISION: `Barrel_Side_0043abd0` and `unknown_453900` returning Matrix3D under RA2_BUILDING_BARREL_MATRIX_VALUE stay as landed. RA2_COORD_TPOINT3D stays out of the Building population: check_plans gave 206/208 (Deconstruction 99.79, one local away; Docking 97.53, X-sum tie at 0x131 and 0x177, not T phase).
- Barrel 0x43B7E0 97.97. Editor_Draw_It 96.10. Missile 0x448400 full 99.77. Take_Damage 0x43EE70 81.11. Cloak 98.31 blocked on Docking. Not reached: Mission_Attack 0x446920, Captured 0x444660, Mark 0x43BFC0.

## codex3 r289-v3 (2026-11-04; Queue_AI_Multiplayer 0x623B00 3,388 B)
- OWNER DECISION: zero-credit takeover of the 1-byte row 0x624840 from population-3817 as the compiler's `_$E79` is approved, the same class as Scout679's and Scout680's atexit moves.
- Queue_AI 0x623770 can land next: it was waiting on this row.
- OWNER DECISION (r290): zero-credit takeover of Next 0x62E9E0 from population-42 as QueueClass<EventClass,128>::Next, and QAM file-static under RA2_QUEUE_STATICS, are approved; same ABI and mangling, all accepted Queue rows exact, full build exact.

## Scout699 (2026-11-04, closed; IonBlastClass Draw_It 0x521CE0 711+9 B, undrafted TibSun twin; drafts build/class-work/Scout699/w/keep/; Scout700 continues)
- OWNER DECISION: `short *pixel = dptr;` stays as landed (a code-free local that splits web weight). 0x43DC50 is not a row: it is interior to Unlimbo 0x43D3A0.
- Barrel 0x43B7E0 99.13 (bar_9913.cpp, overlay hb/ with signed Facing union, no probe or check yet; file-local XY_0043b7e0 needs a ruling). One_Time 0x521A90 93.29 (ot3.cpp shape 99.36). Captured 0x444660 78.23 (cap.cpp; `#pragma auto_inline(off)` must go). Mission_Attack 0x446920 81.79 (blocked on FP spills). Mark 0x43BFC0 72.36. Take_Damage 0x43EE70 81.11.

## Scout698 (2026-11-04, closed; 0 B; drafts build/class-work/Scout698/w/keep/, NOTES.md; Scout701 has one more attempt)
- Dropship 0x4A6B90 99.83 (ds_n10_9990_probes.cpp 99.90 with dead locals, not landable). The three sum sites move only with statements that produce a CSE or IV temp, like a hidden counter. peer 99.85, OnUserList 99.73, Session ctor 99.72 unchanged.

## Scout700 (2026-11-04, closed; 1,483 B: Cell_Render_Rect 0x4752B0, Draw_Shadow_Cast 0x4755D0, Draw_It 0x475680, Occupy_Down 0x473B30; drafts build/class-work/Scout700/w/keep/, LIST.md 511 rows; Scout702 continues)
- OWNER DECISION: the guarded CELL_DECLARE_DRAW_IT block and Fetch_Icon's `count` locals stay as landed. 0x474260 Draw_Shroud_Or_Fog_Shape looks like original inline asm (ebp frame, hand loops comparing a global dword; inferred): treat it as a handwritten-ledger candidate, do not draft it.
- 0x6A89B0 is the tail of 0x6A88A0. 0x6C9DF0 and 0x6A88A0 have pass-5 sizes far too small. Clear_Icon 0x4767A0 79.05. Laser_Zap 0x6C9DF0 71.54. Grant 0x69CCF0 89.32. Reduce_Tiberium 0x475DB0 76.24. 0x6A88A0 55.76.

## Scout702 (2026-11-04, closed; 1,796 B: On_Bridge_Collapse 0x47C930, Draw_Overlay 0x4749C0; drafts build/class-work/Scout702/w/; Scout703 continues)
- OWNER DECISION: RA2_IS_MOVING_HERE_VALUE, RA2_SHIP_MOVE_TO_VALUE across the Cell population, CellClass +0x68 as a real `Rect unknown_68` (TibSun LastBridgeDrawRect), the file-local externs in 0x4749C0, and `is_foot`, `flat` stay. Reconcile 0xA52EB0 with unknown_globals.hpp later.
- Kill_Illegal_Occupiers 0x47CC10 84.64. Redraw_Veins 0x47A7A0 83.60. Spread_Tiberium 0x478A40 85.84 (one X-sum tie). Techno 0x6D65B0 87.83, shape 100 (frame 8 B short). Laser_Zap 71.54. Draw_Placement_Cursor 67.85. Make_Closest 0x622290 53.96. Not reached: Radar 0x634310, Team 0x6BE010, 0x5689D0, 0x6D0DC0.

## Scout703 (2026-11-04, closed; Spread_Tiberium 0x478A40 352 B; drafts build/class-work/Scout703/w/keep/; Scout704 continues)
- OWNER DECISION: the four plain named locals in 0x478A40 (`overlay`, `count`, `facing`, `amount`) stay: used locals, T phase demands the count.
- Can_Enter_Cell 0x703040 (2,952 B) 94.91, shape 99.32 (sy3.cpp, overlay h/shared/techno.hpp; a vptr reload at 0x9EF; named index flips this/cell). RTacticalClass::Action 0x62FE30 (1,225+7 B with a byte table) 96.92 (rg5.cpp). Render_Radar 0x633210 43.42. Radar 0x634310 is not a row (inside 0x6340F0). Techno 0x6D0DC0 has no twin; its body runs across false row 0x6D10BD. Undrafted: Fire_At 0x6CA890 (6,019 B), Unit slot 310 0x6FF690, Tunnel 0x6FAA30.

## Scout701 (2026-11-04, closed; UnVQ2_C0_4x4_TRANS 0x77D940 1,101 B from codex1's r1039 draft, as a new one-row population; Dropship PARKED)
- OWNER DECISION: the one-row population stands; moving 0x77E1A0/0x77E5B0 into that unit is a later step if the TU split is confirmed.
- Dropship 0x4A6B90 parked at 99.83 (Scout701 w/d3.cpp, w/s2.cpp; 99.90 only with dead constants). Resume: explain why the original caches screen_origin.Y in edi and zero in ebx at 0x2096. TibSun does have dropship.cpp. `Read_Dropship_Clock` has no natural reason. Session 99.72, Locale 98.20, Get_Obstacle 97.38, Build_Schemes 95.82, ServerWait 96.21 parked.

## Scout704 (2026-11-04, closed; Can_Enter_Cell 0x703040 2,952 B; drafts build/class-work/Scout704/w/keep/; Scout706 continues)
- OWNER DECISION: `(otype = occupant->Class_Of())->unknown_1fd`, `int &tech = techface` and `contact` stay as landed: live source, each needed for exactness.
- RTactical Action 0x62FE30 97.18 (ra1_9718.cpp). Techno Fire_At 0x6CA890 (6,019 B) 70.37, frame 0xA4 (fb3_7037_frame.cpp). Unit slot 310 0x6FF690, Tunnel 0x6FAA30, slot 28 0x703BD0 undrafted.

## Scout705 (2026-11-04, closed; Update_Present_Super_Weapons 0x4F4B20 646 B; drafts build/class-work/Scout705/w/keep/; Scout707 continues)
- OWNER DECISION: the `on` and `alive` locals stay as landed (used, emit no extra code, not in TibSun). Rename unknown_func_4f4b20 pending.
- AI_Build_Defense 0x4F1190 (3,264 B to 0x4F1E50, TibSun house.cpp:7840) undrafted; listing w/keep/abd.dis. Team GatherAtEnemy 0x6BDAA0 98.70, shape 100 (gx1.cpp; three frame lines). Expert_AI 0x4E8990 77.89 (expert_7789.cpp; constant webs). Random_Cell_In_Zone 0x4ECA50 52.70, jump table unbound. GScreen Get_Input 0x4E09D0 82.81. AI_Building 99.42, Mech 79.76 unchanged.
- 0x4EEE10 and 0x4EF303 are interior to 0x4EECB0 (2,276 B, RA2-only, no twin). Team, Script, Trigger, Tag and TaskForce have no other unrecovered rows in the ranges checked, apart from Team 0x6BE010.

## Scout706 (2026-11-04, closed; 0 B; drafts build/class-work/Scout706/w/keep/, NOTES.md; Scout708 continues)
- Techno Fire_At 0x6CA890 86.42, frame right, 18 hunks (gk_a_best_score.cpp; no overlay; ga_a_probe_9127.cpp is a probe). Left: sound site `TypeList::Pick` ebx contest, scheduling ties at 0x231, 0x41e, 0x5cf, 0x6ab, 0x11ea, CDTimer temp [a4] vs [30]. The bullet.hpp Set_Yaw/Set_Pitch variant is not clean, so the file-local helpers stay and are flagged. Action 0x62FE30 97.18 unchanged.

## Scout707 (2026-11-04, closed; AI_Build_Defense 0x4F1190 3,264 B and the Update_Present_Super_Weapons rename; drafts build/class-work/Scout707/w/keep/; Scout709 continues)
- OWNER DECISION: `int const &lowest = best_value` and both `dy` locals stay as landed. `Dir_To_4` is TibSun's As_Dir4 and can move to facing.hpp. Row 0x4F2330 is a seed FUN_ that could be taken over at zero credit.
- Team 0x6BDAA0 98.70. Expert_AI 78.95. Get_Input 82.81. Bounce AI 0x4370E0 93.05 (ba_9305.cpp; frame 4 B short, one add destination). Next unclaimed: Particle 0x608BB0, 0x609540.

## Scout708 (2026-11-04, closed; Unit What_Action 0x703BD0 1,559 B; drafts build/class-work/Scout708/w/keep/; Scout710 continues)
- OWNER DECISION: `Land_Type_00703bd0` and `UnknownBuildingView_00703bd0` stay as landed.
- Fire_At 0x6CA890 83.80, shape 99.83, 8 hunks (g5_8380_h8.cpp); best raw 87.06 (g2_8706_h15.cpp). Building and bolt arms evict `weapon` alternately. @refs unaudited. Desired_Load_Dir 0x704730 78.93. Tunnel 0x6FAA30 45.37. Mission_Attack: the float Length mechanism does not explain its spills (80.68 at most; temps, not a struct). Undrafted: 0x6FF690, 0x701580 (4,128 B), 0x7025A0 (2,496 B).

## Scout710 (2026-11-04, closed; 0 B; drafts build/class-work/Scout710/w/keep/, NOTES.md)
- Unit Draw_It slot 67 0x700E70 (1,328 B) 92.87, shape 100 (u67_a_9287.cpp; frame 0x48 vs 0x40, radians and Move_Coord result share one slot). Do_MISSION_HARVEST slot 131 0x7025A0 (2,496 B) 91.66 (h1c_9166.cpp, overlay h/; 5 hunks; `FootClass::unknown_4cb830` takes bool arg2 if it lands; recheck slot 87 0x7072D0 too). Desired_Load_Dir 78.93. Tunnel 45.37, Fire_At 87.06 parked. 0x707F60 to 0x709790 look like one function of about 6 KB with a broken bound.
- Owner tool note: accept.sh now stops on any `"error"` in the accept log. Before this, a composite pass could succeed while a later pass refused a new row (codex1 r1077, commits 71c082a8e and e5841bccd landed no bytes).

## Scout709 (2026-11-04, closed; Particle Smoke AI 0x608BB0 1,601 B; drafts build/class-work/Scout709/w/keep/; Scout712 continues)
- OWNER DECISION: `Bridge_Height` and `double gravity` stay as landed. If Bounce lands, move Slope_Vector and Bridge_Height to a shared header rather than duplicating them.
- Bounce AI 0x4370E0 99.55, shape 100 (ba3_9955.cpp; one line `fld [esi+0x2c]` vs `fld [ebx+8]`). Spark particle 0x609540 66.45. Spark system AI 0x60B670 86.56. SpotLight Draw 0x5DDB90 60.23 (ld1.cpp).

## Scout711 (2026-11-04, closed; 2,882 B over four rounds: DirectDraw setup and fade 0x4955D0-0x495C90, OwnerDraw sidebar placement rows; drafts build/class-work/Scout711/w/keep/; Scout713 continues)
- OWNER DECISION: DIRECTDRAW_DECLARE_MODE_METHODS, RA2_PALETTE_CONSTRUCTORS, shared/ddraw_result.hpp, shared/owner_draw_sidebar.hpp, `area2`, `int left`, `box` and the fade's `PaletteClass original; memcpy` stay as landed. Names Fade_Palette_To, Get_Video_Memory and Sidebar_* are hypotheses.
- Preferred Type classes have no undrafted rows of 200 B or more. 0x5E8C50 74.32. RadSite 0x637A80 96.85, shape 100 (u637a80.cpp; frame slots). 0x5CB170 29.96. Next: EnumChild callback 0x5E9BB0 (real body 845 B, needs body_bytes and bound_evidence; calls 0x5E9410, 1,938 B). False rows: 0x68FEE0, 0x5E9C9C; 0x5ECF40 and 0x663FE0 look like mid-body pieces.

## Scout712 (2026-11-04, closed; 0 B; drafts build/class-work/Scout712/w/keep/, gr.py greedy toggle search)
- Barrel 0x43B7E0 99.42 (bar_9942_z.cpp; 2 lines at 0x1C3). Bounce 99.55. Team 0x6BDAA0 98.76. SpotLight 0x5DDB90 66.98, frame right. Spark rows, Missile, Unit Draw_It unchanged. These are spent register and slot ties; revisit only with a new mechanism.

## Scout713 (2026-11-05, closed; 1,308 B: EnumChild callback 0x5E9BB0, 0x5E8C50; drafts build/class-work/Scout713/w/keep/; Scout716 continues)
- OWNER DECISION: `Is_Placed_Control`, `Adjust_Control` and `Is_Lobby_Control` stay as landed. Bucket_Index binds by @ref to 0x602020, where the accepted row is named Key_Hash: reconcile later.
- 0x5E9410 (1,938 B) 99.79, shape 100 (e9410_9979.cpp; one compare operand order at +0x765).

## Scout714 (2026-11-05, closed; Do_MISSION_UNLOAD 0x701580 4,124 B; drafts build/class-work/Scout714/w/; Scout715 continues)
- OWNER DECISION: `current_dir`, `delay`, the early `attempt`, `CoordStruct &o`, and the duplicated `return Control()->Normal_Delay()...` stay as landed.
- Plan_Route 0x707F60 (6,185+7 B) 90.43 with 6 dead phase probes (tk_6.cpp, not landable). Draw_Voxel 0x6FF690 has no local draft.
- Host note: Wine wedged and the Mac hung on 2026-11-05 about 00:35Z; a reboot cleared it. accept.sh had been choosing local Wine for any plan containing the separate_units key, even when false: fixed.

## Scout716 (2026-11-05, closed; 1,244 B: Subclass_Dialog 0x5ECC90, Set_Paint_Disabled 0x5ECF40; drafts build/class-work/Scout716/w/keep/; Scout717 continues)
- OWNER DECISION: RA2_WOL_DICTIONARY_WLIB_STATEMENTS, `Set_Wide_Text_600510` and removing Get_Minimum_Size stay. campaign_score.hpp declares 0x5ECF40 void, the real return is BOOL: fix when next touched.
- InitializeCtrl 0x5ED180 (2,462+2 B) 93.66 clean, shape 100 with probes (ed180_t1_probe100.cpp, overlay keep/h2/, OwnerDraw_unknown_5de880_true_order.cpp; about 8 dead locals' worth of budget before the third Add). 0x5E9410 99.79 spent. RadSite 0x637A80 97.25, 0x637DC0 96.90 (one slot tie). 0x6014E0 52 (needs inline operator=).

## Scout715 (2026-11-05, closed; 0 B; drafts build/class-work/Scout715/w/keep/; Scout718 continues)
- Plan_Route 0x707F60 parked: 99.90 with probes (best_9990_probes.cpp), clean about 91.8 (cl.cpp). The legs.Add and unknown_478.Add mix by site has no natural explanation; the Count-store order at 0x600 and 0x15FF never appeared in 400+ variants.
- Super Place 0x69D850 (4,388 B) 78.46, shape 96.91 (place_vd_7846.cpp, overlay h5/; `Chrono_Place_Anim`, `Above_Five` are hypotheses; com_ptr.hpp Assign_Held unprobed).

## Scout717 and Scout718 (2026-11-05; Scout717 InitializeCtrl 0x5ED180, WolDictionary Add 0x6014E0, Remove 0x601C50; Scout718 Infantry Assign_Destination 0x501CE0 from a codex3 draft)
- OWNER DECISION: RA2_CELL_FROM_COORD_AS_CELL and RA2_INFANTRY_COMIP_PERSIST stay in row 0x4FF450. `As_Unit` and `is_jumpjet` stay. `operator&` in infantry_locomotion_ptr.hpp stays. Try the comip levels in shared com_ptr.hpp on Super Place next.
- Techno Get_Z_Adjust 0x6CFEA0 80.37 (z1.cpp; twin techno.cpp:5687; three rock arms merge in ours). JumpJet_To_Walk 0x508AB0 69.35. 0x5025C0 not attempted.

## Scout717 (2026-11-05, closed; 4,274 B: InitializeCtrl 0x5ED180, Add 0x6014E0, Remove 0x601C50, 0x5E1640; drafts build/class-work/Scout717/w/keep/; Scout720 continues)
- UnknownControlIndex::Shrink duplicates WolDictionary::Shrink_Table over the same object, bound by @ref: reconcile later, with the 0x6027E0 forwarding specialization. Pending rename: 0x5ED180 to InitializeCtrl. `Is_Listed_Kind_5e8590` is a hypothesis.
- Draw_Dialog_Back 0x5FEE70 84.63 (fee70_8463.cpp, overlay keep/h5; `Find_Record` is flagged). 0x5E8130 about 41 (e8130_m9.cpp). 0x5FE9B0 22.54. Not reached: 0x5FEB60, 0x5EB490, 0x5EBA80, 0x5E7EB0. Predicate 0x5E0DA0 looks like the same takeover for the Control_* rows.

## Scout719 (2026-11-05, closed; 0 B; drafts build/class-work/Scout719/w/keep/; Super Place PARKED after two lanes)
- Super Place 0x69D850 78.46. Comip levels did not help (77.09). Two 12-byte temps must stay unshared at depth 1 yet out of line, which budget does not explain; `Chrono_Place_Anim` looks suspect.
- Infantry Tunnel_AI 0x5025C0 60.32 (tunnel_ai_t4_6032.cpp; twin infantry.cpp:1255; Move_Coord must leave row 0x504BC0; Tube_* helpers need a ruling). Tunnel Stop_Moving 0x6EFDE0 85.71, shape 95.80, frame only.

## Scout720 (2026-11-05, closed; 3,749 B: EnumChild callback 0x5E4780, Draw_Dialog_Back 0x5FEE70; drafts build/class-work/Scout720/w/keep/; Scout722 continues)
- OWNER DECISION: `Kind_Of`, `Is_Option_Kind`, `Is_Kind_103`, `Is_Kind_108`, `Is_Rail_ID`, `Is_Owner_Button`, `Is_Free_Record`, `Lookup` and the `found` reference stay as landed. Reconcile the 0x5E0DA0 binding later: Is_Listed_Kind_5e0da0 vs the seed symbol.
- 0x5E7EB0 89.55, shape 100 (frame 8 vs 0xC). 0x5E8720 53.29. 0x5FEB60 55.56. 0x5E8130 31.24 at best (corrected imports: GetTickCount 0x79A0CC, SetTimer 0x79A4D4). 0x5E0DA0 is `bool __fastcall f(int kind)`; defined in the unit it inlines into 0x5E9410, which calls it.

## Scout721 (2026-11-05, closed; Techno line with end markers 0x6D0510 1,151 B; drafts build/class-work/Scout721/w/keep/, overlay keep/h; Scout723 continues)
- OWNER DECISION: `Moved_Rect` and the spelled-out pixel stay as landed. Rename 0x6D0510 and 0x6D0990 and make arg8/arg9 bool when convenient (needs FootClass slot 243 too). Do not land the stage.hpp overlay until the Anim and Factory 0x423F60 sites are checked.
- Draw_Action_Line 0x4CAB90 82.25, shape 100 (frame slots). Predict_Target_Coord 0x6D65B0 87.83, shape 100 (frame 8 B short). Rock slot 223 0x6D5F40 64.37, shape 99.77 (frame 8 short). 0x6D0990 46.96 with probes. NoInit 0x6C1F10 65.78 clean. Not reached: 0x6CA340 96.08, Scatter 0x504120 94.14, 0x6C89C0 90.31.

## Scout722 (2026-11-05, closed; ODRemoveFromDict 0x5EDD30 548 B; drafts build/class-work/Scout722/w/keep/; Scout724 continues)
- 0x5EB490 and 0x5EBA80 are not rows: both are interior to 0x5EAD20, a 7,648 B window procedure (likely ComboDropWinCtrlProc). 0x5FFB00 Default_Dialog_Proc (1,488 B, ownrdraw.cpp:6764) 66.88 clean (ffb00_ffc_6688.cpp with invented helpers). 0x5E7EB0 89.55. 0x5E8720 53.29.
- 0x5EDD30 compiles only in the joined unit (uses declarations from row 0x5EDB20's file).

## Scout724 (2026-11-05, closed; 0 B; drafts build/class-work/Scout724/w/keep/; Scout725 continues)
- ComboDrop 0x5EAD20: body 7,636 B + 12 pad to 0x5ECAF4 (independent decode, no tables); twin TibSun ComboDropWinCtrlProc; bogus rows 0x5EB490, 0x5EBA80 retire through the plan. 64.02, shape 96.80 (ead20_e3_6402.cpp, overlay keep/h, keep/rd35.cpp). Frame 0x380 vs 0x37C, zero webs, blend loop registers. Its teardown is row 0x5EDD30 inlined, so 0x601950 and 0x601C50 must become inline, landing as one round with ComboDrop; rd35 is 89.02 and needs about one more statement of IL.

## Scout723 (2026-11-05, closed; 906 B: aim point 0x6D65B0, rad beams 0x6CA340; drafts build/class-work/Scout723/w/keep/; Scout726 continues)
- OWNER DECISION: file-local Move_Coord in 0x6D65B0 and `Cell offset(ox, spread); offset.Y *= y;` in 0x6CA340 stay as landed (flagged, no dead stores).
- Draw_Action_Line 0x4CAB90 92.49, shape 100 (dal_j0_9249.cpp; one slot flip; `Clipped_Fill` would be new). Draw_Voxel 0x6FF690 52.54 (dv_h_5091_shape8537.cpp; cache lookup must inline at the first site). Rock 0x6D5F40 64.37. Area_Modify 96.38 flat.

## Scout725 (2026-11-05, closed; 0 B; drafts build/class-work/Scout725/w/keep/; Scout727 continues)
- ComboDrop 0x5EAD20 87.20, shape 99.12, frame right, calls 165/165 (e10_8743.cpp, overlay w/keep/h, rows r601950s, r601c50i, rd35, r5ded60n). Left: row loop 0x6EE-0x977 register roles, arm 1 Shrink, frame order above 0xAC, case 0x7E8. No check_plans yet; new Set_Wide_Text and remove_node forms unchecked in 0x5DEE00, 0x5ED180, 0x5ECC90, 0x5ECF40, 0x6005C0. `Get_Item_Text`, `UnknownScrollInfo`, `UnknownListItem` are invented names.
- Send_Statistics_Packet 0x698D00 (5,136 B) landed by Scout726 r1.

## Scout726 (2026-11-05, closed; 5,136 B: Send_Statistics_Packet 0x698D00; drafts build/class-work/Scout726/w/keep/; Scout728 continues)
- OWNER DECISION: file-local TRACKER and UNIT_TOTALS macros, the UnitTrackerClass cast of HouseClass's UnknownHouseTracker members, `int count`, `char digit` and the RA2_STATS_UNIT guard stay as landed. Unknown_00698D00 keeps its symbol until a rename.
- ScoreClass::Presentation 0x663FE0 (7,782 B) landed by Scout728 r1.
- build/class-work/Scout726/LIST.md covers 172 rows; gaps.py lists accepted-coverage gaps, which find real functions behind short rows. Undrafted: Fly 0x4BCD50 and 0x4BE720, Wait_For_Players 0x624C10, Queue 0x629290, Tactical 0x6A93F0, Cell 0x47E2C0, Fogged 0x4C1010, WOL 0x759E20, 0x7540A0, 0x7459A0, Planning 0x6182F0, 0x618C00.

## Scout728 (2026-11-05, closed; 7,782 B: ScoreClass::Presentation 0x663FE0; drafts build/class-work/Scout728/w/keep/; Scout729 continues)
- OWNER DECISION: Wait_For_Print as a plain inline ScoreClass member (hypothesis; TibSun has __forceinline), file-local ScoreSoundClass ctor and dtor, Open_Named, Fetch_Text and macros PRINT, WAIT, LOAD, WIPE, FETCH stay as landed. Rows 0x668280 and 0x6682B0 stay in their population.
- Wait_For_Players 0x624C10 (5,519 B) landed by Scout729 r1.

## Scout727 (2026-11-05, closed; 0 B; drafts build/class-work/Scout727/w/keep/; Scout730 continues)
- OWNER DECISION: RA2_COMBO_DROP_UNIT is acceptable in row 0x5DE660 alongside the RA2_OWNERDRAW_* defines. All new header declarations sit under it because any added declaration moved Print_CRCs.
- ComboDrop 0x5EAD20 (7,636 B) landed by Scout730 r1.

## Scout730 (2026-11-05, closed; 7,636 B: ComboDrop 0x5EAD20, 86.77 to exact in 55 minutes; tools build/class-work/Scout730/fm.py, em.py, rz.py)
- OWNER DECISION: function-scope `Rect fill;`, non-escaped `Rect row` with block-local `Rect outer` in the scrollbar arm, `if (master ? master->alternate_cd : false)` in the first fill arm only, `case 0xf` last in the source, text_rect order top, left, right, bottom, and invented names Get_Item_Text, UnknownScrollInfo, UnknownListItem stay as landed. The inline budget here is tight: two extra dead locals moved a Bucket_Index site.
- Default_Dialog_Proc 0x5FFB00 scores 62.23 on top of r1 rows (ff.sh; below its recorded 66.88; inline-budget row). 0x5E5150 not reached.

## Scout729 (2026-11-05, closed; 5,568 B: Wait_For_Players 0x624C10, Delete 0x62EA00; Scout732 continues)
- OWNER DECISION: Wait_For_Players keeps its mixed names on the exit path (unknown_game_mode_a3d298 for Session.Type, unknown_session_a3d298.unknown_2ec[0x340] and [0x341]) and one-name enum MAX_EVENTS. No dead code. A rename that merges those names breaks the row; the natural cause is unknown, so any later real-type sweep must find an equivalent location count. Print_CRCs tolerates one more declaration, not two.
- Fly Movement_AI 0x4BCD50: no draft; field map, RA2 differences and resume steps in build/class-work/Scout729/NOTES.md. Refrozen duplicate at build/class-work/Scout729/x/r1_refreeze_not_landed.
- Reference table: 19 population files map __imp__PostMessageA@16 to 0x79A4A0, SendMessageA's slot; 281 others have the correct 0x79A470. Wait_For_Players overrides it with a local @ref. Deferred: correct the 19 rows and the source of the value, under a full build.

## Scout731 (2026-11-05, closed; 0 B; drafts and NOTES.md in build/class-work/Scout731/w/keep/; generic harness rows.py, s.py, mk.py, cmpd.py, fa.py, fm.py)
- These rows look spent without a new mechanism; none beat its previous best. Dropship 0x4A6B90 99.83 (ds_c4.cpp): 3 sum orders and reload 0x1508, no frame fault. Plan_Route 0x707F60 91.78 clean, 99.90 with probes (pr_cl.cpp, pr_b.cpp): scheduler refuses to hoist the Vector load over the Count store at 0x600 and 0x15FF. Bounce 0x4370E0 99.55 (bn.cpp): only the gravity statements flip ebp/ebx; fcomp constant address at 0x589 differs, check @refs. Barrel 0x43B7E0 99.42 (bar.cpp): first return looks like a tail-duplicated join block. Fire_At 0x6CA890 83.80, shape 99.83 (fg5.cpp): weapon home contest, order velocity 0x40, fire_coord 0x58, pitch 0x64, weapon 0x68.
- OWNER DECISION: 0x5E9410 (1,938 B) stays parked at 99.79. It reaches 100 only with two dead `if (kind == C) { x = x; }` writes (e9_100_selfassign_probe.cpp), which are dead code and are not delivered. It lands if a natural source for those writes is found.

## Scout732 (2026-11-05, closed; 3,783 B: Fly Movement_AI 0x4BCD50; drafts build/class-work/Scout732/w/keep/; Scout734 continues)
- OWNER DECISION: RA2_MAP_EDGE_CELL guarding Unknown_00547F30 in map_view.hpp (Fly unit only), UnknownFlyControlPtr and the unit-local helipad views stay as landed. Release_Held 0x4BFBC0 keeps its `#pragma auto_inline(off)`, though Movement_AI's Release calls expand in place, so that pragma may stand in for a budget effect.
- Fly Nearing_Target 0x4BE720 (1,633 B): 80.50, loose 89.04, shape 98.16, 514/517 (nt_n3c.cpp). Frame 0x34 vs 0x2C: original keeps aim X in ebx, Y and Z in the home at 0x20, with a dead Z store, and its Point2D difference overlaps aim. Next: a scoped inline that owns aim. Rebuild popf.json, drop the landed FLX rows from n.sh and fb.sh, and h/shared is no longer needed.
- Queue 0x629290, WOL 0x7540A0 not reached.

## Scout734 (2026-11-05, closed; 3,048 B: Queue 0x629290, RA2 only; drafts build/class-work/Scout734/w/keep/; Scout735 continues)
- OWNER DECISION: `if (estimate > range && range > 0) found = false;` stays in Queue 0x629290. It folds away late, but the binary computes MAX+3, stores it and ignores it, and only a late-removed compare with two uses keeps that store, so some such construct existed; the exact expression is a guess. This differs from 0x5E9410, where the probe explains no visible output, which stays undelivered. The rule: a dead construct is acceptable only where it accounts for bytes in the target, and it is flagged.
- OWNER DECISION: the 6-entry named-constants enum and the row-local DynamicVectorClass ctor, both Clears and the VectorClass dtor stay. Enum sizes 4 to 7 keep Print_CRCs at 100, 3 fails; any later Queue row placed before Print_CRCs must re-measure.
- WOL 0x7540A0 (3,948 B code + jump table and byte index to 0x755067 + 8 pad, 4,048 B extent): 89.83, loose 90.06, shape 98.65 (a8983.cpp; pop_wa.json, anchor 0x753370; no catalog row, plan needs body_bytes, bound_evidence, symbol). Left: frame slots (105 esp lines), byte store order at 0xC02; target slot map in NOTES.md.
- Nearing_Target, Planning 0x6182F0, 0x618C00, Fogged 0x4C1010 not reached.

## Scout733 (2026-11-05, closed; 1,652 B: WDTMap.ini builder 0x72A880; drafts and tools build/class-work/Scout733/; Scout736 continues)
- OWNER DECISION: file-local To_Point(Point2D by value), block-scoped `reset` cursor and symbol unknown_write_wdtmap_ini_72a880 stay as landed. The VectorCursor virtual-operator form stays guarded until the WDTSel rows confirm it, then unify.
- Read_PCX_File 0x60D110: still 89.68 (Scout611/w/pcx_best_89.68.cpp); a trailing `pic->Unlock()` after the chain tail-duplicates and gives the reload but costs pic its esi (pcx_p2_trailing_unlock.cpp 67.70). No path to 100 seen.
- 0x5CDF00 not attempted (overlay far behind HEAD; needs 0x5CEA30 moved). WOL 0x7459A0 read only: fragile population-4058, new dialog class at vtable 0x7AF94C, about 40 calls. WOL 0x759E20: no twin for the quick-match part. Cell 0x47E2C0 not read; the span holds three rets.

## Scout735 (2026-11-05, closed; 5,673 B: Wonline_Account_Dialog 0x7540A0, Fly Nearing_Target 0x4BE720; drafts build/class-work/Scout735/w/keep/; Scout737 continues)
- Planning 0x6182F0 (2,230 B): 27.78, shape 71.59 (pd2778.cpp, X='61a6a0=w/keep/tl8571.cpp'). Its repeated blocks are inlined rows Planning_Draw_Dot, Planning_Draw_Midpoint, Planning_Draw_Thick_Line(3); depth-2 Centered_Rect, 0x47D040, 0x47D060, 0x42BCD0 stay out of line. Thick_Line 0x61A6A0 was the blocker; landed by Scout737.
- Fogged Draw_Fogged_Objects 0x4C1010 (2,711 B): 35.19, shape 82.86 (fo3519.cpp, overlay hf/shared/map_cell.hpp). Frame 0x130 vs 0x144. No catalog row; bound needs an independent check. Needs typed members in map_cell.hpp, so a shared-header round with fragile_probe.
- Symbol unknown_4be720 can take its rename later. Lane scratch x/fa/tmp left after a refused removal.

## Scout736 (2026-11-05, closed; 3,443 B over five rounds: WDTSel Show_State 0x72E780, Selection ctor 0x72D560, Hover 0x72E650, Click 0x72E430, GraphicMenu Set_Item_Visible 0x4DE960; WDTSel.cpp complete; NOTES and gaps2.py, hid.py in build/class-work/Scout736/)
- OWNER DECISION: Hover's `true ? TheMap->Get_Territory(x) : rc_ptr<Territory>()` stays. It is dead but accounts for the zeroed construction flag and copy visible in the target (plain form 39.22), so it meets the Scout734 rule.
- OWNER DECISION: single-call inline wrappers Walk_Territories and Hover_At stay; each explains an out-of-line call in the target, the real level may differ. `#pragma auto_inline(off)` on Click stays, in line with 41 existing files; without it Choose_Territory inlines Click (51.50). Show_State's Get_Filename versus ->Name inconsistency is forced by budget. WDT_SELECTION_ACCESSORS and VECTOR_CURSOR_VIRTUAL_OPERATORS (population-3827, 3398) stay guarded; do not unify yet.
- Not tried: MapSizeGameOption::Describe 0x728AB0 (77 B), WDTState() 0x72BEF0 (36 B). Holes of 1 KB or more not named elsewhere are in x/gaps.txt; Scout738 takes the MapClass and WOL ones.

## Scout737 (2026-11-05, closed; 626 B: Thick_Line 0x61A6A0, Dashed 0x61A6F0, Midpoint_Shape 0x61A3C0; NOTES in build/class-work/Scout737/; Scout739 continues)
- OWNER DECISION: `Point2D point(left, top);` in 0x61A3C0 stays: a dead store accounting for two stores visible at 0x61A4FE and 0x61A502. Unit-local inline Point2D::Length in row 0x61A2F0 (`int x = X; int y = Y;`) stays; not reconciled with row 0x47D060.
- Planning_Draw_Techno 0x6182F0 (2,230 B) landed by Scout739 r1. 0x618C00 undrafted, 0x619420 and 0x619870 not rescored, Fogged 0x4C1010 not reached.

## Scout738 (2026-11-05, closed; 0 B; NOTES, drafts and sc.sh, nd.py, sm.py in build/class-work/Scout738/; Scout740 continues)
- OWNER DECISION: Set_Map_Dimensions lands as a single-row unit with a guarded RA2_CELL_FULL_ASSIGN in cell_class.hpp, restating rows 0x548070, 0x54AAB0 and 0x55A550 as inline definitions, if check_plans accepts a one-row unit. Population-3967's rows read unknown_140 and unknown_12c as whole ints, which rules out its implicit op=. `unsigned :32` at +0x144 is a hypothesis; only the size is evidenced.
- MapClass slot 28 Set_Map_Dimensions 0x5484E0 (5,322 B, ret 0x10 at 0x5499B4, 3 nops): 80.25, shape 98.84, 1420/1421 (w/t3.cpp, overlay hB/). Roots: new's result in ebp vs store-and-reload, i and y swapped edi/ebp, last Cell op- computes Y first.
- MapClass Zone_Span 0x54F250 (1,386 B, ret 0xC at 0x54F7B7, 6 nops): 33.54, shape 96.54 (w/z10.cpp, overlay hZ/), mostly register colour. Add_Object overload needs a shared-header round.
- unknown_undo_commit 0x6863E0: 56.38, shape 90.21 (w/u13.cpp). Row 0x6850B0 must expand inline; `mov dl,..; test dl,dl` flag reads unexplained.
- Split by decode, not started: Undo 0x686610 587 B, 0x686863 390 B, 0x6869F0 669 B, 0x685290, 0x685600 (model 0x686C90). WOL 0x742FD0 1,857 B, 0x743720 2,404 B, 0x75F530 1,165 B, 0x75F9C1 196 B, 0x760853 539 B, 0x760B9F 37 B. 0x7469C0 looks like one 7,172 B dialog proc.

## Scout739 (2026-11-05, closed; 4,306 B: Planning_Draw_Techno 0x6182F0, twin 0x618C00; NOTES and tools in build/class-work/Scout739/; Scout741 continues)
- OWNER DECISION: file-local Planning_Owner_House_Color, Planning_House_Pixel and Planning_Reached stay in 0x618C00; replace the two colour helpers through Adjusted_Pixel once PlanningNodeClass::Color 0x6125D0 is solved. `dot = dim;` (a real copy, removal drops to 59.51) and the bare scope block after `else if (!has_nodes) return;` stay.
- PlanningNodeClass::unknown_619420 (1,104 B): 25.00, first shape (w/n1.cpp, key n4): Coord, Member_Owner, Techno_Color must stay out of line. 0x619870 not rescored. Every `int unused` hit in src is an exact row, so those are zero-byte renames (Find_Movie_File, Unknown_006D8F60, Unknown_Select_Art 0x6F2400/20, Dialog_Template_Size, FUN_00681940). Nine by-value fastcall signatures in byvalue_fastcall.txt, callers unchecked.
- Scout737 s.py scored the ALL copy of a row, not the draft; row-key scores there are false, so Techno_Color tc5 was not row-exact.

## Scout740 (2026-11-05, closed; 2,075 B: Build_Deform_Grid 0x685290, Init_Deform_Grid_RMG 0x685600; NOTES and v.py, perm.py, perm2.py, sp.py in build/class-work/Scout740/; Scout742 continues)
- A one-row unit passes check_plans structurally for 0x5484E0, so the Scout738 decision stands. Set_Map_Dimensions 84.61, shape 99.47, 1420/1419 (keep/md1_8461.cpp, overlay hB), past its box. A hoisted `cellcount = 0` in both arms gives the colouring. Left: `cmp esi,edi`, cellcount in [14] not [34], rect web in edi, `mov edx,1` at 0x702 and 0x847. keep/i3_probe.cpp is a probe, never delivered: an escaping `&cells` at the tail gives the first half byte for byte, so `cells = cells_base` is treated as a non-local copy, yet the second loop still hoists [48].
- Undo: Commit 0x6863E0 65.87 (w/cm3.cpp; returns bool while Generate_Hills declares void, so it needs a rename and a source change). Spread 0x686610 58.31 (w/sb1.cpp, w/sp2.cpp), Deform_RMG 0x6869F0 65.88 (w/df1.cpp), both: T keeps pos in memory homes and reloads after the inlined Add. Deform 0x686860 55.91 (w/dv1.cpp). 0x685AC0 (2,325 B) needs a bound and bogus row 0x68633A retired.
- r1 restates inline a function bound to 0x58DA10, which has no catalog row. fragile_probe reads `fail` sporadically even with an empty overlay, likely compile contention.

## Scout741 (2026-11-05, closed; 2,659 B: Planning_Draw_Node 0x619420, 0x619870, Draw_Remembered 0x618090, Fill_Node 0x619BD0; NOTES in build/class-work/Scout741/; Scout743 continues)
- OWNER DECISION: file-local level helpers Planning_No_Coord and Planning_Node_Color stay, on the s739-r2 precedent. Planning_Draw_Remembered's name and cdecl are hypotheses (caller Tactical 0x6A503A unrecovered; __fastcall scores the same). Fill_Marker_Colored and member unknown_619870 are unused declarations to drop in a later header round.
- The __fastcall list-order sweep is closed with zero gain outside Planning: every by-value signature already has the listed order, with accepted callers proving it.
- Fogged 0x4C1010: 50.26, shape 89.77 (w/fo_5026.cpp, overlay hf). Frame 0x12C vs 0x144; ctor 0x41B630 in Coord_Whole must refuse, which took only about 75-80 extra sites. Independent bound still needed.
- Branch_Color 0x6127E0 95.34, Loop_Color 0x6129B0 92.95, 0x616A50 77.83 (one `js` for `jl`), 0x617AF0 90.00, Node_At 0x615D30 28.80 (w/ keys bcl, lc, ua, pu, nd).

## Scout742 (2026-11-05, closed; 5,045 B: all Undo rows, Commit_Deform_Grid 0x685AC0, UndoInfoStruct Resize 0x687030, 0x6871E0; NOTES in build/class-work/Scout742/; Scout744 continues)
- OWNER DECISION: unit macros RA2_UNDO_INFO_POINT, RA2_RECT_MINUS_INLINE, RA2_RECT_POINT_INLINE, RA2_CELL_LAT_BOOL, RA2_MAP_VIEW_56A870 stay in HeaderStatics_diagonal_init_00684d50.cpp. 0x471D10 returns bool only inside this unit; a global rename touches 86 population manifests, so it stays guarded until that row lands. Names Ripple_Deform_Points and Commit_Deform_Grid are TibSun hypotheses.
- Login_Wonline 0x742FD0 (1,857 B): 68.06 clean, shape 92.81 (keep/w742fd0_clean.cpp). Get 0x765E60 is out of line at the first three sites and inline at the last two: a pending-site effect flipping between 20 and 30 sites after the third Get. keep/w742fd0_probe30_DO_NOT_DELIVER.cpp reaches 92.74 with empty sites. 0x743720 (2,404 B) not drafted.
- Bounds corrected: Ripple 587 B, Deform_Cell 393 B, Deform_Cell_RMG 669 B, 0x685AC0 2,327 B. New declarations in vector_elements.hpp broke Print_CRCs and 0x4F1190 AI_Build_Defense, added to fragile_probe.

## Scout743 (2026-11-05, closed; 1,171 B: Planning_Execute 0x614BA0, Planning_Path_Add 0x616350; NOTES in build/class-work/Scout743/; Scout745 continues)
- OWNER DECISION, PROVISIONAL: Is_At 0x611310 carries four chained `CoordStruct const &` aliases that emit nothing, only to make VC6 refuse the row at the 0x2C site and expand it at 0x2A. No natural form reached that size (`here == coord` 84-89; three aliases behave the same; four give 100). This is budget padding, the weakest form in the tree; it landed before the ruling and is exact, so it stays until a natural form is found. Execute and Path_Add depend on it. From this lane on, alias chains, empty sites and purposeless locals are not delivered.
- Planning_Restart_House 0x614850: not a row yet, body lives inline in Execute's file; 100.00 only with one extra /Ob2 site, 37.75 without (w/rh0.cpp).
- Branch_Color 0x6127E0 95.34 and Loop_Color 0x6129B0 92.95: owner is dead by the second instruction, so "live past the read" cannot be a later use. 0x616A50 77.83: the `test` may need a label when the js peephole runs. Planning_Path_Append 0x6165A0 49.28 (w/pp0.cpp). 0x617AF0 90.00, Node_At 0x615D30 28.80 not reached. Color 0x6125D0 is accepted, so dropping its pragma has no bytes.

## Scout744 (2026-11-05, closed; 0 B; drafts and NOTES in build/class-work/Scout744/; Scout746 continues)
- OWNER DECISION: wrappers that group real statements (Fetch_Server_List, Set_Login_Focus, Remember_Login) meet "wrappers with a purpose" even though the combination came from a scan (n7.py); they are level hypotheses, flagged. `~WolRegistryOptions() {}` stays out: its only evidence is budget.
- Login_Wonline 0x742FD0 (1,857 B) landed by Scout746 r1.
- WOL 0x7469C0: code 0x7469C0-0x748491 (6,866 B), last `ret 0x10` at 0x74848F, tables from 0x748494 and 0x7484DC; table end unmeasured. Not drafted. 0x743720 read only; it calls Login_Wonline and repeats the Close_Wonline_Wait sequence.

## Scout746 (2026-11-05, closed; 1,857 B: Login_Wonline 0x742FD0; NOTES in build/class-work/Scout746/; Scout747 continues)
- Join_WOL_Lobby 0x743720 (2,404 B) landed by Scout747 r1.
- 0x75F530, 0x75F9C1, 0x760853, 0x760B9F are one function, not four rows: CChatEventSink::OnChannelJoin, about 5,780 B, between OnChannelCreate and OnChannelLeave, with early `ret 0x10` at 0x75FA82 and 0x75FF8D; last ret still to measure. Earlier split entries are superseded.
- 0x7469C0 extent: 0x7469C0-0x7485C4, 7,172 B, 12 NOP to 0x7485D0; Scout747 holds it.

## Scout745 (2026-11-05, closed; 983 B: Planning_Order_Kind 0x615A80, Techno 0x615480, Hover 0x615C00, Selection_Kind 0x616B40; drafts and NOTES in build/class-work/Scout745/)
- Is_At 0x611310 remains provisional: `here = Coord(); return here == coord;` is row exact but drops Execute to 81.07.
- Parked: 0x617AF0 92.95 (pv3; Help(4) out of line, Help(3) expanded), 0x615DE0 81.32 (ss4), 0x6130B0 77.78 (tk3, ut3; needs a rename), 0x611BD0 67.87 (bd3), 0x614EC0 Add_Order 60.21 (ao9, env.sh; Add 0x61B300 needs spend, takeovers of 0x6159E0, 0x613C50), 0x617900 49.72, 0x617680 39.20. Rect family 0x616070, 0x616140, 0x615D30 at 78.43 (w/f6, cr1): only Coord still expands. Not attempted: 0x614010, 0x617340 (Point2D by value, needs a rename), 0x6165A0.
- Planning_Pick_Drawn is inline in guarded planning.hpp and row 0x616140 is still a hole, as with Restart_House. The h overlay's MouseClass view needs row 0x61A3C0's local class removed. Whether 0x61A8E0 is Is_Point_Within's COMDAT is untested.

## Scout748 (2026-11-05, closed; 0 B; drafts and NOTES in build/class-work/Scout748/; Scout749 continues)
- CChatEventSink::OnChannelJoin 0x75F530: extent to 0x760BC4, 5,780 B; see Scout749.
- OnPrivateGameOptions 0x761C50 has no catalog row and no git history under that name: only its prerequisites landed. Unclaimed with no twin: 0x759370 2,687 B, 0x758750 2,935 B, EBolt 0x4B1900 2,159 B.

## Scout747 (2026-11-05, closed; 9,760 B: Wonline_Main_Dialog 0x7469C0, Join_WOL_Lobby 0x743720, Apply_WOL_Settings 0x73C990; NOTES and lab23.py, lab24.py in build/class-work/Scout747/; Scout750 continues)
- OWNER DECISION: the Apply row's `#include "shared/wol_main.hpp"` and own prototype stay. They are real declarations, added to move the declaration counter past 0x73FEE0's bad window; the alternative is a re-roll of 0x73FEE0. Helper levels Make_Room, Refresh_*_Channels, Update_*_Channels, Request_Channel_Lists, Refresh_Channel_Lists, On_Lobby_Timer, On_Refresh_Lists, Restart_Lobby_Music, Wait_For_Join_Event stay as hypotheses with inline depth as evidence. `case 0x18: return 0;` and `case 0x53e: return 0;` account for a jump table entry and a `je` at +0x100. Unit macros in the first row stay guarded.
- Join symbol stays ?Unknown_00743720@@YIHPAUHWND__@@_N@Z. Queue-form Request_Chat/Game rows failed after Make_Room, so they stay full-body. Next in the unit: 0x7459A0, 0x749B50.

## Scout749 (2026-11-05, closed; 0 B; drafts and NOTES in build/class-work/Scout749/; Scout751 continues on 0x759370, 0x758750)
- OWNER DECISION: OnChannelJoin stays parked. A dead arm reaches 100.00 (keep/lab_c6_8_loc24.cpp) but accounts for no visible bytes, so it fails the rule and is not delivered.
- OnChannelJoin 0x75F530: natural best 94.21, loose 98.77, shape 99.74 (keep/c6_twinshape.cpp, overlay hN; twin TibSun wonline.cpp:3220). Three ties with thresholds: Add sites need about 8 more distinct data keys; the memmove cluster follows function IL size (about 20 more units); `mov ebx`/`mov edi` at 0x11cd cycles with size. So the original carries source that folds away with no bytes. Ruled out: orphan strings, inline-marked definition, Get forms, Add_Sorted, g_UserInfo index loop, swapped Length()+GrowthStep, nested Session accessor. OnUserFlags 0x7647B0 not re-proved.
- EBolt Draw_Bolt 0x4B1900 (2,159 B): 46.87, shape 82.23, 592/590 (keep/ebolt_e14.cpp, key eb, population-2432); mostly frame, size 0x3FC matches. `BoltFrame stack[8]` of CoordStruct arrays gives the vec-ctor loop; target slot map in NOTES.
- Lane scratch w/ and x/ (22 MB) left after a refused removal.

## Scout751 (2026-11-05, closed; 0 B; drafts in build/class-work/Scout751/keep/, NOTES.md, tools xr.py, idiom.py, calls.py; Scout752 continues)
- OWNER DECISION: a single address-taken local such as `bool const &ok = Find_Buddy_Game(...)` is deliverable where it reproduces visible bytes (`xor al,al; test al,al`), flagged. That differs from an alias chain used to reach a size.
- Buddy List main loop 0x759370 (body_bytes 2687, ret 0x759D15, table 0x759D18, index to 0x759DEE): 88.69 with an alias (keep/z1.cpp), 88.19 without (keep/n1.cpp). Left: `xor al,al; test al,al` at 0x75994D, budget window around the second Find's Get.
- Dialog proc 0x758750 (body_bytes 2935, index ends 0x7592C6): 70.62, shape 90.90 (keep/dp2.cpp); better first resume. Row rewrites leave2, clear2, rc2, rg2, svc2 are unproven; they must keep 0x7469C0, 0x743720, 0x73FEE0 exact.

## Scout750 (2026-11-05, closed; 3,173 B: Host_Game 0x7459A0, Wonline_Options_Dialog 0x749B50; NOTES in build/class-work/Scout750/)
- OWNER DECISION: `free_sides` in 0x73CFF0 stays: dead twin statements (TibSun wonline.cpp:947-953) that keep the row over the auto-inline limit and account for the visible call at 0x745B3C. Leave_Game_Channel's duplicate of row 0x744610 without its result, and Wonline_Text, Show_Game_Options, Reset_Session_Players stay as name hypotheses. Row 0x765AC0 is ??_GCreateGameDialogControl; its source file keeps the old name, rename when convenient.
- Start_Quick_Match 0x759E20 (2,202 B + 6 NOP): 78.77, shape 95.95 (keep/qn.cpp, X='73dd20=w/dd.cpp'). 0x752930 and 0x73D760 must go out of line while Clear and text fetches stay inline; qt.cpp overshoots at 74.40.
- Tool gap: lane_tools.py plan dropped body_bytes and bound_evidence on 0x7459A0, 0x74D780, 0x765AA0. Unit counters: shared/sound_controls.hpp moved `_$E210` to `_$E211` and `$S209` to `$S210`; later rows shifting this counter need the same edit. Failure reads "Unsupported allocatable data section .bss".

## Scout752 (2026-11-05, closed; 1,213 B: Refresh_Buddy_Status 0x7570E0, Reset_Buddy_State 0x757720; NOTES and sdiff.py, comdats.py in build/class-work/Scout752/; Scout754 continues)
- OWNER DECISION: helpers Reset_Wait_Events, Restart_Buddy_Requests and Request_Buddy_Channel_List stay as hypotheses grouping real statements. Request_Buddy_Channel_List is probably row 0x73DF10 itself, but that rewrite pushes Wonline_Main's chain to depth 9. Clear_007662f0 and Clear_00766400 have inline definitions in 0x757720's source; their rows stay in population-3028.
- Buddy dialog 0x758750: 78.42, loose 87.16, shape 94.02 without probes (keep/dp6.cpp). Register map right; one budget window left. Main loop 0x759370 dropped to 73.50 on the cheaper Queue row (site 0x24 now expands Queue); needs re-tuning. rg2 breaks at depth 9, rc2 emits ?Remove, leave2 untested.

## Scout753 (2026-11-05, closed; 0 B; drafts in build/class-work/Scout753/w/keep/, NOTES.md, s.py, pv.py)
- OWNER DECISION: if Take_Damage goes exact, `if (attacker==0 && <global read>) target=0;` is acceptable as a flagged dead construct accounting for bytes at 0xF4B to 0xF9B, with the TS shape as evidence. Its operand is a placeholder (TS reads warhead->IsVeinhole, wrong here), and must be replaced if the real one is identified.
- Take_Damage 0x6CDC40: 93.87, loose 99.49, shape 99.57 (td2_9387.cpp). One instruction left: reload `mov edi,[esp+0x20]` at 0xB2F; the rest of the raw score is the 4-byte shift. Ruled out: folded statements, dead back edges, label orders, twin bodies, a guard after the switch, conditional self-assigns, phantom copies of `result`.
- Unlimbo 0x43D3A0 97.61 (ul0_9761.cpp, hs0.cpp, sf.cpp; row side effects unproven). Slot 186 0x6CD340 81.96 (s0_8196.cpp). Draw_Pre_Render 0x6C3B30 was already landed by Scout691. Super Place, Health bar not attempted.

## Scout755 (2026-11-05, closed; 833 B: Increase_Height 0x56EEA0, Collect_Region_Boundary 0x56FED0, Create_Zone_Regions 0x576000; drafts in build/class-work/Scout755/keep/, NOTES.md; Scout756 continues)
- OWNER DECISION: RA2_VECTOR_PUBLIC_COUNT and RA2_COORD_AS_CELL are acceptable under guards with whole-population proof.
- Hole splits: 0x56EEA0-0x570040 holds 0x56EEA0, Split_Region 0x56EF20 (4,012 B, ends 0x56FECC), 0x56FED0. 0x575D20-0x576170 holds 0x575D20 (726 B), 0x576000.
Unknown_Cell_Score_0056dff0 is really a thiscall member.

## Scout756 (2026-11-05, closed; 1,678 B: Create_Region_From_Cell 0x56E100; drafts in build/class-work/Scout756/keep/, NOTES.md, need.py; Scout757 continues)
- Create_Zone_Region 0x575D20 (726 B): 99.35, 231/232 (zone_region_00575d20_j0.cpp). Only the first spread store; X and ptr registers rotate while the same inline matches at the second site. No candidate fix remains.
- Split_Region 0x56EF20 (4,012 B): 57.85, shape 96.70, 59/59 calls in order, 1250/1267 (split_region_0056ef20_5785.cpp, overlay keep/h3). Left: registers and block order. Landing needs row 0x56E9A0 moved from population-41 with allow_split and an R spec for Unknown_Cell_Score_0056dff0 (thiscall Get_Angle_Score). Is_Dry_Map is an unestablished wrapper: judge it if the row goes exact. Region_Of in 0x56E100 duplicates Get_Region until RA2_GET_REGION_NAMED_DATA lands (keep/create_region_named_get_region.cpp).

## Scout754 (2026-11-05, closed; 2,935 B: Buddy dialog proc 0x758750; NOTES in build/class-work/Scout754/; Scout758 continues)
- OWNER DECISION: `if (old) delete old;` in both Clear definitions in row 0x757720 stays: it threads away and emits no bytes, but it is an ordinary idiom, not padding. A dead construct is also acceptable where a programmer would plainly write it; it stays flagged. Start_Buddy_Refresh(window, refresh) is a hypothesis wrapper around real statements. Ternary Remove(T&,int) differs from TibSun's `char retval` form. LOWORD and HIWORD are local macros in the row.
- Main loop 0x759370: 74.19, loose 86.94 (keep/z1r.cpp); site 0x24 Queue still expands, case order untried. Quick match 0x759E20 no gain (Scout750/keep/qn.cpp).

## Scout757 (2026-11-05, closed; 0 B; drafts and NOTES in build/class-work/Scout757/; Scout759 continues)
- 0x440520 is one function: BuildingClass slot 62, TibSun Exit_Object, 14 `ret 4` epilogue copies, code to 0x441E88, jump table 0x441E8C (4 entries), byte index 0x441E9C to 0x441EAB, 5 NOP to 0x441EB0; body_bytes 6539 includes tables. See Scout759.
- A fresh hid.py shows no other real-twin hole of 1 KB or more: only 0x5EE460, 0x5F0320, 0x73E100, 0x75BE10 (no twin) and Blit 0x434B40, 0x4350C0 (parked surface family).

## Scout758 (2026-11-05, closed; 2,202 B: Start_Quick_Match 0x759E20; NOTES in build/class-work/Scout758/; Scout760 continues)
- OWNER DECISION: Request_Chat_Channels() and Match_Message(label, line) stay as hypothesis wrappers around real statements; each is evidenced by a call that is out of line or refused at a visible site.
- Buddy main loop 0x759370 landed by Scout762 r1.
- OnChannelJoin 0x75F530: 94.15 on HEAD (hC overlay). Address-taken locals and `if (x) delete x` add no data keys, and the function has no delete; stays parked.
- 0x47E2C0 is Explosion_Damage, not a Cell row: twin TibSun combat.cpp:269, 4,611 B, `ret 0xc` at 0x47EB26, 0x47F491, 0x47F4C0.
- The prefix test is `_strnicmp` at 0x7858D0; Scout750's `// @ref _strncmp=007858d0` rebound strncmp for four other rows until fixed.

## Scout759 (2026-11-05, closed; 0 B; drafts and NOTES, sl2.py in build/class-work/Scout759/; Scout761 continues)
- Exit_Object 0x440520: 90.27, loose 97.36, shape 99.10, frame right, every slot group right, no probes (keep/eo_o6_9027_nodummies.cpp). Left, about 10 sites: stack-object count needs +3 or -1 mod 4; refinery 0x1124 dead store `mov [1c],eax`; 0x263 register rotation; 0x649 add order (eo_d2_target_local.cpp); 0xB62 needs 23 or more keys or IL. Slot 41 `(int)aircraft` still needs an R spec. Function-scope `Cell cellnum`, exitcell reuse and free inline Center_Cell are inferred from slots, not the twin. Split_Region not reached.

## Scout760 (2026-11-05, closed; 0 B; drafts and NOTES, tools in build/class-work/Scout760/; Scout762 continues)
- Explosion_Damage 0x47E2C0 (4,611 B; rets 0x47EB26, 0x47F491, 0x47F4C0): 76.37, loose 89.67, shape 97.62 (keep/ed1.cpp, overlay keep/h). Returns 1 nothing hit, 0 hit, 2 blocked. Left: tail coord web from 0xCCB (removing any one coord reference flips to 80.79; lab only), Z=0 store at 0x11C with no zero web, ring cell add order from 0xD14. Landing needs 13 rows moved in with allow_split (vector vtables 0x47FCF0-0x480050) and guarded additions to map_cell, map_view, vector_class_decl, vector3; anim.hpp's old Unknown_0047E2C0 overload needs a rename.
- Seed scan: nothing over 90 with a twin. Top: 0x78E854 67.04, 0x73E8D0 53.48, 0x519500 51.19, 0x5CCA30 43.87, 0x444660 38.62, 0x421710 32.53, 0x471D10 29.65, 0x673090 29.30. Class inventory leads: BuildingClass, DSurface 8,053, DisplayClass, BulletClass, SidebarClass, BSurface/XSurface 5,826, MapClass 5,519, InfantryClass (x/ci/classes.md).

## Scout762 (2026-11-05, closed; 2,687 B: Buddy list main loop 0x759370; NOTES in build/class-work/Scout762/; Scout763 continues)
- OWNER DECISION: `bool const &ok = Refresh_Game_List() ? Find(...) : false;` stays under the address-taken ruling. Wrappers Request_Chat_Channels, Reset_Wait_Event, Refresh_Game_List and Disconnected stay as hypotheses grouping real statements. Scout754's leave2 was not byte exact: the row tail is `Close_Wonline_Wait(0x40)`.
- Explosion_Damage 0x47E2C0: 76.37 clean; keep/ed_lab_2refs.cpp 79.84 lab only. `Map.H(CoordStruct(x, y, 0))` is byte-right at 0xE6-0x127 once the zero web dies. A real extra coord pointer use flips the tail, position-dependent. Ruled out: dead reads, aliases, pointer locals, CSE'd duplicates, folded arms, threaded null tests, helper variants, object count mod 4.

## Scout761 (2026-11-05, closed; 0 B; NOTES in build/class-work/Scout761/; Scout764 continues)
- Exit_Object 0x440520: 91.93, no probes (keep/eo_F_9193.cpp). Only 7 of 1,888 instructions differ, at 0xB62-0xB7C; the rest is a 2-byte shift. T does `mov ebp,ld; add ebp,eax`, ours `mov ebx,ld; add eax,ebx; mov ebp,eax`. Key and object steps flip this and the refinery add at 0x111B together; no state with both clean found. Slot 41 `(int)aircraft` still needs an R spec; flag `Cell const &diff` and the target local if it lands. Corrects Scout759: site b is exitcell at frame [18] under a live push, not a dead slot [1c].
- Split_Region 0x56EF20: 69.22 natural, loose 82.97, frame 0xA8 vs 0xA0 (sr/keep/sr_haa_6922.cpp; sr/env.sh). Left: `this` in ebp with zero in ebx re-zeroed at 0x252, node and cell_index on the stack, third Span sharing [48]. Landing needs 0x56E9A0 moved with allow_split plus R specs for Get_Angle_Score and static __fastcall Get_Region.

## Scout763 (2026-11-05, closed; 0 B; NOTES and w/keep/ in build/class-work/Scout763/; Scout765 continues Explosion_Damage)
- Explosion_Damage 0x47E2C0: 84.94 clean, loose 90.44, shape 97.88 (ed3_8494.cpp, overlay h). `int cell_height = Map.Unknown_0055A280(CoordStruct(...)); if (cell_height < coord.Z)` fixed everything before 0x326. T keeps [0xa6cb7c] in ebx across both bridge tests; one real coord reference at depth 0-2 between the Rocker guard and the x/y loops flips it (lab only). Then ring order 0x326, Cell temp stores 0x905/0x926, `mov edx,[ebp+8]` 0x99A, eax/ecx picks from 0xCF0.
- Loop weight and wrappers gave nothing on Take_Damage, Dropship, Barrel, Unlimbo, Set_Map_Dimensions, Loop_Color, Branch_Color; these rows are spent without a new mechanism. Dropship and Unlimbo fall into a stable worse regime at +7 or +8 data keys. Create_Zone_Region's 99.35 is shape; its score on HEAD is 82.94. Slot 186 lab form keep/s186_w5_ref_center.cpp.

## Scout764 (2026-11-05, closed; 0 B; NOTES and keep/ in build/class-work/Scout764/)
- Exit_Object 0x440520 stays 91.93, loose 99.02, now spent without a new mechanism. The diff is add orientation: 0xB62 needs L while the twin site 0xED9 and refinery 0x111B stay R, and about 500 lab states never gave that. Look for what makes the refinery stop flipping: AdjacentCell[4] keys, the dword read of [14], the 0x1108 Z store. Split_Region 69.22 unchanged: T keeps no register mapping for node or cell_index in the direction loop.

## Scout765 (2026-11-05, closed; 3,818 B: Mission_Harvest 0x7025A0, UnitClass Draw_It 0x700E70; NOTES in build/class-work/Scout765/; Scout767 continues)
- OWNER DECISION: Draw_It's one-call by-value wrapper Coord_Pixel_00700e70 stays. It explains visible frame layout (0x40) and has the same shape as Planning_Coord_Pixel; the twin calls Coord_To_Pixel directly. Mission_Harvest's threading `bool found` idiom stays, flagged.
- Explosion_Damage 0x47E2C0: 97.92, shape 100, masked 0 (w/keep/ed6_9792.cpp, overlay h). Only frame slots 0x20 and 0x24 are swapped; both groups total 14 references. Removing one `i == 0` read in a lab makes it exact; about 40 natural forms flat.
- Scatter 0x504120 94.14 (one imul site), Per_Cell_Process 0x500AA0 93.45 (natural 86.18), Draw_Action_Line landed by codex2. Class inventory: the unrecovered list over 500 B has no real undrafted function left; rows with no entry are mostly mid-function fragments or CRT.

## Scout767 (2026-11-05, closed; 0 B; NOTES, sim.py, mkplan.py in build/class-work/Scout767/; Scout768 continues)
- Explosion_Damage 0x47E2C0 stays 97.92, shape 100 (w/keep/ed7.cpp), time box spent. Landing plan is ready: mkplan.py writes the 36-row plan, 35/36 accepted at 7b2eeb5af, overlay hg guards under RA2_UNIT_EXPLOSION_DAMAGE, rename p1/ren_ed.json dry-run passes. Only rng/tco slots swap: the m/j/object slot must follow the fild-temp slot in sort input, needing 7-9 head refs. Final code is identical, so T carries a ref that disappears after layout, or a partition not found. Ruled out: 15 partitions of m, j, k, i; threaded m == 0 repeats; if/else object assignment; tail copies; extra bool const& reads; loop-depth weighting.
- Rock 0x6D5F40 64.37 (rk5.cpp; rk6.cpp 55.17, shape 99.77). Scatter 0x504120 94.14, 25 forms flat. Per_Cell_Process 0x500AA0 93.45.

## Scout766 (2026-11-05, closed; 1,455 B: Reset_WOL_Globals 0x73E8D0; NOTES and keep/ in build/class-work/Scout766/; Scout769 continues)
- AnimClass::AI 0x421710 (3,625 B): 85.74, loose 95.21, shape 99.41, 69/69 calls, 1024/1024 (keep/an_8574.cpp; an_dz_8539.cpp has the DropZone compare). Only the updaterect.Height web left: T holds Height in ebx from its own `xor ebx,ebx`. A lab read of Height after the Union fixes the rotation at 0x790-0x840.
- Load_Lobby_Options 0x5CCA30 (1,297 B): lo_threaded_6594_shape9939.cpp 65.94, shape 99.39 (ebx/edi swap); lo_control_8458.cpp 84.58 right registers without threading. The kind chain is Select_Entry_Kind 0x5CC700 inlined.
- Allocate_Ports 0x673090 (1,845 B): 87.47 (keep/ap_8747.cpp, overlay hap, first row keep/f_ap.cpp), on a budget edge. 0x566340 skipped (draft needs Scout664 overlays). 0x519500, 0x78E854, 0x6809F0 not reached.

## Scout768 (2026-11-05, closed; 279 B: Retry_Requests 0x74E470, codex3 draft; NOTES and keep/ in build/class-work/Scout768/; Scout770 continues)
- Audio shutdown 0x403F80 98.25 (in/a1/selected.cpp): head reload sits only on the first loop's exit edge; explicit reload scores 59.48 because it merges `event` webs. Place_Tiberium 0x47C3A0 98.91: Union edge swap, flat. Team 0x6BDAA0 98.70 (keep/t0.cpp, from Scout707): temps must share `point`'s slot. Wait_Callback 0x73E100 96.01 (keep/w0.cpp, hw/, wenv.sh): slot grouping, two push orders, `xor al,al`; row 0x75B590 must carry the same Remove change. PlanningToken 0x613330 92.51 (keep/x5.cpp): Delete(index) expands at the tail where the target calls 0x61BDC0; needs a natural spend after that site; local template Max must be flagged. Tactical 0x6A7350's 83.92 draft was not found (43.67 found).

## Scout769 (2026-11-05, closed; 0 B; NOTES, lab scripts, keep/ in build/class-work/Scout769/; Scout771 continues)
- Load_Lobby_Options 0x5CCA30: keep/lo_ssc_6594.cpp 65.94, shape 99.39, normal arm's tail is real row Set_Slot_Color_005c9ab0. The ebx/edi swap flips on one reference: one `dialog` argument replaced by a global gives 99.03, one extra side_id read in an arm, or removing color_id's last use. Need a no-byte form dropping one dialog ref or adding one side_id ref.
- AnimClass::AI 0x421710: 85.74; 28+ dead data keys give 86.62, so the real row has more keys. Height's mapping not reproduced. Allocate_Ports 0x673090 87.47, five faults. 0x78E854 is CRT (shape of __get_lc_time): move to the library ledger. 0x519500, 0x6809F0 not reached.

## Scout770 (2026-11-05, closed; 539 B: PlanningToken 0x613330; NOTES and keep/ in build/class-work/Scout770/; Scout772 continues)
- OWNER DECISION: file-local Take_Event, Finish_Step and template Max stay as flagged hypotheses grouping real statements; the row needs `@ref ?Delete@?$DynamicVectorClass@PAVTechnoClass@@@@QAE_NH@Z=0061bdc0`.
- 0x617AF0 97.10 (pu_pv4_9710.cpp): only tail Help(4) expands where target calls 0x616F50; needs a real spend after Member_Event at the same site count. 0x6130B0 77.68 (needs a rename). Team 0x6BDAA0 98.70: slots order 3,6,6, which the sort model forbids, so center's slot carries about 3 refs not surviving to the listing. Wait_Callback 96.51 (w_c1_9651.cpp is measuring only); slot map {i1,first2} {first1,i2} {name1,name2}.
- Scout771 r1 Load_Lobby_Options 0x5CCA30 landed: `if (kind == 4) kind = 2; else if ...` cross-jumps to one store but the extra blocks flip the colouring tie.

## Scout771 (2026-11-05, closed; 2,415 B: Load_Lobby_Options 0x5CCA30, Allocate_Surfaces 0x519500; NOTES and keep/ in build/class-work/Scout771/; Scout773 continues)
- OWNER DECISION: `static inline int Memory_Flag(bool system_memory)` stays, flagged: a small conversion helper reproducing `xor edx,edx; test bl,bl; setne dl`, the bl reload and a mid-function ebx save, with a guessed name. The DSurface ctor's third parameter as unsigned char is a hypothesis (char is equally exact); bool always converts.
- SelectClass::Action 0x6809F0 (3,083 B): 71.53, shape 97.25, 836/836, frame right (keep/ax_f1.cpp, overlay hax/). index*0x30 needs ebx with id spilled. Super Place 0x69D850, Health bar 0x6C3F00 not attempted.

## Scout773 (2026-11-05, closed; 3,083 B: SelectClass::Action 0x6809F0, 71.53 to exact; NOTES and keep/ in build/class-work/Scout773/; Scout774 continues)
- Psi detector row 0x4386F0 (865 B, new): 82.58, shape 97.35 (keep/dt_p4_8258.cpp, key dt). Loop head scratch rotation at 0x30; `sete/test` at 0x1F4. Flag the hand-spelled inline sqrt if it lands. Super Place 0x69D850 78.46 (keep/place_vd_7846.cpp, overlay h1). Health bar not attempted.
- Rescan holes of 500 B or more not named elsewhere: 0x741300 976 B WOL startup, 0x73CCB0 797 B, 0x614850 551 B Planning.

## Scout772, Scout774 (2026-11-05, stopped for a Mac restart; 0 B; NOTES and keep/ in each lane folder)
- Scout772: Rect family 0x615D30, 0x616070, 0x616140 (587 B) are 100.00 row-local (nd6, f7, pd7) but need row 0x611360 in form keep/r2.cpp and a header change, which breaks seven callers (0x611230, 0x6120F0, 0x612300, 0x612B90, 0x612C30, 0x615C00, 0x618090); keep/r1_refused is a failed freeze, do not land. 0x617AF0 97.10 (keep/pu_9710.cpp), 32 wrapper subsets flat. 0x615DE0 82.95 (keep/ss_v2_8295.cpp). 0x614EC0, 0x614010, 0x617340, 0x617900, 0x617680, 0x6165A0, LaserHouse not reached.
- Scout774: Allocate_Ports 0x673090 94.42, shape 100, 538/538 (keep/ap_r1.cpp, keep/f90_r1.cpp, overlay hap, keep/f_ap.cpp). Left: head rotation fixed by one extra index reference in the first loop (natural form needed), `[esi+ecx]` order at six NAT loop sites. Changes accepted row 0x672F90 and adds Copy_Node_Name. AnimClass::AI stays 85.74: no hidden row. Super Place, slot 186, Health bar, 0x741300, 0x73CCB0 not reached; sweep unfinished.

## Scout775 (2026-11-05, closed; 0 B; NOTES, hid.py, keep/ in build/class-work/Scout775/; Scout777 continues)
- Allocate_Ports stays 94.42. A lab `zy0 = index;` gives loose 98.79 with six NAT rows left. Needs one zero-byte index reference plus an odd this-key change before the first Players[index]; row 0x672F90 is the only code in that window taking index. Slot 186 81.96: X and Y add order move together in both forms. Psi detector 82.58. Set_Map_Dimensions, Rock, Super Place, Health bar, Exit_Object, Split_Region unchanged. hid.py finds no hidden rows in those, except Take_Damage: 0x6D3040 at 0.96 at +0xA28, unread and close to the 0xB2F reload.

## Scout777 (2026-11-05, closed; 415 B: Ahandle 0x4122D0, 0x412320, Fly Needs_To_Land 0x4BF8F0; census scripts and NOTES in build/class-work/Scout777/; Scout778 continues)
- Census at 909a0edbe: .text uncovered 626,573 B in 473 holes. Game holes: under 500 B 17,822 B; 500-1000 45,434 B; 1-2 KB 101,472 B; 2-5 KB 197,008 B; 5 KB+ 171,989 B (21 holes). 88% of game hole bytes are in holes of 1 KB or more; under 500 B is about 3%. Fresh sweep of 273 rows under 1 KB: 236 compiled, 0 exact, no row of 200 B or more reaches seed score 70. Never-drafted rows are the productive vein; 36 rows have no recorded score (unscored.py).
- 0x74E070 (383 B) 99.22 (keep/pp_9922.cpp). Start_Match 0x75BE10 86.35 (keep/sm3_8635.cpp). Take_Damage's 0x6D3040 hit is the existing call, not a hidden row; 0xB2F reload stays. Describe 0x728AB0 77.48. 0x40AED0 and 0x40AF00 are compiler vector iterators. 0x5F5450, 0x5F7170 look interior to the 25,680 B hole at 0x5F4BA0.

## Scout776 (2026-11-05, closed; 2,612 B: Startup_Chat 0x741300, Encode_Game_Options 0x73CCB0, Planning_Node_At 0x615D30, Pick_Node 0x616070, Pick_Drawn 0x616140, Mouse_Move 0x617900; NOTES in build/class-work/Scout776/; Scout779 continues)
- OWNER DECISION, PROVISIONAL: PlanningNodeClass::Hit_Marker and Hit_Rect repeat Rect() and Outer_Rect() by a second inline path used only by the pick rows. No natural reason for the duplicate is known, but it holds across four rows (three pick rows exact, Node_At exact inlined, Hover exact), which an alias chain would not. Revisit if a real level appears.
- OWNER DECISION: atlcom.h-shaped CreateInstance's folded `if (result != S_OK) delete` arm stays as library code; Clear_Chat_Interfaces is a hypothesis helper over six stores; `int value = unknown_session_a3d298.unknown_884;` is a real read used once, not a dummy. 0x00B292F8 has two names, `_Module` and wol_module_b292f8: merge later and recheck 0x73FEE0's declaration window.
- Left_Up 0x617680 41.27 (w/lv2.cpp). 0x615DE0 82.95 (w/ssa1.cpp 76.24 fixes the count web).

## Scout778 (2026-11-05, closed; 1,026 B: Draw 0x68CE80, Pick type 0x6F85E0; NOTES and keep/ in build/class-work/Scout778/; Scout780 continues)
- 0x74E070 99.22, 0x68CCE0 99.37 (same reload slip at an inner-loop exit, about 90 forms flat). Draw_Pixel_Effects 0x6A7E80 86.26, shape 98.78 (keep/px_8626.cpp). 0x6F81B0 99.60 (keep/lb_9960.cpp). 0x68CF90 99.55. 0x5E5150: read only, 3,536 B hole, three inlined hash lookups, row 1,293 B undercounts.
- Holes of 5 KB or more: 0x5F4BA0 25,680 OwnerDraw; 0x77E9E0 13,013 VQ/library tail; 0x4A6B90 10,800 Dropship/Display; 0x68E280 10,080 WinMain; 0x58B420 9,552 pathfinding; 0x5C3FF0 8,192 dialog; 0x6ADAE0 7,760 TAction Execute 70.32; 0x5EE460 7,264 OwnerDraw no twin; 0x52C230 6,976 IsoTileType 81.25; 0x5F22A0 6,736 OwnerDraw 57.91; 0x476CC0 6,672 Goodie_Check 89.32; 0x440520 6,544 Exit_Object; 0x45F710 6,448 Bullet 80.11; 0x707F60 6,192 Plan_Route; 0x4AC650 6,064 DSurface; 0x6CA890 6,032 Fire_At; 0x75F530 5,792 OnChannelJoin; 0x7053F0 5,664 Unit slot 260, no draft; 0x5F0320 5,600 OwnerDraw no twin; 0x5919A0 5,584 MechLocomotion; 0x5484E0 5,344 Set_Map_Dimensions.

## Scout779 (2026-11-05, closed; 1,647 B: Left_Up 0x617680, Add_Order 0x614EC0; NOTES and keep/ in build/class-work/Scout779/; Scout781 continues the big holes)
- Left_Down 0x617340 (832 B): 38.31 (keep/ld1_3831.cpp). Site 1 calls Rect 0x611360, which Hit_Marker can never do, so the Hit_Marker provisional path is not the original source; the real answer is alternate forms of the seven m rows under r2. 0x615DE0 82.95: keeper is the second return. 0x617AF0 97.10. 0x6130B0 77.78, needs a rename. LaserHouse 0x533C80 54.67 (codex2's 62.72 not found).
- OWNER DECISION: Planning_Attach_Order's `PlanningNodeClass *const &node` stays as a flagged hypothesis wrapper over real statements; Left_Up takes Point2D while Left_Down takes ints, on frame evidence.

## Scout780 (2026-11-05, closed; 0 B; NOTES and keep/ in build/class-work/Scout780/; Scout782 continues)
- 0x7053F0 is UnitClass::Assign_Destination, slot 260: twin TibSun unit.cpp:5117, plus BalloonHover preamble, harvester dock and Teleporter blocks. body_bytes 5651, last ret 0x706A00; 0x705480, 0x705546 are interior. 79.04, loose 88.95, shape 99.71 (keep/ad_7904_g1.cpp, ad_e3_shape9977.cpp, overlays keep/h/), solo compile only. Left: frame 0x84 vs 0x80, the slot-19 temp at 0x706260 needs its own slot; `useplan` in al and `target` in edi second-chance registers. Landing needs slot 260's second parameter int to bool in six headers. To replace first: RA2_COM_PTR_CREATE_OUT forcing CreateInstance out of line (not a budget outcome), Length's copies, stand-in extern at 0x832530 (should be Map+0x50), `bool ok`.

## Scout781 (2026-11-05, closed; 0 B; NOTES and keep/ in build/class-work/Scout781/; Scout783 continues)
- MechLocomotion 0x5919A0 (5,575 B): 88.10, loose 90.99, shape 99.52, 1664/1664 (keep/p1_8810.cpp, w/mdef5.cpp). Left: tail store of 0x57A, adjacent sites 0xE22, 0x11FA, 0x1539, frame low group 4 too low. Replace `goto done` with a structured form before delivery. Next: Walk 0x71E220 55.78 should get the same tail and tube changes.
- Corrections: Bullet 0x45F710's 80.11 was an ms.py metric, diff_candidate 43.13; IsoTile's 81.25 is Preview_Tile 0x52E390, Draw_Tile 0x52C230 is 28.53. Both drafts need overlays rebased.

## Scout782 (2026-11-05, closed; 423 B: Unload_Image 0x68CB30; NOTES and keep/ in build/class-work/Scout782/; Scout784 moves to OwnerDraw holes)
- Assign_Destination 0x7053F0: 79.36, loose 89.09, shape 99.86 (keep/ad_w7n_7936.cpp, overlay keep/h_ad), box spent. Left: frame 0x84 vs 0x80 (keep/ad_w7u_lab8480.cpp reaches 0x80 at 84.80), `useplan` in al (int or short gives the form, bool stays in memory: sharpest lead), edi reload before Plan_Route. Still to replace: RA2_COM_PTR_CREATE_OUT, extern 0x832530. Slot 260 R spec unwritten. `bool const &ns=needsswap;` needs a ruling if it lands: its real cause is unknown.
- Write 0x68C040 84.24 (keep/wr_8424.cpp). 0x5C3FF0 is Receive_Game_Options, 64.86, two zero-byte handbacks, stop rule applies.

## Scout783 (2026-11-05, closed; 6,672 B: Goodie_Check 0x476CC0, parked at 89.32 with box spent; NOTES, fa.py, vs.py in build/class-work/Scout783/; Scout785 continues)
- OWNER DECISION: accessor overload `CellClass const &Adjacent_Cell(FacingType)` (TibSun cell.h shape), two Length helpers (Length3, Length3_YZX), and the uninitialised `bool x; if (this != 0)` in Is_Techno and Is_Foot (Cell364 additive) stay. RA2_CELL_GOODIE_CHECK guards headers. `FootClass *object = (FootClass *)crate_object;` stays until a Goodie_Check(FootClass *) rename.
- Mech 0x5919A0 88.22, loose 91.05, shape 99.40, 1664/1664 (keep/d1_8822.cpp keeps a goto; structured forms p2, p3 score 86.36). Walk 0x71E220 57.01, blocked on `and esp,-8`.

## Scout784 (2026-11-05, closed; 0 B; NOTES and keep/ in build/class-work/Scout784/; Scout786 continues)
- Hole 0x5F4BA0 (25,680 B) is three functions: ComboBox 0x5F4BA0 (ComboBoxCtrlProc), code to 0x5F6504, tables to 0x5F6690; ListBox 0x5F6690 (ListBoxCtrlProc), code to 0x5F9E19, tables to 0x5F9FB0; ScrollBar 0x5F9FB0 (ScrollBarCtrlProc), code to 0x5FAEF5, tables to 0x5FAFF0. 0x5F5450, 0x5F645C, 0x5F7170 and rows through 0x5F990C are interior.
- Static 0x5F2B50 (4,512 B): 85.74, shape 95.82, frame right (keep/st_t9_8574.cpp, overlay row keep/r5de660v.cpp). ScrollBar 67.42, shape 97.87, frame 0xF0 vs 0xF4 (keep/sb_s11_6742.cpp), only slot sharing left. ComboBox, ListBox, 0x5F22A0, Default_Dialog_Proc, 0x5E5150 not reached. Rule before landing: ScrollBar's found_record/record view alias; Static's dead Owner_And_ID result at 0x497.

## Scout785 (2026-11-05, closed; 7,950 B: TAction Execute 0x6ADAE0 (codex2 r2827 private checkpoint), waypoint sound 0x6B0EC0; NOTES in build/class-work/Scout785/; Scout787 continues)
- Windows workers' private checkpoints can hold exact rows that delivery notes call "closure pending": Execute sat exact there, blocked by a tie on 0x6B0EC0. Scout787 scans for more.
- Mech 88.22 (66 of 216 frame accesses outside the best slot map). Walk 57.08 (trigger needs Direction's FP and Move_Coord together). Bullet Draw 0x4610D0 99.27 (keep/draw_9927.cpp). Bullet AI 43.13, overlay stale. Draw_Tile 28.53 (keep/draw_tile_2853.cpp, overlay hi0).

## Scout786 (2026-11-05, closed; 0 B; NOTES, cj.py, bs.py, keep/ in build/class-work/Scout786/; Scout788 continues)
- Static 0x5F2B50: 86.15, loose 96.36, shape 97.67 (keep/st_hto_8615.cpp, overlay keep/r5de660v.cpp). One block left, 0x233-0x2A4, 24 diff lines: target `mov eax,bottom; mov ecx,right; inc eax; inc ecx`, ours lea. Compare hole row 0x5F05AD inside 0x5F0320. Is_Listed_Kind_5e8590's guard needs a check; 0x497's dead proc lookup accounts for visible Find bytes, flagged.
- ScrollBar 67.42: target 7 slots vs our 6; parent_record's register copy (`lea ebp,[edx+4]; mov [0x8C],ebp`, ebp live to 0x58F) looks like the missing piece. ComboBox and ListBox have no drafts.

## Scout788 (2026-11-05, closed; 0 B; NOTES and keep/ in build/class-work/Scout788/; Scout789 continues ComboBox)
- ComboBox 0x5F4BA0: 56.53, loose 65.25, shape 85.77 (keep/cb6_5653.cpp, overlay keep/hc; cs.sh, m.sh, sb.py, ord.py). Open: switch tail after 0x14E, globals esi=message, edi=result, frame order, 0x600410 call in Remove's temp dtor. Needs @ref for 0x00A7343C, binding for 0x6FA0C0.
- Static 86.15: the fault is the width/height pair: H=ecx, W=eax in every state, target wants H=eax, W=ecx; needs a new idea. ScrollBar 67.42: [0x8C]=ebp stores the zero web after GetParent. ListBox not reached.

## Scout787 (2026-11-05, closed; 2,721 B: Planning update 0x614010 (codex4 draft), Scan_Place_Object 0x660B60 (codex3 draft), ParasiteClass 0x607980 (codex4 draft), Team 0x6BE010 (codex1 draft); NOTES and scan/ in build/class-work/Scout787/; Scout790 continues)
- OWNER DECISION: file-local accessors Unknown_1f4_Of_00607980, Set_Parasite_00607980 and Complete_Step_006be010 stay as budget from accessors, flagged: those rows are their only users. r2's written-out cell test and twin `int skip` stay.
- Windows scan: no other unaccepted row has a private exact draft; Urban 0x587CF0 was retired and is 90.73. Ranked open rows are in NOTES. Parked: Anim 0x421710 99.61 per Windows draft anim-ai421710-const-union300 (four Union registers, a tie), Ego 0x4B37C0 98.62, House 0x4E9660 99.42, Bullet Draw 99.27.

## Scout790 (2026-11-05, closed; 0 B; NOTES and keep/ in build/class-work/Scout790/; Scout791 continues)
- The survey does not apply to 0x616A50 (77.83, `test` label vs js peephole), AudioEvent Create 0x405170 (70.27, `type` must win ebx), Queue cache 0x6279D0 (86.47, keep/q5.cpp): all ties, not budget gaps. keep/q36.cpp 90.15 is a steering guard, not deliverable. src/shared/audio_event.hpp's comment says /Ob1, but population-4087 is /O2 /Ob2.

## Scout789 (2026-11-05, closed; 0 B; NOTES and keep/ in build/class-work/Scout789/; Scout792 continues)
- ComboBox 0x5F4BA0: 62.04, shape 90.74, 1714/1884, frame right (keep/k3_6204.cpp); resume from keep/s1_5983.cpp (59.83, entry code exact), overlay hc/, first row keep/first.cpp. Tail placement closed by the flag form (rename forward to call_default). Open: message in esi, paint eviction, 0x600410 in Remove's temp dtor. ListBox: Ghidra treats SendMessageA as noreturn, so the decompile stops at each call; a draft needs raw disassembly, about 3,900 instructions.

## Scout791 (2026-11-05, closed; 0 B; NOTES, lab.py, lc.py, w/, f/ in build/class-work/Scout791/; Scout793 continues)
- Session ctor 0x66E380 99.72 (w/se0.cpp): about 13,000 lab variants, no hit; `mov eax,15` hoists past one instruction, target past two. Create_Reinforcement 0x63A050 99.55 (w/cr0.cpp): needs loop 1 from probe k=1 with loop 2 from k=0: a real inline expansion between the loops. Sidebar slot 54 0x67E210 99.04 (w/sb0.cpp): 62c must load before the ternary diamond. 0x428CF0: no 98.72 draft found. IPX 0x525F60 draft in f/ipx/ unscored; Wave RESUME in f/wave/.

## Scout792 (2026-11-05, closed; 0 B; NOTES, env.sh, keep/ in build/class-work/Scout792/; continues)
- ComboBox 0x5F4BA0: 68.37, shape 94.04, 1777/1884, frame right (keep/d_6837.cpp, overlay hc/). Lab-only 72.20. Open: colours (ours data=edi, result=ebx; a real second def of proc in the 0x4BE arm is untested), ??_G 0x601430 at the Remove temp needs 6-8 natural pending sites after 0x14F, paint eviction. Static 86.15 unchanged. Place_Veins' draft is in Scout674.

## Scout793 (2026-11-05, closed; 0 B; NOTES in build/class-work/Scout793/; Scout795 continues)
- IPX Service 0x525F60 97.99, shape 99.94 (w/l1.cpp, overlay hi/, codex1 r1192 draft): zero web gets edi where target has ebp. Wave 0x7238B0 98.18, shape 99.05 (w/w3.cpp, codex4 draft): dead `fst dword` at 0x3D6, 0x62C. Cloaking not attempted: h3 needs rebasing, slot 234 int-to-void change with 0x6C89C0, setup in Scout697 NOTES.md. Draw_Trail, PlaceVeins not reached.

## Scout794 (2026-11-05, closed; 0 B; NOTES and tools in build/class-work/Scout794/; Scout796 continues)
- ComboBox 0x5F4BA0: 74.37, shape 95.16, 1803/1884, frame right, all direct calls in order (keep/fin_7437.cpp). 0x4BE import web, ??_G 0x601430 and the neg forms are closed. Open: global colours (target data=ebx, result=edi, zero web in edi at paint head, result evicted across paint, data reload into esi at 0x666) and window load eax vs ecx at 0xA55, 0xED1. If exact: Is_Add_Error is invented; UnknownComboItem duplicates UnknownNode_006003d0.

## Scout795 (2026-11-05, closed; 2,599 B: Render_Radar 0x633210 (codex3 draft); NOTES and w/ in build/class-work/Scout795/)
- OWNER DECISION: `Rect const &inner = Union(old, unknown_1208);` stays, flagged: one reference to a returned const temporary, reproducing sum registers at +0x91F (by-value 91.71). Function name stays Unknown_00633210 until a rename.
- Draw_Trail 0x4AE9C0 90.75, shape 99.38, 800/800 (w/t2.cpp, overlay ht/): only the DZ tail. PlaceVeins 0x47AD00 78.39, this/dir swap. Bounce 0x4370E0 99.55: needs one more `position` reference that shows no bytes. Place_Tiberium 98.91. Not reached: Compute_Background 0x630B70, Tactical 0x6A7350, Process_Receive 0x6265C0, Diplomacy 0x6340F0, Radar 0x634670.

## Scout796 (2026-11-05, closed; 0 B; NOTES and tools in build/class-work/Scout796/; Scout798 continues)
- ComboBox 0x5F4BA0: 77.14, shape 96.09, 1818/1884, frame right, global colours solved by TibSun's named `int x, y, w` before CreateWindowExA (keep/w6_7714.cpp). Lab 80.06. One open cause: T drops data from ebx at `if (!data->surface_10)` and reloads into eax at 0x405, esi at 0x4A4, 0x666, 0x7D7; ours keeps ebx with edge reloads. Untried: the paint tail as a real inline helper taking data by value, with returns replacing breaks.

## Scout797 (2026-11-06, closed; 2,772 B: Diplomacy 0x6340F0, Process_Receive_Packet 0x6265C0; NOTES in build/class-work/Scout797/)
- OWNER DECISION: Process_Receive's `i = 0; if (i < count) { ...; for (; i < count; ...` stays: a live guard visible in the bytes, not a steering guard. 0x62E5C0's named steps stay: ordinary arithmetic, no dead stores. Long1/Long2 are misnamed for Variable events; an event.hpp member moved Print_CRCs, so re-measure on any rename.
- Compute_Background 0x630B70 99.29 (w/c0.cpp). Radar 0x634670 97.35 (w/z0.cpp). Tactical 0x6A7350: Scout689's 94.41 draft scores 46.22 on HEAD, needs a rebuild.

## Scout798 (2026-11-06, closed; 0 B; NOTES, smap.py, dr.py, s20.py in build/class-work/Scout798/)
- ComboBox 0x5F4BA0: resume from keep/m4_eq1820_tc.cpp (75.93, shape 96.25, 1820/1884), not Scout796's w6_7714, which has wrong semantics: T reassigns text_color in the fill arm (`text_color = data->item_colors_110[selected];`). Six lanes so far; parked. Open: T's data leaves ebx wherever a local wants the register and never returns on that path, with no edge reloads; ours reloads. Lab p275 79.37: a 2-use local after Window_Rect_In_Main_Client gives all of T's paint registers. By-value paint helper is closed (58-66).

## Scout799 (2026-11-06, closed; 1,232 B: Draw_Overlays 0x6A7350; NOTES and w/ in build/class-work/Scout799/; delete pop_*.json before resuming)
- Compute_Background 0x630B70 99.29: result web should outrank the `a` web. Radar 0x634670 97.35: house must rise above name_id/score_id. Draw_Trail 90.75: slot pack ydelta > offset > xdelta. Draw_Tiles(Rect) 0x6A7BA0 55.91. Draw_Pixel_Effects 86.26. Power Draw_It 0x61C8C0 89.69, read only. Still open: 0x669EC0 82.07, Draw_Radial_Indicators 0x6AC420 about 78.

## Scout801 (2026-11-06, closed; 0 B; NOTES, lab/ and keys in build/class-work/Scout801/; Scout802 takes Mech/Walk)
- Explosion_Damage 0x47E2C0 still the Scout767 97.92 slot tie, not reworked. IPX Service 0x525F60 97.99 (w/l1.cpp, hi/): target zero web in ebp doubles as `i`, no preheader xor; ours zero/cursor edi, i ebp; tail-loop `for` forms, result tests, split guards flat or worse.
- Wave 0x7238B0 98.18 (w/w3.cpp): target `fst [m]`, uses the value still on the stack, later `fld [m]`. Lab: casts ignored in population; float/double/const& inline params, float struct members, block float, later-block read (gives fstp + fmul [m]) all fail. Guess: memory float whose CSE is cut by the intervening `fstp qword [dx]`.
- Place_Tiberium 0x47C3A0 98.91 (w/pt0.cpp). Bounce 0x4370E0 99.55 (w/ba0.cpp): landing needs `// @ref __real@8@4000a000000000000000=0079ca78` (0x79CA78 and 0x7A7F38 both hold 2.5).
- Assign_Destination 0x7053F0 79.36 (w/ad0.cpp, h_ad/): target `bool useplan` homed at [0x15], arms `mov al,1; jmp`, join reloads `mov al,[0x15]`; unsigned char, moved decl, no `ns` alias flat or worse.

## Scout800 (2026-11-06, closed; 0 B; NOTES, tdis.py, jt.py, keep/ in build/class-work/Scout800/)
- ListBox 0x5F6690: first draft from raw disassembly, 49.91, loose 60.50, shape 85.76, about 4,440/4,435 instructions, frame 0x2D34 vs 0x2D2C (keep/lb_call_4989.cpp; variant keep/lb_4833.cpp 48.33 with inlined Remove calls). Case map of the five jump tables in NOTES. Prologue uses the TU's WolDictionary members Get_Value/Get_Pointer (out-of-line Key_Hash 0x601C30/0x602020); `wchar_t text[0x200]` lives in the paint case and shares slot 0x13C with the teardown's record temp. Gaps: direct-return arms 0x150..0x198 337/410, add/insert/find 0x4C4..0x4CD 562/622, 0x82/0x184/0x185 337/379, scrollbar-create placement, teardown inlines. Resume: keep/lb_call_4989.cpp to w/d.cpp; zsh sc.sh d.
- OWNER DECISION: for delivery the ListBox may add record fields +0xE8..+0xF8 and +0x1E8 to owner_draw_dialog_control.hpp and wlib setSize/replace/insert shapes to wol_array_list.hpp, both guarded by the population's unit macro, and may move UnknownListEntry_6017c0 and UnknownListState_6025a0 into a shared header (same layouts, the build proves the old rows). Static, ScrollBar, ComboBox not started; drafts unchanged (Scout786, Scout798).

## Scout802 (2026-11-06, closed; 0 B; NOTES, keep/, lab/ in build/class-work/Scout802/)
- MechLocomotion 0x5919A0: best still Scout783 d1 88.22 (has `goto done`). Structured keep/mech_s3_8744_structured.cpp 87.44, shape 99.16, 1664/1664: destroyable arm ends with the double `LinkedTo->unknown_57a = false` store (TibSun mech.cpp 421-423, two target stores; flag as twin-shaped if landed); loses 0.78 to scratch rotation after the arm (target edx, ecx, eax). keep/mech_v1_8822_goto.cpp 88.22 places the shared store and epilogue as in the target. Left: every bare return jumps to the epilogue after the old!=new arm; target uses ecx for every tail store. Frame untouched (slot maps in Scout783/785).
- WalkLocomotion 0x71E220: 57.59, shape 91.83 (keep/walk_W2_5759.cpp; `int dist = Distance3(...)` at MOVE_TEMP). Blocker `and esp,-8`; CoordStruct ctor 0x41B630 out of line at the first Adjacent_Coord site (0x709). Lab: frame alignment switches off when one local aggregate with 4+ scalar members has about 13 references (int[4], struct of 4 ints, short[4]: 69.57, frame 0x54, ebp=this, `lea ebx,[ebp+0x28]` as target). Lead: a real 4+-member local in the RA2-specific code; worth about 12 points.
- Not attempted: Rocket 0x63DE10, Rocket Move_To 0x63EA80, Tunnel Stop_Moving 0x6EFDE0.

## Scout805 (2026-11-06, closed; Tier 0 measurement, tool and results in build/class-work/Scout805/)
- TibSun archive compiled unchanged (405 files, all five option variants, VS6 CD1 system headers in Scout805/vc98/, `/DWIN32 /MT`), bodies searched with relocation sites masked: 8,559 exact at known entries (557,211 B), of which 8,539 already accepted. Unaccepted exact: 20 entries, 2,047 B; plain C, not parked, not library: ??_H 0x40AED0, ??_I 0x40AF00 (compiler iterators), IPXConnClass::Start_Listening 0x523C80 (/Gr), Matrix3D ctor 0x58FF50 (Windows range), TTimerClass<SystemTimerClass>::operator int 0x5CFDB0. `__asm` sources (ledger, not C): LCW_Comp 0x534D40, RDTSC 0x5ABF60, Get_RDTSC_CPU_Speed 0x5ABF70.
- Short-bound full matches: `_LCW_Uncompress` 0x535530 (482 B vs Ghidra bound 17, plain C) needs an independent bound; mapgen `_$E204` 0x58B420 (9,537 B) is codex1 R1224, already exact on Windows.
- Near hints: GScreenClass::Input 0x4E09D0 (197 B, one vtable slot `call [eax+0x38]`), MSEngine::Add_Update_Rect 0x5B3110 (650 B, two instructions; also a YR twin).
- Conclusion: about 0.5 KB clean yield; no dedicated batch. Rerun: tier0_scan.py (about 2.5 min; --no-compile rescans).

## Scout806 (2026-11-06, closed; 0 B; NOTES, scan tools and keep/ in build/class-work/Scout806/)
- Static 0x5F2B50 86.15 unchanged (Scout786 keep/st_hto_8615.cpp). Diff only 0x22F-0x2A8: block A, target imul dest H (eax) and Width stored after the imul, ours stores Width first; block B, target loads client.right first, ours bottom. Accepted 0x5FE490 has the target form under the same header, so the cause is context. A 2-use lab local after each of 149 proc statements never gives either form (best 86.01). Not tried: the same scan over the inline helpers above the proc. Static's lookups inline the hash through the dictionary pointer, so Scout800's Get_Value form does not apply. Flag at landing: 0x497 dead lookup and dead Owner_And_ID result.
- ScrollBar 0x5F9FB0 70.63, loose 78.87, shape 98.06 (keep/sb_i1_7063.cpp): blend loop as an index loop gives the target's biased pointer and frees ebp for parent_record through 0x58F. Left: frame 0xF0 vs 0xF4 slot ties (map in NOTES), up/down arrow Rect register order 0x947-0xA72. Rule before landing: found_record/record view alias. ListBox not reached (Scout800 49.91).

## Scout803 (2026-11-06, closed; 10 rounds about 17.4 KB delivered from ra2-decomp twins; NOTES and w/ in build/class-work/Scout803/)
- OWNER DECISION: statements taken from a matched source of a byte-identical twin (ra2-decomp) count as twin-shaped even where they look dead locally. Mark_Fill_Area 0x567710 keeps the twin's unused `bool legal = In_Radar(adjacent); bool legal2 = In_Radar(cell);` (pure inline, no bytes, their budget keeps region_cells.Add a call); flagged. Without them 84.49.
- Parked: Place_Tiberium 0x47C3A0 98.91 (w/pt2.cpp, one eax/ebx swap in the inlined Union); Try_Diagonal_Shortcut 0x428CF0 98.01 (w/td0.cpp, last Adjacent_Cell operand order; rebase on r9); Next_Flaming_Guy_Coord 0x4237B0 96.95 (w/fg0.cpp; twin head w/fg2.cpp shape 100, x/y in ebx/edi). Not attempted: AudioServiceAllEvents 0x4041B0 (Audio429 overlay rebase), Seed_Land_Type2 0x57C9E0 (Windows range).
- Trap: the refusal "Unsupported/unbound/cross-extent relocation" names no symbol; list relocations with coff.py on a KEEP=1 compile, and bind any local COMDAT with a nonzero section.

## Scout807 (2026-11-06, closed; 4 rounds 3,380 B + 52 B seed takeovers from ra2-decomp twins; NOTES and w/ in build/class-work/Scout807/)
- OWNER DECISION: r2's `allow_split: true` stands (population-42 is a 183-row seed sweep with some hand-written rows; only seed 0x613310 leaves it); the twin's `goto fits` in Mission_Fits and a file-static Is_Techno in ra2-decomp's AbstractClass form are twin-shaped. Flagged.
- OWNER DECISION, PENDING LEDGER: Main_Game 0x481BF0's twin contains an `__asm` block storing esp, ebp and a return label into the ExceptionReturn globals. Not a C candidate under the no-inline-asm rule; it belongs to the evidenced handwritten-assembly category, which needs ledger support before it can land. Parked.
- Parked: Destroy 0x6130B0 77.68 (w/pd0.cpp; original inlines 0x612EC0 one level deeper; try 0x6144F0 as the twin's free fastcall, needs a rename); Get_Obstacle 0x4BBAF0 74.67, shape 98.31 (w/go7.cpp; frame 0x28 vs 0x1C, Center_Coord return buffers); FlyLocomotion Move_To 0x4BC3E0 40.14 (w/mt0.cpp; second Query_From 0x4BFC20 inlines in ours; @ref for unknown_coord_865df8 must be the non-const mangle); Desired_Load_Dir 0x704730 twin 68.77 (Scout708 78.93 stays best); Try_Diagonal_Shortcut 0x428CF0 98.01 on HEAD. Not attempted: Fill_Rect 0x7743C0 (surface family), audioStart 0x40A260, AudioServiceAllEvents 0x4041B0, Scatter 0x504120, JumpJet_To_Walk 0x508AB0.

## Scout808 (2026-11-06, closed; twin map against ra2-decomp ca9b8ad; tools and tables in build/class-work/Scout808/, copies in build/ra2decomp/)
- Strict-mask identical twins: 74 functions, 17,505 B (57 unique and 16 B or more, 17,131 B; 21 new since 4453ab030); every row's extent equals their manifest and functions.csv size. 30 rows of the old list are not identical under the stricter mask (moved to near-twins.md). 408 more unaccepted functions (94,756 B) have identical YR twins ra2-decomp has not matched yet.
- Near twins: 111 rows, 77,347 B; 21 layout twins (same length, boundaries and opcodes, only immediates or displacements differ; 12,952 B) and 90 fuzzy rows. Top: Plan_Route 0x707F60, ScrollBarHandler 0x5F9FB0 (0.970), TrackBarHandler 0x5FB270 (layout), Recalc_Attributes 0x472540 (0.965), IPX_Call_Back 0x482110, Read_Game_Modes 0x5B8490 (0.960).
- Short Ghidra bounds where our bytes equal a longer YR body: 0x586B40 Create_Urban_Area (29 vs 1,913), 0x77D0C0, 0x77D5B0, 0x575D20 Create_Zone_Region (19 vs 726), 0x6A88A0 Draw_Tile_Shadows (270 vs 619), 0x77EDD0, 0x781130, 0x535530 _LCW_Uncompress, 0x5C2DA0 _DrawMessage (65 vs 384), 0x408760; each needs an independent bound.
- False twins (YR adds code): 0x504120 Scatter, 0x54E8D0 Close_Object, 0x581EE0, 0x585DC0, 0x6F7020, 0x6F71E0.

## Scout810 (2026-11-06, closed after the twin-lane stop; 3,489 B delivered: TrackBarHandler 0x5FB270 from ra2-decomp 0x0061D950; NOTES in build/class-work/Scout810/)
- Flag: trackbar state at record +0xE8..+0x108 read through a row-local view struct (owner_draw_dialog_control.hpp is fragile for 0x73FEE0); twin's `int maximum` kept; MAKEWPARAM written out.
- Next on near misses whose only diffs are slot or register swaps: a declaration-order permutation of real locals (TrackBarHandler went 98.62 to 100 that way). Untried there: Place_Tiberium 0x47C3A0 98.91, Try_Diagonal_Shortcut 0x428CF0 98.01. Read_Game_Modes 0x5B8490 twin-shaped draft w/rg0.cpp not compiled (best existing LoadDlg485 71.06).

## Scout809 (2026-11-06, closed; 9 rounds, 13 rows, 4,206 B from ra2-decomp twins under 500 B; NOTES and w/ in build/class-work/Scout809/)
- Flags: r1 rows carry real bounds (inventory 464/258 B too short); r3 and r4 rewrite accepted rows into the twin's form (still exact); twin-shaped statements kept in r2 (`config`), r4 (if/else with the same call in both arms), r5 (`v = velocity`), r7 (`cx`); r7 binds Map_Character 0x59E960 by explicit @ref (seed still stdcall in Ghidra, thiscall here).
- Rename wanted: Fast_Asin 0x4BA580 and Fast_Acos 0x4BA550 look swapped (twin's acos is 0x4BA580).
- Parked: Quaternion operator* 0x622400 99.14 (early `pop esi`); Pitch_To_Target 0x63DE10 88.89 (inline copy in Process 0x63DE90); GScreen Get_Input 0x4E09D0 82.81, layout 98.44 (this/input swapped; maybe KeyNumType& signature); Audio_Queue_Update 0x4090E0 54.55 (frame 4 vs 8); Audio_Events_Shutdown 0x403F80 53.11 (needs AUDIO_EVENT_*_INLINE macros as inline functions); WDTState 0x72BEF0 23.85 (vector_class.hpp operator= split). Need a signature first: LineTrail::Draw 0x5395C0 (DSurface 0x4AE9C0 undeclared), IPXConn Start_Listening 0x523C80 (Open_Socket bool, __fastcall).

## Scout811 (2026-11-06, closed; 0 B; perm.py/perm2.py declaration-order sweep and cfg/ in build/class-work/Scout811/)
- Declaration order moved no row: Try_Diagonal 98.01, Place_Tiberium 98.91, Wave 98.18, IPX 97.99, Explosion_Damage 97.92 (pure [0x20]/[0x24] slot swap by weight), Radar 97.35, Next_Flaming_Guy 96.95, Static 86.15 flat; Mech not sweepable (block-scoped initializers). Bounce 0x4370E0 now 99.77 (w/ba0.cpp with the 2.5 @ref): one read left, target `fld [ebx+8]` through the velocity reference, ours `[esi+0x2c]`; TibSun's `velocity.Z = velocity.Z - Gravity` gives the read but swaps ebx/ebp (best 95.26). Other open rows at 95+: 0x569320, 0x67E210, 0x68CF90, 0x6F81B0, 0x622400 (scheduling/temp/load order).

## Scout812 (2026-11-06; NOTES, tools and cfg/ in build/class-work/Scout812/)
- Plan_Route 0x707F60 (6,185 B): clean 91.78 to 99.90 with no probes or alias (w/pr_twin_9990.cpp, from ra2-decomp 0x7447B0 twin shape; overlay h/shared guarded by RA2_UNIT_PLAN_ROUTE; needs RA2_COORD_AS_CELL for population-4168). Left: two count-store-first blocks at 0x5FD and 0x15FC (target loads the count and stores it before loading the vector); K-sweeps and ten call forms flat. Being checked against YR bytes.
- Fire_At 0x6CA890 83.80 (shape 99.83) and Exit_Object 0x440520 91.93 unchanged (64 declaration orders flat). Per_Cell_Process not attempted.
- YR check: retail gamemd.exe 0x7447B0 has the same two count-store-first blocks (+0x602, +0x1617), so ra2-decomp's text with their headers and SP3 produces them; ours does not. Their in-class vector accessors, using-declarations, const Map operator[], signed index, default args and /GR: flat. /Gr fails on object_type.hpp. Next: compile their unit.cpp in their toolchain and bisect declarations.

## Scout813 (2026-11-06, closed; 4,152 B: ScrollBar 0x5F9FB0 from ra2-decomp 0x0061C690; NOTES and w/ in build/class-work/Scout813/)
- OWNER DECISION: Get_Record in owner_draw_dialog_control.hpp passes `(unsigned int const &)window` under the existing RA2_COMBO_DROP_UNIT macro (the twin's Find_Data(HWND) by-reference key copy order); unguarded it moves Print_CRCs 0x62A360. Whole-record view struct UnknownScrollBarRecord and a row-local tagSCROLLINFO accepted, flagged.
- Closed by: the twin's statement shapes (71.84), `POINT click` for the button-down coordinates (two int locals shared a slot; frame 0xF0 to 0xF4, 98.84), then the key copy order. diff_candidate tops out near 98.91 on rows with switch tables ($L relocations); trust check_plans.
- Static 0x5F2B50 86.15 unchanged (BSurface block; Button 0x5F42D0 has the target's `inc eax; inc ecx` form, TrackBar and 0x5F0586 the lea form). ComboBox 75.93 to 75.30 under the new header (write its two Get_Record calls with the plain cast if needed). NewEdit 0x5F22A0 draft stale. No twin source for ListBox, 0x5F0F40, 0x5F0320, 0x5EE460.

## Scout814 (2026-11-06, closed; 2,738 B: Recalc_Attributes 0x472540 from ra2-decomp 0x0047D2B0; NOTES and w/ in build/class-work/Scout814/)
- Flags accepted: `Cell pos;` declared once before the shadow-caster loop (the twin's in-loop init schedules the sum before the push, 81.70); file-local extern facing table at 0x7D2B08 (0x4749C0 precedent); guarded header additions under RA2_CELL_RECALC_ATTRIBUTES (Land_Type 0x529300, IsAnimAttached bit 17, tunnel-set externs). The twin's `int tunnel_dir = -1` block fixed the whole-function ebx/ebp swap. Later rename: Unknown_00472540 to Recalc_Attributes.
- Draw_Placement_Cursor 0x473F20 70.18 to 89.63 (w/cu1.cpp with 0x471830 from w/lp.cpp, needs RA2_TACTICAL_PLACEMENT; stacks on r1): the original inlines Find_Object(0x24) there and ours runs out of inline budget; find what our cursor spends that the original does not. Place_Tiberium 98.91 and Reduce_Tiberium 0x475DB0 76.24: inlined Union register difference. Not attempted: Place_Veins, Is_Clear_To_Build 0x4718B0 71.99, 0x474260 (looks handwritten asm).
- COMPILER FINDING (Scout812): Plan_Route 0x707F60 is 100.00 with VC6 SP3's C2.DLL (12.00.8447 backend) and 99.90 with the project's RTM 8168 C2.DLL; mixed folders show the backend alone decides (our CL/C1/C1XX + SP3 C2: the target's two count-store-first tails; SP3 front end + our C2: none). SP3's C2 left 424 accepted rows in populations 4168, 4077 and 4161 unchanged. Held row: build/class-work/Scout812/hold/ (needs RA2_UNIT_PLAN_ROUTE and RA2_COORD_AS_CELL in population-4168's first row 0x6D9850). PENDING: Scout816 full exact build with SP3 C2, then a user decision on the project compiler.
- COMPILER EVIDENCE (Scout816): full builds with SP3 C2 (A) and full SP3 (B) both verify 17,841 of 17,861 sources; the other 20 are 17 container rows (groups 022/023) refused only because the closed compiler-output policy pins `@comp.id` (8168 vs 8447; code identical) and 3 rows with an unsigned loop bound (0x40DB60, 0x40DB90, 0x65D370+0x19D) whose signed forms (`(int)(sizeof/sizeof)`, `int variable`) are 100 under RTM, A and B. B's front end only reorders emission. Rich header: 505 C++ objects at 8447; the 12 C++ and 190 C objects at 8168 are LIBCMT members (CRT tail 0x781C8C+), so all game C++ was compiled with SP3. Tools and staged compilers: build/class-work/Scout816/ (cc/A, cc/B, vbuild.py, allcmp.py), C:\ra2\remote-sp3c2 and C:\ra2\remote-sp3. PENDING user decision on moving the project compiler to SP3.

## Scout815 (2026-11-06, closed; 4,474 B: Cloaking_AI 0x44FB50 and Mark 0x43BFC0 from ra2-decomp; RA2_COORD_TPOINT3D for population-4161; NOTES in build/class-work/Scout815/)
- OWNER DECISION, flagged: RawCoordStruct as field +0x5CC (Scout697 hypothesis; Run_Delayed_Fire's member copy needs it); Cloak writes Enable_Cloak_Generator out at its one site (twin calls the member); `(unsigned short)unknown_5c4` cast (header form would declare the field unsigned short); `&CoordStruct(newcell)` temporary passed to slot 53 (twin passes by reference); first row includes shared/isometric_tile_type.hpp. TPOINT3D's 2026-11-04 condition met: Docking 0x4440E0 and Mission_Deconstruction 0x445B30 now exact in twin/TibSun form.
- Mechanism: a caller can fail to expand a later row only because of how that row is written; Update_Anim_Appearance 0x44D190 rewritten as the twin's calls to its real helpers lets Mark expand it. Under TPOINT3D an inlined Coord sum emits the TPoint3D ctor COMDAT; such rows need `@ref ??0?$TPoint3D@H@@QAE@HHH@Z=0041b630`.
- Rest: Exit_Object 83.56 under the new unit (91.93 on the old HEAD form); Unlimbo 0x43D3A0 97.61 (foundation Cell sum called out of line at +0x669); Barrel_Pitch 0x43B7E0 99.42 (port Scout712's hb overlay onto the new headers); Missile 0x448400 97.75, Take_Damage 81, Captured 78.23, Mission_Attack 81.79, 0x4386F0 82.58 not attempted. Renames later: slot234 Cloaking_AI, slot71 Mark, 0x44d190 Update_Anim_Appearance.

## Scout817 (2026-11-06, closed; 0 B; NOTES, overlays h/ htd/ and w/ in build/class-work/Scout817/)
- RTM and SP3 gave identical scores on every Building leftover: Barrel_Pitch 0x43B7E0 99.42 (w/bar5.cpp, twin-like discarded calls; edx vs ecx copy-out at 0x1C3), Missile 0x448400 97.82, Unlimbo 0x43D3A0 97.61, Take_Damage 0x43EE70 81.11, Captured 0x444660 78.23 (still needs `#pragma auto_inline(off)`). Mission_Attack, 0x4386F0 not attempted.
- Take_Damage mechanism: the original calls the TPoint3D ctor 0x41B630 out of line at both contact-distance sites only when the coordinate difference is inlined three levels deep (`helper(a,b) { return a-b; }`); td4 + hs4 get both calls right (79.95) but frame 0xA4 vs 0x8C. Psi detector 0x4386F0 shows the same out-of-line ctor and Length 0x41B780 pattern: likely one source form. Captured next: rewrite on TibSun building.cpp:4212 shape with RA2's Reestablish vector.

## Scout818 (2026-11-06, closed; SP3 rescore of 60 parked rows at 90+; rescore.md and tools in build/class-work/Scout818/)
- SP3 moved no parked row; every reproducible draft returned its recorded score. Urban 0x587CF0 is now 100.00 on HEAD under both compilers (HEAD context; draft build/class-work/Scout661/w/u0.cpp, population-4228; counter-fragile, needs check_plans and fragile_probe): Windows range, handed to Windows.
- Stale or not reconstructed: 0x427110, 0x6819A0, 0x6C5270, 0x6C5570, 0x6C89C0, 0x74E5E0 (overlays no longer compile on HEAD); Damage_Low_Bridge family 0x55DEF0/0x55E410/0x55F020/0x55F540 (98.73). Exit_Object now 84.22 on HEAD (Building unit drift after Scout815). Several rows need an explicit --symbol to score (list in rescore.md).

## Scout820 (2026-11-06, closed; 4,302 B: OnUserList 0x760C00, 0x753F10, Read_Game_Modes 0x5B8490 from ra2-decomp twins; rename Read_Game_Modes_5b8490; NOTES in build/class-work/Scout820/)
- Flags: 0x753F10 declares `extern bool unknown_7fd354;` in the row (0x759370 precedent); Read_Game_Modes passes file/line pairs as literals instead of the twin's `#line`/`__FILE__` (same bytes; #line would renumber later rows); its `INIClass ini;` needs `@ref ??0GenericList@@QAE@XZ=00490e80` and `??_GINIClass@@UAEPAXI@Z=004deef0` (a missing COMDAT binding is reported as unaccounted bytes on another row).
- Parked: Session ctor 0x66E380 99.72 only via an undeliverable alias (twin order 99.15, best of 60 store orders 99.44); IPX Service 0x525F60 97.99 under SP3. IPX_Call_Back 0x482110 (2,438 B) not drafted; NOTES has a full resume map (session_state.hpp additions under a unit macro in population-2940's first row 0x481650; 0x482AA0 atexit seed takeover).

## Scout819 (2026-11-06, closed; 1,324 B: TechnoClass Cloaking_AI 0x6C89C0 from ra2-decomp 0x006FB740; NOTES in build/class-work/Scout819/)
- OWNER DECISION, flagged: CDTimerClass full-body `operator long`/`operator()` (TibSun timer.h form) guarded by RA2_CDTIMER_CONVERSION_VALUE_BODY in population-4086; 0x6D8820 uses the twin's file-local `Timer_Left` helper (YR 0x0070E5A0) so 0x4A4D20 binds as `??R`; Draw_Post_Render's @ref moves to `??B<System>=004de200` with unchanged code. Open naming question: other units still bind `?Value@<Frame>=0x453EB0`, this unit names it operator long; the exe does not settle it.
- Mechanism: case order sets the inline budget (twin's order 3,1,2 lets the local DynamicVectorClass base ctor inline; 89.83 to 99.51).
- Parked: Tunnel depth 0x6CFB60 92.31 (w/tz2.cpp); Laser 0x6C9DF0 78.05 (real body 560 B, inventory 368); Area_Modify 0x6C5270 96.38, Evaluate_Object 0x6C5570 91.70, Fire_At 83.80, Take_Damage 0x6CDC40 92.93 (switch-table ceiling, not worked). Not attempted: NoInit ctor 0x6C1F10 (try DVC members in the init list as `X(0, 0)`), 0x6C3F00, 0x6CD340, 0x6CFEA0, 0x6D0990, 0x6D5F40.

## Scout821 (2026-11-06, closed; 2,439 B: IPX_Call_Back 0x482110 + _$E65 0x482AA0 from ra2-decomp; NOTES in build/class-work/Scout821/)
- OWNER DECISION: the 0x481FB0 declaration rename (Service_Network_Handshake to `void __fastcall IPX_Call_Back()`) travels inside the population plan, since the function was never accepted and only that one source names it. Twin-shaped dead-looking statements kept (msg_ok initialisers, empty 0x10/0x13 cases); the twin's PacketTransport cast kept. LastMessage length 112 at +0x1E8A is a guess.
- Mechanism: the twin is __fastcall; every remaining miss was a `mov ecx/edx, imm` placed after the pushes.
- Parked: Draw_Fogged_Objects 0x4C1010 50.77 (w/fo1.cpp; original calls the CoordStruct ctor 0x41B630 out of line, frame 0x144 vs 0x12C, bib Draw_Shape shares the anim call); Bullet Draw_It 0x4610D0 99.27 (two scheduling misses); Create_Reinforcement 0x63A050 99.55 (loop 1's X sum loads the table operand first).

## Scout823 (2026-11-06, closed; 1,349 B: Close_Object 0x54E8D0 + _$E64 0x54EBC0, Set_WasUnderBridge_Flags 0x568B00 from ra2-decomp; NOTES in build/class-work/Scout823/)
- Flagged and accepted: Close_Object's trailing twin statement `Cell unused = cell + _offsets[0];` supplies the inline site the original has (Map388 needed an empty probe for it); RA2_COORD_LENGTH defined in the Map first row; map_techno.hpp TechnoClass stand-in grows (+0x1B8 int, +0x372 bool) with BuildingClass padding adjusted under RA2_MAP_CLOSE_OBJECT; three later rows renumber their _$E prefixes. Scout808 listed 0x54E8D0 as a false twin; the exact landing shows it was not. Rename later: Unknown_00568B00 to Set_WasUnderBridge_Flags.
- Damage_Low_Bridge family 0x55DEF0/0x55E410/0x55F020/0x55F540: its 98.73 depends on Spring walks written out to exceed the auto-inline size limit, which forces inlines out of line (not deliverable); no ra2-decomp source for the bodies. Closest_Edge_Cell 0x5689D0 60.00 (original reuses argument slots, frame 0xC vs 0x10).

## Scout822 (2026-11-06, closed; 0 B landed; HouseClass, population-4200; NOTES in build/class-work/Scout822/)
- HELD: Plan_Naval_Yard_Path 0x4EECB0 (2,278 B, RA2 only, no twin) is exact (d/r1), but adding any function definition before AI_Build_Defense 0x4F1190 flips its best/best_value reload (99.89), a unit-level counter; 0x4F1190 is exact again when the AI_Building 99.42 draft is also present. OWNER DECISION: land r1 together with AI_Building once AI_Building closes; no re-roll of the fragile 0x4F1190. Also to review then: the object-first Insert_After body changes to `Length() + GrowthStep` unguarded, while a guarded index-first overload keeps the VectorMax form for AI_Takeover site 1 (only bytes support two bodies).
- AI_Building 0x4E9660 99.42 (w/a0.cpp): one block, the node copy store order; the original has no alias link between the copy stores and `*node`. ra2-decomp stalled on the same block in YR.

## Scout825 (2026-11-06, closed; 0 B; InfantryClass and two Scout808 false-twin rows; NOTES and tools in build/class-work/Scout825/)
- Scatter 0x504120 (1,563 B; inventory 544 wrong) 94.14: a full twin (YR 0x51D0D0 differs only in offsets and one `push 0`); one miss, original `mov eax,[0xA41130]; imul eax,edi` vs ours `imul edi,[g]`; natural draft w/s11.cpp scores the same and can replace the steering-looking forms. JumpJet_To_Walk 0x508AB0 69.52 (this/memcmp registers; piggy temp release called out of line at 0x509860). Per_Cell_Process 93.45 and Tunnel_AI 60.32 not reopened (no twin source).
- 0x6F7020 77.52 (353 B; extent 179 short) and 0x6F71E0 73.33 are full layout twins of YR 0x732600/0x7327D0, not false twins. The twin keeps 0x6F7190 out of line by calling it through a separate `bool` prototype (callers test `al` on an int-returning function): a declaration question for the owner if it recurs. Scout808's false-twin list was cut short by wrong extents; treat it as unreliable.

## Scout824 (2026-11-06, closed; 656 B: Desired_Load_Dir 0x704730 from ra2-decomp 0x740B60; NOTES and keep/ in build/class-work/Scout824/)
- Tunnel_AI 0x6FAA30 42.86 to 50.39 (keep/tunnel_tu5_5039.cpp; needs RA2_COORD_LENGTH and RA2_COORD_PLUS_POINT2D as unit macros, not yet checked population-wide; original calls operator- 0x4348F0 out of line at the first Distance; frame 0x90 vs 0x70). Assign_Destination 0x7053F0 79.36 unchanged (frame +4; blockers as Scout780). Draw_Voxel 0x6FF690 50.91 (YR twin 0x73B470 much larger). 0x6FA20F (20 B, pass 5) looks like a bad bound one byte before HeaderStatics 0x6FA210.

## Scout826 (2026-11-06, closed; 1,680 B: Calculated_Cell 0x49A700 from ra2-decomp 0x004AA440; NOTES and tools in build/class-work/Scout826/)
- Dropship_Screen 0x4A6B90 (10,797 B) unchanged under SP3: 99.83 (ds_c4_9983), add order at 0x1171/0x11C6 is `candidates[candidate_index]` (the nested-member form would need the protected .Vector), lea order 0x2444, one register 0x1508. Set_Cursor_Pos 0x4994D0 78.48 (overlay h/shared/map_view.hpp). Mouse_Left_Up 0x49B0F0 (2,145 B code + 463 B tables to 0x49BB20, jt.py decodes them) 62.22; the two 0x6F6740 blocks are not tail-merged, likely two linker-folded functions.

## Scout828 (2026-11-06, closed; 0 B; switch-table audit; lscore.py and audit table in build/class-work/Scout828/)
- No parked switch row was secretly exact. With tables resolved: Missile 0x448400 99.77 (two schedule ties), Host_Dialog_Proc 0x5BEFE0 99.07 (Scout595 draft with ssn.cpp; schedule 0x8C-0xA6), RTactical Action 0x62FE30 98.72 (register swaps 0x349-0x370), Techno Take_Damage 0x6CDC40 93.87 (not a ceiling: the original's case-1 reload `mov edi,[esp+0x20]` at 0xB2F is missing), Sidebar 0x67F800 90.46, Exit_Object 84.49.

## Scout827 (2026-11-06, closed; 3,590 B: Audio_Ring_Destroy 0x408760, _DrawMessage 0x5C2DA0, Draw_Tile_Shadows 0x6A88A0, Wave Draw_NonMagnetic 0x7238B0 + _$E44 0x7241F0, all from ra2-decomp twins after independent bounds; NOTES in build/class-work/Scout827/)
- OWNER DECISION, flagged: r1 rewrites accepted Audio_Ring_Reset 0x408990 into the twin's file-static helper chain (its depth keeps Audio_Queue_Reset out of line in Destroy only); r2 writes SIZE as a nested `{long cx, cy}`; r3 gives both Draw_Tile_Shadows overloads full mangles and writes As_Coord out as the CoordStruct expression; r4 adds ra2-decomp's float `TPoint3D<T> : TPoint2D<T>` to point.hpp under RA2_WAVE_FLOAT_POINT3D, a second TPoint3D beside coord.hpp's RA2_COORD_TPOINT3D one (a unit defining both fails): accepted provisionally, unify later. This float point is what produces Wave's kept `fst [m]`.
- Renames later: Unknown_005C2DA0 to _DrawMessage, unknown_func_7238b0 to Draw_NonMagnetic; Fast_Asin 0x4BA580 / Fast_Acos 0x4BA550 swap still wanted.

## Scout829 (2026-11-06, closed; 0 B; NOTES and rs.py in build/class-work/Scout829/)
- Missile 0x448400 99.77 and Take_Damage 0x6CDC40 93.87 unchanged (jump table at 0x6CED7C: case 1 is its own label one reload ahead of the shared default). Host_Dialog_Proc 0x5BEFE0 99.07; lead: the natural x-first tooltip form w/hd1.cpp (twin MPlayer_Host_Dialog_Proc, netdlg2.cpp:1546) is shape 100 with one ebx/edi tie (92.20); compare the rest case by case with the twin.
- RTactical Action 0x62FE30 98.72. OWNER DECISION: an `unsigned bottom_edge` (99.74, still `jbe` vs `jle`) is not delivered: no evidence for the type, and it is not exact. The original keeps TibSun's X+Y sum computed once; find a natural signed form that blocks VC6's regrouping.
- Sidebar 0x67F800: BOARD line 15 hands Sidebar to codex2 (2026-11-04); Mac lanes stay off it.

## Scout831 (2026-11-06, closed; 0 B; bounds and drafts in build/class-work/Scout831/)
- Bounded, no twins: SuperClass::Place 0x69D850 (4,360 B code + 7-entry table, body 4,388) 79.05 lscore: the original calls the 0x434820 ctor, operator+ 0x69ECF0 and 0x69CB30 out of line in case 3 while case 4 inlines; a declared-only ctor plus about 35 more trailing inline sites reproduces it in the lab (w/lm40.cpp 74.68), so the natural source has more inline sites after case 3. MapRegionClass::Split_Region 0x56EF20 (4,012 B) 69.22. LoadProgressManager draw 0x535BF0 (3,978 B) 63.76; Scout691's draft has a second inline Pixel_To_RGB2 bound to 0x536ED0 that must go before anyone resumes it.

## Scout834 (2026-11-06, closed; 0 B; BulletClass, NOTES and ms.py in build/class-work/Scout834/)
- Only three Bullet gaps remain: AI 0x45F710 (6,448 B) structural 81.33 (w/ai5.cpp + overlay h3; dir mask form `UnknownDirStruct dir((unsigned short)((unknown_ed ? 0 : rot) << 8))` and TibSun's `(bool &)is_aircraft` reproduce two blocks; about 40 scattered blocks left, frame 0x190 vs 0x198); Draw_It 0x4610D0 99.27 (two scheduling misses); Shrapnel 0x462C50 (2,757 B) 88.69 (the original shares slot 0x4C between the first loop's Map[] Cell temp and the inlined Create_Bullet's bullet; frame 0xB0 vs 0xA8).

## Scout835 (2026-11-06, closed; 988 B: Next_Flaming_Guy_Coord 0x4237B0 from ra2-decomp 0x00425D10; NOTES in build/class-work/Scout835/)
- AnimClass AI 0x421710 (3,625 B) 99.61, shape 100: the Union Y-bottom compare puts rect2's sum in ebp and the result sum in eax, ours swaps them; looks like a tie (Windows spent about 106 minutes too). BuildingLight AI 0x433970 78.88 (frame 0xC4 vs 0xB4; separate Kind_Of()==0xF call before the ==1 test at +0x610). BuildingLight Draw_It 0x433380 66.29 not attempted.
- Lesson: a draft scored standalone without the first row's defines can be exact standalone and fail joined (100 vs 79.02); score in the joined population. Renames later: unknown_func_4237b0 to Next_Flaming_Guy_Coord, unknown_func_423b90 to Is_Valid_Flaming_Guy_Cell.

## Scout833 (2026-11-06, closed; 0 B; OwnerDraw hole 0x5F4BA0; NOTES and keep/ in build/class-work/Scout833/)
- Bounds: the hole now holds only ComboBox 0x5F4BA0 (length 6,895 incl. tables) and ListBox 0x5F6690 (14,618); 0x5F5450 and 0x5F7170 are interior instructions, not functions.
- ComboBox 78.38 (keep/y5_7838.cpp): Set_Item_Height inline helper (an extra inline site after case 0x14F makes Remove's temp-record dtor call ??_GWideString 0x601430 out of line: the budget is spent from the end backwards), POINT in the 0x4E8 case, `limit` removed (+2.23), y passed as an expression. Left: frame layout (display needs more weight) and `data` kept in memory after `new BSurface`.
- ListBox 49.60: the target calls nine helpers out of line that the draft inlines (wlib list 0x602360, 0x6023F0, 0x602730; cell dtor 0x601410; Key_Hash 0x601C30, 0x602020; 0x600350; 0x601430). Next: write the list operations as calls to those real members instead of draft-local templates, then tune with natural sites near the end.

## Scout832 (2026-11-06, closed; 7 rounds, 9 rows, 3,211 B from ra2-decomp twins: Branch_Color 0x6127E0, Loop_Color 0x6129B0, 0x615DE0, Planning_Path_Append 0x6165A0, Get_Movement_Cost 0x427110, Compute_Rects 0x5359E0, Text_Origin 0x535AB0, Tunnel Stop_Moving 0x6EFDE0; ranked list in build/class-work/Scout832/ranked.txt)
- Flags accepted: r1/r2 final return in an `else { RGBClass color ...; }` arm so the colour locals share the original's slot (flat tail 99.28); r3 rewrites four accepted planning rows into twin form and keeps the twin's two `goto fail`; r5 keeps cost/bridge tables as file-level externs (twin: function-local statics) and renumbers 0x428370's statics (`$S43`, `_$E44`); r6/r7 retype the LoadProgress areas as Rect under RA2_LOAD_PROGRESS_RECTS and r7 casts `(Point2D const *)&unknown_18`; r8 uses a row-local double-sqrt Point_Length for the twin's Point2D::Length.
- Parked: audioStart 0x40A260 97.33 (w/cs3.cpp; one store/load order after Setup_Decoder); AudioEventCloseDown 0x403F80 98.25 (w/ae1.cpp; list head loaded before the Ready test in the inlined Free_Stopped); Veinhole Draw_It 0x710880 81.32; Rocket Move_To 0x63EA80 59.32. Not attempted: Select_Game, AudioServiceAllEvents, Destroy 0x6130B0 (rename 0x6144F0 first), Scenario NoInit ctor 0x65B780, Power Draw_It.

## Scout837 (2026-11-06, closed; 0 B; locomotor family parked; NOTES and sc.py in build/class-work/Scout837/)
- Fly Move_To 0x4BC3E0 40.14 to 60.67 (w/fm1.cpp). OWNER DECISION: the original's IFlyControl pointer behaves as a real comip `_com_ptr_t` with every member inline (VC6 refuses the deeper levels: Query_From and operator==(int) out of line inside the inlined Is_Locked_To_Straight_Flight, inline at Move_To's own sites). That is a real library template, so a lane may convert fly_control_ptr.hpp to it under a unit macro, provided every re-landed row (0x4BFA10, Movement_AI 0x4BCD50, Nearing_Target 0x4BE720, 0x4BF8F0, COMDAT emissions 0x4BFB90/0x4BFBC0/0x4BFC20, dropping 0x4BFBC0's auto_inline pragma) stays exact; lab h/c1 + w/fc1.cpp + w/il4.cpp gets the frame and every call but one (54.77).
- Tunnel Stop_Moving landed via Scout832 r8. Rocket 0x63DE10 89.13 (imul register order), Rocket Move_To 0x63EA80 59.32, Ship Draw_Matrix 0x676010 waits on the Matrix3D-guard rulings; Mech and Walk not reached (no YR twins). Family parked under the stop rule.

## Scout840 (2026-11-06, closed; 0 B; census on HEAD in build/class-work/Scout840/census.md)
- 96 unrecovered game functions of 1 KB or more total 228,440 B, and every one of 2 KB or more already has a draft and a plateau. Netshare reopened under SP3: Upload_Map_Preview 0x5C7EF0 76.63 (c/u1.cpp; zero register vs the original's packet size in ebx; Z3/NAT/IP block placement), 0x5CBF20 43.91 (c/b0.cpp; register roles from the first block), Receive_Game_Options 0x5C3FF0 64.86 unchanged. Landing 0x5C7EF0 would need WolUnknownIdentifier and unknown_identifier_a71b18 moved from wol_sink.hpp to wol_chat.hpp.

## Scout836 (2026-11-06, closed; 849 B landed: Map global/??_GMouseClass/atexit 0x40D060-0x40D160, Power Draw_It 0x61C8C0; NOTES in build/class-work/Scout836/)
- OWNER DECISION, HELD: RTactical Action 0x62FE30 (1,225 B incl. tables, d/r1) is exact only with `adjust = cell.X + cell.Y - (unsigned)bottom_edge;`. VC6 regroups int `(X+Y)-b` as `(Y-b)+X` and loses the sum shared with the signed test; any unsigned operand keeps it. No evidence yet for which operand was unsigned in the original, so the cast is not delivered (same ruling as Scout829). Land it when a header or the original's types show an unsigned field there (check MapClass size fields and TibSun's declarations).
- Flags accepted on r2: user-declared `~MouseClass() {}` (the original stores only the two MouseClass vptrs), sidebar.hpp's strip stage becomes TibSun's StageClass (codex2's header; whole build exact; codex2 told), 32 vtable/slot @refs. Catalog cleanup wanted: some rows bind `??_H` to 0x40AF00, but its bytes are at 0x40AED0. r3 keeps the twin's dead equal-arm y offset that produces the original's eax compute then `mov ebx,eax`.
- Radar 0x634670 97.35: its best draft mixes GetDlgItem and Get_Item with a file-static Send_Message wrapper; check that form's legitimacy before more time. GScreen Get_Input 0x4E09D0 82.81 not retried. Later: move Map leaf rows 0x40D100/110/130/150/1D0 and GameMap 0x40D0D0/0x40D0F0 into population-167.
- Lead for 0x62FE30: TibSun radar.cpp:624-653 computes the edges as int locals from TacticalRect and ISO_TILE_PIXEL_W/H. If RA2's edge is written as an expression whose divisor or constant is unsigned (an unsigned ISO tile constant, a sizeof-derived constant, or an unsigned Rect field), the subtraction becomes unsigned naturally. Check how RA2 headers define the tile pixel constants and TacticalRect's field types before ruling on a cast.

## Scout838 (2026-11-06, closed; 0 B; ListBox 0x5F6690 parked at 49.60; NOTES, cs.py, pr.py in build/class-work/Scout838/)
- Matching more of the target's out-of-line calls lowered the score (register and frame churn dominates); judge ListBox by the ordered call-target diff (cs.py). Key_Hash 0x601C30/0x602020 and Shrink_Vector 0x6023F0 match in keep/a5; Grow_Vector 0x602360 x2, the cell dtor 0x601410 (we emit ??_G(0), the target calls ??1 in clear() loops), the teardown 0x602730/0x600350/0x601430, and copies 0x6025A0/0x601780/0x601850/0x601490 still differ. Arms are laid out in source order: do not reorder.
- OWNER DECISION: the window-proc table at 0xA73688 must have one class model; unify UnknownWindowProcIndex (owner_draw_dialog_control.hpp, used by 0x5EAD20) into the WolDictionary<HWND,WNDPROC> model under a unit macro, provided every population row stays exact. Approved for a later round: owner_draw_list.hpp under RA2_OWNERDRAW_LIST_BOX (the two list structs moved out of rows 0x601490 and 0x6025A0), wol_array_list.hpp additions under RA2_WOL_ARRAY_LIST_SET_SIZE, rows 0x602360 and 0x601850 rewritten from wrapper to full wlib body if byte-identical; UnknownListEntry_602480 merges into UnknownListState_6025a0 by a rename spec.
- Budget model refinements: root budget 2*S clamped to [1000, 35000]; a callee's IL size is a signed 16-bit word (lab probes above 32767 wrap). The target is more generous early and stingier in late arms while still inlining the teardown Removes: its late arms must see more depth-1 sites after them or reach members one level deeper.

## Scout843 (2026-11-06, closed; 0 B; the unit was empty: build/class-work/Scout843/)
- Every slot of the seven container template vtables is accepted; build/classes/classes.md's "remaining bytes" counts vptr writers (game functions inlining vector ctors/dtors) and three phantom inventory entries inside accepted regions (0x46B4B0 in 0x46B460, 0x603FF6 in 0x603FD0, 0x604B61 in 0x604AD0): class_inventory or the inventory should drop them. Scenario NoInit ctor 0x65B780 64.00 (original calls the three DynamicVectorClass(0,0) ctors 0x6634E0, 0x46D1F0 x2 out of line; untried: the full Westwood BasicTimerClass hierarchy).
- Readability project for later: 968 accepted rows (31,516 B) are referenced elsewhere by their real template names but still accepted under seed names (x/template_seed_aliases.txt); converting them is a rename-and-emission family, no byte credit.

## Scout839 (2026-11-06, closed; 3,036 B: audio Events_Shutdown 0x403F80, Events_Update 0x4041B0, Is_Paused 0x4054A0, DS_Channel_Start 0x40A260, Queue_Update 0x4090E0, ??_I 0x40AF00, UnVQ1_4x4_Table 0x70BF60, from ra2-decomp twins; NOTES in build/class-work/Scout839/)
- Flags accepted: Audio_Event_List as a file static (twin's `static ListHead audioEvents`); twin's dead processed_events counter; `(int)` cast setting unknown_148 (twin has `AudioSample * volatile`); literal 0x10 interrupt flag; Audio_Find_Listed result cast; `int volatile unknown_cc` (twin's volatile next_frame_called; only +0xCC so far, provisional); Queue_Update's row-local copy of STM_next_sbuffer duplicates AudioStreamNode::Ring_Next (unify later); ??_I placed with ??_EWstring's population though the twin's COMDAT block belongs to the astar unit.
- The audio range 0x401000-0x40B000 now lacks only Audio_Event_Create 0x405170 70.27 (not an identical twin: RA2 adds an operator new fallback flagged 0x80). Parked: UnVQ2_4x2_Table 0x70BBC0 48.66, UnVQ1_4x2_Table 0x70C0A0 64.24. `??_H` 0x40AED0 as a comment-only row was refused in pop-2186 (other rows emit their own ??_H copy).

## Scout842 (2026-11-06, closed; 0 B; NOTES and tools in build/class-work/Scout842/)
- RTactical 0x62FE30: the original's edge block is all signed (idiv-by-60 via imul 0x88888889), every operand is int in our headers, and accepted rows write the tile sizes as int 60/30: no evidence for an unsigned operand, so the `(unsigned)` cast stays undelivered. Lead: ra2-decomp's YR twin 0x6539D0 matches with the plain all-int TibSun form under /O2 /Ob2 /Gr /GR /MT (same SP3 C2). Score the all-int form under each of our option variants (and a no-/G5 variant if one exists) before anything else; regrouping may depend on /G5 tuning.
- Explosion_Damage 0x47E2C0 97.92: a 4-byte frame-slot tie ({rings, &damage, Fetch_CellID temps} at 0x20 vs {m, j, rocker} at 0x24); more natural bases w/e_p1.cpp and w/e_t1.cpp at the same score. Per_Cell_Process 0x500AA0: its 93.45 was a lab score (As_Building emits code the target lacks); natural best 86.18 (w/p_mn1.cpp with TibSun's MIN macro), building in ebx vs our edi.

## Scout841 (2026-11-06, closed; 0 B; Map bridge damage; NOTES and cdiff.py in build/class-work/Scout841/)
- Damage_High_Bridge 0x559000 (3,402 B + tables) 51.10 and Damage_Train_Bridge 0x5539B0 (3,421 B + tables) 66.13 under SP3. Call sequence solved: the originals call operator+ 0x42ADD0 out of line only in the two walk loops and the EW Destroy_*_Connections pair, the NS pair inline, both DVC dtors call Clear 0x42CFB0; w/best_dh_V6.cpp reproduces every call (EW block first in source, YR-sibling `Map[middle + Cell(-1,-1)]` idioms, Facing_Sub in all six cases). Left: register allocation (0x559000: original keeps this in ebp, cell in ebx, flags spilled; 0x5539B0: reject chain reloads 0xA52E70 base, edi/ebx swap in the switch). Untried: a switch position scan and the Ob2Apply519 budget probe.

## Scout845 (2026-11-06, closed; 0 B; VQA library region map in build/class-work/Scout845/NOTES.md)
- The 0x77EDD0-0x781571 hole (12,005 B, the census "VQ/library tail") is all handwritten assembly with ra2-decomp .asm twins (AudioUnzap/Decompress_Frame, Clip_Rect, Confine_Rect, set_control_word, __ftol, Get_CPU_Clock, Iso_Blit_Asm2, sosCODEC, Asm_Ripple_Deform_Points, ASM_UnVQ_*, OLD_VQA_LCW_Uncompress): evidenced-assembly ledger, no C candidates. VQA_Reset 0x77C7D0 75.68 (ra2-decomp parks its YR twin at 97.2 on the same register choice).
- UnVQ1_4x2_Table 0x70C0A0 75.95 (w/u21.cpp; block layout now matches via TibSun unvqtblc.cpp's if-chain and the twin's goto around the count check) and UnVQ2_4x2_Table 0x70BBC0 57.38 (w/t7.cpp; the original keeps the output cursor in its argument slot). Both carry the twin's goto/label shape (flag if promoted).

## Scout846 (2026-11-06, closed; 0 B; option-variant table in build/class-work/Scout846/NOTES.md)
- No parked tie row moves under another option set (g6, o1, gr, ob1, GR): RTactical's all-int form is 94.09 under every variant including /Gr, so the YR twin's flags do not explain it; the cast stays held. All tested populations use g5. Under /Gr object_type.hpp:95 `operator delete` and vector_class.hpp:69 placement new fail C2373 without `__cdecl` (only matters if /Gr is ever wanted).
- Explosion_Damage 0x47E2C0: the miss is exactly two frame slots swapped (m/j at 0x20 vs rings/damage/Cell temps at 0x24; the fild offsets are esp shifts). Resume: one more surviving reference to a rings-slot member, or one fewer for m/j, with no code change. Quat: only 0x622290 (368 B, rotate helper from Conjugate and operator*) remains, never drafted.

## Scout848 (2026-11-06, closed; 0 B; XSurface range map in build/class-work/Scout848/NOTES.md)
- Plot_Line 0x773F00 99.44 under SP3 too (one copy of dy before the step store); Draw_Ellipse 0x7746C0 22.71 (w/et2.cpp is the better base: shape 81.2; the original keeps two pixel pointers in the dead rady/radx argument slots and may hold x/y as one Point2D).
- OWNER DECISION: Fill_Rect 0x7743C0 (C body inlining Westwood's static `_asm` surface_quick_fill), BlitForward 0x775980 and 0x4861C0 (TibSun blitblit.h `__asm` specialisations), probably 0x487080, Main_Game 0x481BF0's `__asm` block, LCW_Comp 0x534D40, RDTSC 0x5ABF60/0x5ABF70 and the 12 KB VQA asm tail 0x77EDD0-0x781571 all go to the evidenced handwritten-assembly ledger, not C candidates. The Rich header records 48 Masm613 (build 7299) objects, so a later unit can build that ledger: assemble evidenced .asm sources (TibSun and ra2-decomp have them) with MASM 6.13 and accept the objects under their own category. Not counted in matched C/C++ bytes.

## Scout844 (2026-11-06, closed; 0 B; IsoTileType Draw_Tile 0x52C230 28.53 to 41.40; NOTES, block map and keep/ in build/class-work/Scout844/)
- Bound 6,967 B, single `ret 0x44`, no tables. Best keep/draw_tile_o1_4140.cpp (tail-call variation walk; the while-loop form scores 44.32 but is not the original's). Mechanisms: row loops on the IsoDrawData cursors directly, `int start` per row, int row offset, `image = record + 1` as a real local, ClipTop in a local, shared `int row; int col;` in the extra-image block, the checker fog's missing RowSrcOffset advance kept. About 80% of the rest is register colouring (target x in ebx, work_y esi, cliprect.X ebp, record at [0x30]).
- OWNER DECISION: HalfbrightMask 0xA52F70 is its own `unsigned short` in .bss (read as `mov r,dword; and r,0xffff`): approved as a unit-defined data row with @ref. Iso420's local IsoTileRecord/IsoTileSet/IsoBlitState types move to a guarded header before landing; CellClass 0x4754B0 needs a rename of `unknown_func_52c230` when Draw_Tile lands.

## Scout849 (2026-11-06, closed; 451 B: WDTState() 0x72BEF0, LineTrail::Draw 0x5395C0 from ra2-decomp; NOTES and rd/ in build/class-work/Scout849/)
- Undrafted rows of 150 B-1 KB are exhausted: the 94 unaccepted rows (52 KB) all have drafts, are interior fragments (list in NOTES) or belong to the assembly ledger.
- METHOD: compile ra2-decomp's text with their own merged headers (TibSun code/*.h overlaid by their include/, Scout805's VC98 includes; rd/run.sh, OPT=3 for /Gr). Identical twins come out 100 and layout twins shape 100, so bisecting their headers against ours shows which of our declarations causes a miss (WDTState: our `VectorClass(unsigned size, ...)` refuses the temp ctor inline; the twin and TibSun take `int size`).
- Flags accepted: RA2_VECTOR_SIGNED_SIZE (int VectorClass size, TibSun vector.h evidence; mangling changes only inside population-3604 where the ctor always inlines); VectorClass::operator= visible but out of line (@ref 0x72CAC0); LineTrail's surface cast.
- Header-bisect candidates (counterpart compiled with their headers, then compared): Try_Diagonal_Shortcut 0x428CF0 98.01 (compare TPoint2D<short>::operator+ and Cell in coord.hpp), GetObstacle 0x4BBAF0 ~99, 0x68CCE0 ~99.3, 0x475DB0 ~98, Plot_Line 0x773F00 ~99, Veinhole 0x710880 ~98, Bullet Draw_It 98.91, Barrel_Pitch 99.42, 0x77C7D0 ~96, 0x5653C0 ~91.

## Scout850 (2026-11-06, closed; 0 B structural: window-proc table unified on WolDictionary<HWND,WNDPROC> under RA2_OWNERDRAW_WNDPROC_DICTIONARY in population-4238; NOTES, cs/cn.py and staged u2/ h2/ in build/class-work/Scout850/)
- Accepted flags: Remove_Entry rewritten to wlib's own remove() statements (budget order now matches 0x5EDD30); member rows keep their UnknownWindowProcIndex_* paths (move later); 0x5FC020 rewritten in TibSun's GroupBoxCtrlProc shape.
- ListBox best c6 49.18 with 24 mismatched calls (Key_Hash in the prologue, Set_Size in 0x185/0x19B, 0x6025A0/0x601490 in 0x4A6/0x4A7, copies in 0x4A8 and the insert path, teardown shrink and WideString dtor).
- OWNER DECISION: the control registry at 0xA73640 has the same two-model problem (UnknownControlIndex rows 0x601710/0x601C50/0x601F70 vs WolDictionary names in 0x5ED180); unify it the same way as its own unit before more ListBox budget work.

## Scout847 (2026-11-06, closed; 1,836 B: Seed_Land_Type1 0x57C780, Seed_Land_Type2 0x57C9E0 (with rename: Cell_In_Generation_Shape_0057d290 becomes an UnknownMapGenerator member) from ra2-decomp; NOTES and w/ in build/class-work/Scout847/)
- HELD: Create_Zone_Region 0x575D20 (726 B) is exact as twin text (w/final/), but adding it moves the counter-fragile Generate_Urban_Buildings 0x587CF0 to 90.73 unless Type1 is present and Type2 absent. OWNER DECISION: Type1 + Type2 land now; Zone waits until Urban gets a declaration-count-independent shape or a later combination keeps it exact. Flag on Type2: the twin's `Cell const &candidate` alias dropped (it swaps the dx term).
- Create_Urban_Area 0x586B40 90.63 (shape 99.76, w/u1.cpp; the original reloads `cells` in the outer latch; may close with the 0x586800/0x586B40 split). Find_Dirt_Road_Tile 0x58A6E0 96.57 (ra2-decomp stuck at 96.6 on the same register tie).

## Scout851 (2026-11-06, closed; 0 B; Draw_Tile 0x52C230 parked at 41.40 plain, register-blind 85.61; NOTES and keep/ in build/class-work/Scout851/)
- Span scan written as `span_count = 1; while (first_col + span_count < 60 && _tilemask[cell_offset + first_col + span_count] != 32) ++span_count;` reproduces the target's three induction variables; per-loop `for (int row ...)` in the extra-image loops beats a shared declaration. b3 (44.83) is not the original form (a pixel local that only changes weights). The variation walk turns on cliprect.Y/.W being register candidates in ours; the rest is register colouring and frame slots (map in NOTES). Two lanes at 0 B: parked under the stop rule; untried a position scan over the clip.

## Scout855 (2026-11-06, closed; 4,516 B: Init Select_Game 0x5135F0 on codex4's draft with ra2-decomp 0x0052D9A0 helper shapes; NOTES in build/class-work/Scout855/)
- The last miss (reload order before the loop jump at 0x5140D6) closed by moving the case-8 campaign picker into the twin's file-static `Choose_Campaign()` (inlined under /Ob2); `Cheat_Disable()` kept as twin and TibSun have it. The header bisect did not apply (their build keeps different constants in registers). Flags accepted: unit macro RA2_INIT_SELECT_GAME in the RGBClass ctor row (population-4175's first row); unread `fade` parameter kept per TibSun; UnknownCheatCode +0xC becomes `bool AllowedInMultiplayer` (byte reads); campaign_choice.hpp and init_cheat_codes.hpp new, guarded.

## Scout852 (2026-11-06, closed; 995 B: Barrel_Pitch 0x43B7E0, twin single-return form; NOTES in build/class-work/Scout852/)
- Flags accepted: file-local `Direction_0043b7e0` (the twin's discarded ::Direction call) and `XY_0043b7e0` (the twin's Point3D(TPoint2D, z); CoordStruct(coord, z) is ambiguous with the Cell constructor); a row-local `CoordStruct::Length()` in TibSun x,y,z order; new RA2_FACING_DIFFERENCE (TibSun face.h DirType::operator-).
- GetObstacle 0x4BBAF0 74.67 to 97.00, shape 100 (w/gC.cpp, overlay hc/, first row w/g_first2.cpp with RA2_COORD_TPOINT3D + RA2_TPOINT3D_DIFFERENCE + new RA2_TPOINT3D_LENGTH_XYZ and `coord.Distance_To(center)`): one operand order left at the second inlined Cell_Height_Transition; their build reproduces our miss when GetLevel is a free fastcall, so the member form `int GetLevel() const` is needed plus one more factor. Bullet Draw_It 99.27, Try_Diagonal_Shortcut 98.01 (next: Follow_Path/0x427060 declarations), Veinhole 81.32 unchanged. Plot_Line and Reduce_Tiberium have no twin under TibSun headers.

## Scout853 (2026-11-06, closed; 0 B structural: control registry 0xA73640 as WolDictionary<unsigned int, UnknownControlRecord> under RA2_OWNERDRAW_CONTROL_DICTIONARY, 191 rows exact; NOTES in build/class-work/Scout853/)
- Flags accepted: 0x5E22B0's local Record_Kind helper (the row-local form as delivered; a header-wide version for the 16 other users can come later); 0x5FEE70 keeps its pre-existing Lookup wrapper and `found` alias; wlib shrink takes its bucket from Key_Hash (0x5EAD20's inlined shrink calls 0x602020); four record getters as `return record ? record->field : 0;`.
- ListBox 0x5F6690 50.14 (w/c6iLp.cpp, 30 mismatched calls; prologue Key_Hash, paint, Set_Size and the column loop now match). OWNER DECISION: writing the item-text fetch out at the paint sites, as TibSun's inline LB_GETTEXT does, is acceptable as twin-shaped (flag it). Next: declare the cell's ctor/dtor to match row 0x601410 so the late arms stop emitting phantom default ctor/delete/Clear copies.

## Scout856 (2026-11-06, closed; 572 B: Get_Z_Fudge_Tunnel 0x6CFB60 with the twin's inline Dir256 Adjacent_Cell chain and RA2_COORD_AS_CELL; NOTES and rd/ in build/class-work/Scout856/)
- Flags accepted: RA2_COORD_AS_CELL and new RA2_DIR_AS_FACING (TibSun DirType::As_Facing, DIR_N, DIR_W) defined in population-4250's first row 0x49ED90 (235/235 exact); the three twin-shaped helpers (TibSun inline.h's Adjacent_Cell(Cell const &, Dir256) chain) defined in the row file with ra2-decomp's lines. Rename later: unknown_6cfb60 to Get_Z_Fudge_Tunnel.
- Twin file-static helpers did not apply to Create_Reinforcement 99.55 (their build gets both loops right in rd/cr_rd2.cpp: morph their accessors toward ours one at a time), AnimClass AI 99.61, Session ctor, Host_Dialog_Proc, Audio_Event_Create.

## Scout854 (2026-11-06, closed; 726 B: Create_Zone_Region 0x575D20, with the map generator unit's includes front-loaded; NOTES in build/class-work/Scout854/)
- OWNER DECISION: front-loading the unit's 64 includes at the top of first row 0x56D2D0 (after unknown_static_rect.hpp, in first-appearance order) is natural source: a real .cpp has its includes at the top (precedent 9c4945b18, Pick_Lobby). Replacing the stand-in `extern char const unknown_neutral_name_7e14b8[]` with the pooled "Neutral" literal (as 0x571DB0 and the YR twin do) is natural. Urban 0x587CF0 is now exact for every insertion count after 0x586780; Rural 0x589AC0 still follows its own row's names extern (good window k 0..8, 49..63), not fixed for lack of evidence where the arrays are defined.
- Mechanism: Urban's one-reload tie is decided by the mod-64 numbers of the declarations its referenced data depends on (the first declaration of the data it reads), not by its own text.
- Create_Urban_Area 0x586B40 90.63 is the same latch-vs-head reload tie but not counter-driven. Generate_Urban_Areas 0x586800 untouched, unclaimed.

## Scout859 (2026-11-06, closed; 0 B; reverse morph; NOTES and overlays ov1-ov6 in build/class-work/Scout859/)
- Create_Reinforcement 0x63A050 99.55: no single declaration; loop orders flip with per-function inline/temp count (65 combinations of six natural forms tried). Bullet Draw_It 0x4610D0 99.27: TibSun velocity.h:104's `return sqrt(X * X + Y * Y);` Horizontal_Speed body is real evidence and restores the direct Horizontal_Speed() argument, but does not fix the load order alone. AnimClass AI 0x421710 99.61: their build stays exact under every tiberium-block toggle, so the cause is whole-function register allocation.

## Scout858 (2026-11-06, closed; 0 B; ListBox 0x5F6690 parked after four lanes; NOTES, sc.py, pr.py, meas.py, ca.py, w/t1.cpp, w/m2.cpp, h4/ h5/ in build/class-work/Scout858/)
- t1 45.72 with 23 mismatched calls (0x4A6 in TibSun's shape calls 0x6025A0 out of line; 0x4A7 via columns->Remove; phantom ctor/Clear copies gone). Budget measurements: the original needs a larger nested budget early (0x182) and a much smaller one late (0x4A6, insert path) than ours; no single change satisfies both. 24 lab sites before `if (needs_scrollbar == 1)` reach 14 mismatches (m2 9): the original has about two dozen more inline candidate sites after the insert path and fewer in the middle. Leads: ownrdraw functions accepted in other populations (0x600350, 0x600510, 0x601410, 0x601430, 0x602510) are declared-only in this unit, and the paint text fetch (wcslen + SendMessageA in the original).
- OWNER DECISION (for a resumed round): a wlib-shaped WolArrayList body under RA2_WOL_ARRAY_LIST_SET_SIZE (TibSun arraylist.h form) is a real library template: acceptable; renames 0x601490 Clear_Vector to Clear and the UnknownListEntry_602480 merge approved; the seven grow/shrink rows as explicit instantiations approved. Parked: four lanes without bytes.

## Scout860 (2026-11-06, closed; 0 B; NOTES, rd/hdrB, rd/cu_min.cpp, w/min_ours.cpp in build/class-work/Scout860/)
- Generate_Urban_Areas 0x586800 is already accepted (population-3247); the brief was wrong. Create_Urban_Area 0x586B40 90.63: ra2-decomp's text with their headers (cell record padded to 0x50, rd/hdrB) and a minimal TU (rd/cu_min.cpp) both put the `cells` reload in the latch like the original, under any extern count and /Gr off: one of our declarations causes it. Ruled out: their PriorityQueueClass/CellNode, CellData helpers, operand orders, Pick_Random_UInt, FacingType loop, Vector classes and signedness, Insert/Set_Growth_Step/Delete forms, inline Remove_Min. Next swaps: Cell/TPoint2D, CellClass and MapClass declarations, Rect and Bounding_Rect, Random2Class, the generator class, Place_Tile. Find_Dirt_Road_Tile 0x58A6E0 96.57 (ra2-decomp stuck on the same tie).

## Scout857 (2026-11-06, closed; 971 B: Try_Diagonal_Shortcut 0x428CF0, with accepted Follow_Path 0x427060 rewritten to the twin's `for (i = 0; ; i++) { if (i >= count) return result; ... }`; NOTES and rd/ lab tools in build/class-work/Scout857/)
- OWNER DECISION: GetObstacle 0x4BBAF0 stays at 97.00. Its last operand order depends on CellClass's symbol index (how many declarations precede it in the unit): their preprocessed TU flips when 9 unused declarations are removed, and a minimal TU matches only with roughly 54,000-64,000 declarations in front. Adding dummy declarations is steering and is not delivered. The original reached the window through its full include set (windows.h and the rest); our tree cannot include windows.h because it clashes with com_api.hpp on GUID. Recorded as a project-level item: if units could include the real SDK headers the original did, rows like this (and other counter-sensitive rows) may close naturally. Do not resume GetObstacle until that exists.

## Scout861 (2026-11-07, closed; 0 B; Tactical; NOTES and t/ tools in build/class-work/Scout861/)
- Coord_To_Pixel_Absolute 0x6A27A0 is called out of line at depth 1 in the original and inlined in ours: one blocker for Debug_Draw_Occupation_Flags 0x6ABC20 (47.23, w/of0.cpp + w/firstP.cpp; with RA2_RECT_POINT_INLINE and the TibSun rect + RectPoint2D sites all eight Fill_Rect calls match), Pixel_To_Cell 0x6A6BD0 (1,265 B) and Draw_Tiles(Cell, Rect) 0x6A8560 (824 B; Scout689's draft no longer compiles). Next: measure 0x6A27A0's inline size and the remaining budget at the call (Scout626 mu.py/pr.py; Scout838 limits). Draw_Pixel_Effects 86.26 (px/py tie), Draw_Radial_Indicators 0x6AC420 78.52 (its @refs now `_$E93=006ac7a0`), Render 0x6A45A0 41.62 not attempted.
- Owner note: RA2_RECT_POINT_INLINE in the Tactical first row keeps 16 rows at 100 locally; land it only with a row that needs it.

## Scout862 (2026-11-07, closed; 0 B; NOTES, hT/ overlay, w/ in build/class-work/Scout862/)
- Take_Damage 0x43EE70 81.11 to 99.74 (w/tdJ_g1.cpp): frame 0x8C only when both Center_Coord temps are created inside inline bodies (TibSun object.h Distance_To/Distance chain); the out-of-line Length at site 1 vs inline at site 2 follows the /Ob2 N_i rule, and Do_Destruction's EOL-loop form adds the natural sites. Two lines left (site 2's FP term order). Blocker: the TibSun ObjectClass::Distance breaks accepted Mission_Deconstruction 0x445B30 (100 to 91.23), which is exact only through the declared-only UnknownVector3 Length.
- OWNER DECISION: take option (b) as its own unit: adopt the TibSun TPoint3D operations (operator-, Length, Distance_To) across Building.CPP under the existing RA2_COORD_TPOINT3D profile, then land Take_Damage, provided all 214 rows stay exact. Option (a), finding Deconstruction's missing inline sites, is the fallback.
- Captured 0x444660 78.17 (contact loop built wrong; TibSun building.cpp:4212 rewrite still next); Missile 99.77 (codex2 lists it open: skip).

## Scout865 (2026-11-07, closed; 0 B; frame maps and fs.py in build/class-work/Scout865/)
- Explosion_Damage 0x47E2C0 97.92: the two slots tie exactly on density (3.5 each, the anonymous fild spill counts); only a reference change with identical code can fix it. Shrapnel 0x462C50 88.69: nothing inside a loop shares a slot with an address-taken object of the same loop; slot sharing follows the size and kind of temps an expression creates (Tunnel's 8-byte Point2D difference), the best lead. Session ctor 0x66E380 99.15 natural: the YR twin 0x006970A0 has the same sequence; next, compile it with ra2-decomp's headers (Scout849 rd/run.sh) and bisect fields 0x2C0-0x2E8 and the DVC member ctors (explicit specializations ours, vector.h templates theirs).

## Scout864 (2026-11-07, closed; 1,332 B: Debug_Draw_Occupation_Flags 0x6ABC20 via the inlined Coord_To_Pixel(coord, pixel) like sibling 0x6AB810; NOTES and t/meas.py in build/class-work/Scout864/)
- OWNER DECISION: RA2_RECT_POINT_INLINE unit-wide in the Tactical first row 0x6A20E0 is accepted (existing rect.hpp form, all 88 rows exact).
- Measured: Coord_To_Pixel_Absolute 0x6A27A0 is 102 IL units (92 twin form), not free; through an inlined Coord_To_Pixel (150) the per-site division refuses it, as the original does. Copy-init `Rect rect = Rect(...)` fixed the register choice and frame. Parked: Draw_Tiles(Cell, Rect) 0x6A8560 49.44 and Pixel_To_Cell 0x6A6BD0 36.63: at their later Coord_To_Pixel sites the original has about 300 less budget or about 3 more trailing inline sites than our TibSun-shaped drafts; compare the inline chains level by level (Coord_Snap/Cell_Center vs the original's coordinate ctor chain, 0x6A2900).

## Scout866 (2026-11-07, closed; 0 B structural: TibSun TPoint3D operator-, Length, Distance_To and ObjectClass::Distance/Distance_To in Building.CPP under RA2_POINT3D_TIBSUN, 214 rows exact; NOTES and lab/ in build/class-work/Scout866/)
- Accepted: the TibSun ops as delivered; Fast_Sqrt stays float-returning (same code); slot129 0x445620 and Receive_Message 0x4397F0 stay on their helpers. 0x41B780 is TibSun's TPoint3D<int>::Length byte for byte. Deconstruction's blocker was CoordStruct's own operator-, not the Distance chain.
- Take_Damage 0x43EE70 89.46 under r1: site 2 needs a depth-1 budget of about 180-210 (now 150-156; site 1 must stay at or below 178). It flips with 4 fewer inline sites after site 2 or about 360-480 more IL in the function; with that, site 2 matches byte for byte including the FP order. No natural source found yet (list of non-flipping forms in NOTES).

## Scout863 (2026-11-07, closed; 1,913 B: Create_Urban_Area 0x586B40 from ra2-decomp 0x005A5360, with inlined score row 0x5872C0 re-rolled to the literal `(1.0 / 4294967295.0)`; NOTES and lab tools in build/class-work/Scout863/)
- The miss was not a header: an inlined helper multiplied by `extern double const unknown_random_scale_7a5dd0` (a memory operand the compiler cannot fold) where the twin uses the literal (RMG_RANDOM_DOUBLE). 0x7A5DD0 holds 1/4294967295 and eight rows already bind it as the pooled literal. Lab caution: compile ra2-decomp TUs with /E (keeps #line), not /EP: without file identities register allocation changes.

## Scout867 (2026-11-07, closed; 1,814 B: SessionClass ctor 0x66E380 from ra2-decomp 0x006970A0, TrapTarget as TargetClass; NOTES and rd/ in build/class-work/Scout867/)
- The store-order block was length-sensitive; the declaration was TrapTarget: TibSun and YR declare `TargetClass TrapTarget;` (inline default ctor clears Kind), ours had `int TrapTarget; char TrapTargetKind;` with a mem-initializer.
- OWNER DECISION: RA2_COORD_AS_CELL in the session unit's first row 0x66E0A0 is accepted (keeps Read_MultiPlayer_Settings 0x66F3A0 exact under the member TrapTarget; same profile as Unit, Building and Techno units). Twin-shaped WWChat/ModemService bitfield stores and TrapTarget.Invalidate() kept. 30 vtable-slot @refs for the six DynamicVectorClass vtables the ctor emits.

## Scout868 (2026-11-07, closed; 0 B; Tactical inline chains; NOTES, t/pr.py, w/best_dt_5942.cpp in build/class-work/Scout868/)
- Draw_Tiles(Cell, Rect) 0x6A8560 49.44 to 59.42 with the original's call pattern exact: the iso-tile extra-data block moved into `static inline bool Has_Extra_Data(CellClass const *)`, ra2-decomp's file-static Tile_Center for both chains, `Point2D pixel(screen.X - 30, screen.Y)`. OWNER DECISION: Has_Extra_Data is a wrapper grouping real statements (TibSun's block), which the inline-budget rulings allow; keep it, flagged. Left: frame 0x3C vs 0x44 (the original spills cellptr, keeps an unused slot, separate pixels) and the draw/overlap registers. Pixel_To_Cell 0x6A6BD0 36.63: same ~300-unit shortfall; try the same block-to-helper move.

## Scout870 (2026-11-07, closed; 0 B; stand-in extern constant audit; w/users.txt, lit.py, jn.py in build/class-work/Scout870/)
- 27 addresses (51 extern names) are POOLED-HERE stand-ins (the same address bound as __real@ elsewhere), 26 are real data (value pooled at another address: keep as externs), about 20 unbound. Only one inline helper with a parked caller: Angle_Score 0x582970 inside Grow_Water_Region 0x5820B0 (the parked draft's overlay is stale). Rescores with literals moved nothing (Find_Dirt_Road_Tile 96.57; Fire_At 84.03 at best). The cleanup list of accepted rows using pooled stand-ins is in w/users.txt (bullet.hpp's inline helpers matter most); stale `__real` @ref labels listed in NOTES.

## Scout871 (2026-11-07, closed; 0 B; NOTES and rd/ in build/class-work/Scout871/)
- Host_Dialog_Proc 0x5BEFE0 99.07: ra2-decomp's YR text with their headers reproduces the tooltip schedule but allocates message=edi, lparam=ebx (our hd1 result), and our RA2 body in their names gives the same swap: no declaration to bisect. Two extra lparam uses flip it (lab): the original weights lparam about one use more; about 80 natural variants neutral. Stale entries: 0x74E070, Compute_Background 0x630B70 and Quaternion 0x622400 are accepted. 0x68CCE0 and 0x6F81B0 use real globals, not stand-ins.

## Scout869 (2026-11-07, closed; 0 B; Take_Damage 0x43EE70 parked at 89.46; site map and p.py in build/class-work/Scout869/)
- Root budget about 3262 (IL about 1630); site 2 gets 146 with 17 sites to the end and needs about 182; the original expands the same 17 sites (TibSun and the YR twin agree), so it has more root budget or smaller charges before site 2, not fewer sites. Untested leads: the shared VectorClass/DynamicVectorClass ctor (76) and dtor (74) IL sizes (if free, about +370 at site 2; project-wide effect), or an RA2-only statement before site 2 with IL but no code. Parked after three lanes.

## Scout872 (2026-11-07, closed; 0 B; NOTES and t/sc.py FA= frame maps in build/class-work/Scout872/)
- Draw_Tiles(Cell, Rect) 0x6A8560 62.91 (w/r1.cpp; frame 0x44 and call pattern exact via the unit's Project_Tile_Left and a function-scope pixel); left: two 8-byte pixel slots swapped and the draw/overlap block's registers. Pixel_To_Cell 0x6A6BD0 36.63 to 50.07 (w/n2.cpp; frame 0x6C and call pattern exact; TibSun Coord_Fraction, a temporary frac, `Point2D scan = xy; scan.Y += 180`). OWNER DECISION: its `static inline void Bridge_Edges(...)` grouping TibSun's six bridge statements with six `bool &` out-parameters is PROVISIONAL: acceptable only if the row goes exact and no form without out-parameters does; flag it.

## Scout874 (2026-11-07, closed; 0 B; NOTES, lab.py, dz.py, w/S3.cpp in build/class-work/Scout874/)
- Dropship_Screen 0x4A6B90 99.83: TibSun has it (dropship.cpp:281-1070; the brief was wrong). .rdata 0x7A0990-0x7A0AEF holds TibSun's function-local statics in TibSun order (38 static const ints from _cameo_count, _pilot_chance 0.02f, _pilot_x/_y/_delay, _loadout_slot_ys, _green_light_ys; .data _drop_btn_names, _green_btn_names). VC6 SP3 /O2 drops unreferenced static const ints but emits them under /Z7 or /Zi, so this unit was most likely built with debug info (code unchanged under /Zi). w/S3.cpp replaces four stand-in externs with those statics (same score; ride along with a future round). Residue unchanged; likeliest source of the difference is the RA2-only parts (Blitter locals, ZBuffer, green lights, counter and type-detail calls).
- Bounce AI 0x4370E0 99.77: the original's position has about two more weighted uses than ours at code-neutral sites (lab v3/v4 reach 99.55 with the right read). Resume: TibSun's Point3D/Coord constructors built from position (lines 172-174) or Bridge_Height taking position.

## Scout875 (2026-11-07, closed; 0 B; Captured 0x444660 76.03 to 76.83 natural (w/cap875.cpp); NOTES, lab w/lab1.cpp in build/class-work/Scout875/)
- Contact loop: `if (!contact->IsFoot) contact = 0;` gives the original's head, but every form that jump-threads the nulled path into the run-away block makes VC6 move the NEED_TO_MOVE/capture chain out of the loop (reproduced in a 176-instruction lab with an empty capture arm: a branch-structure layout rule; ra2-decomp's YR attempt stalls on the same). The moved "found" Is_Present arm looks like the same rule. Find the rule in w/lab1.cpp before resuming. Also: 0x4444B0 (defined before Captured in the file) is not in the population.

## Scout873 (2026-11-07, closed; 0 B structural: Angle_Score 0x582970 in the YR twin's text with pooled literals; NOTES, probes pb.py/pb2.py in build/class-work/Scout873/)
- Grow_Water_Region 0x5820B0 72.66 (w/gw_best_natural_DGT.cpp): the original calls operator+ 0x42ADD0 (inside Adjacent_Cell) and ??_GUnknownVeinHeap 0x58DB20 out of line; ours inlines both. ??_G needs the end budget under about 50 (ours 280-310); dead locals count toward the IL of non-inline unit functions but not in-class inlines. Leads: TibSun's `bool Insert(T&)` and Extract_Min as a real template under a unit macro; larger-IL TibSun three-level CellData helper chains.

## Scout876 (2026-11-07, closed; 0 B; Tactical pair parked after four lanes; NOTES, w/o3.cpp, w/z1.cpp in build/class-work/Scout876/)
- Pixel_To_Cell 0x6A6BD0 55.19 (scan kept in memory via `abspixel = scan + Point2D(...)`, late `int count`): the original stores scan.X and xy.X separately, VC6 forwards one into the other in every form; the twin-shaped `Point2D(TacPixelX, TacPixelY) + point - Point2D(rect.X, rect.Y)` gives the first block exactly but costs one inline site. Bridge_Edges stays provisional (no out-parameter-free form keeps the call pattern). Draw_Tiles(Cell, Rect) 0x6A8560 63.04: the original re-reads Elevation +0x11D at each use (cellptr 5 refs, slot [14]); ours keeps it in al, which also swaps the pixel slots.

## Scout878 (2026-11-07, closed; 0 B; Captured 0x444660 76.83 to 78.35 (w/cu2.cpp, TibSun-shaped `captured` flag); block relocation rule in VC6 notes)
- Next: fix newowner's register (the original keeps it in ebp; ours spills it, which also moves the Is_Present found arm to the function end), together with Scout875's zero-register and ebx/ebp swap.

## Scout880 (2026-11-07, closed; 3,777 B: Unlimbo 0x43D3A0, TibSun/YR twin shapes; NOTES in build/class-work/Scout880/)
- Flags accepted: `Cell(occupy->operator+(cell))` in Should_Fog 0x452BE0 because 0x442060's file-local free operator+(Cell, Cell) would otherwise bind (drop that local operator later); Scout753's stand-in UnknownCellObjectMap cast for 0x49A5B0 Cell_Object (owner class unproven); two free __fastcall helpers kept. RA2_COORD_AS_CELL now in the Building first row.
- Mechanism: TibSun's REFRESH_EOL loop test `while (*occupy != Cell(32767, 32767))` together with `coord->As_Cell()` fixed the cross-jump direction (either alone drops to about 61); reading Position_Coord through the inline by-value accessor fixed the particle sum and reload order. Try the REFRESH_EOL + As_Cell pair on other Occupy_List or foundation loops.

## Scout879 (2026-11-07, closed; 0 B; Grow_Water_Region 0x5820B0 72.66 natural, 84.82 lab with the original's exact call list (w/gw_g1c_8482.cpp + hW0/); bs.py budget search in build/class-work/Scout879/)
- TibSun's three-level CellData helper chain gives it: Set_Region 0x56E970 and Get_Region 0x56E9A0 are charged (>40 IL; the original calls both out of line elsewhere), generator wrappers call them, Clear_Cell_Data_Spreads 0x582A50 as TibSun's member loop. RA2's row order 0x581870-0x582A50 is TibSun mapgen.cpp's order.
- OWNER DECISION: approved for a structural round: move accepted Set_Region 0x56E970 into the map generator population (allow_split) instead of a second declaration; Get_Region's spelled grid-index body under a unit macro in 0x56D2D0, provided all 10 affected rows and Urban/Rural/Init_Start_Points stay exact; Set_Spread/Get_Spread spelled bodies PROVISIONAL (TibSun style, no byte evidence); 0x582A50 free-to-member by a rename spec landing first.

## Scout877 (2026-11-07, closed; 0 B; Dropship_Screen 0x4A6B90 99.83 to 99.93 (w/DX2.cpp, two lines left at 0x1171/0x11C6); NOTES and tools in build/class-work/Scout877/)
- The XSurface ctor 0x49ED90 is called out of line at the first three `new BSurface` sites and inlined at the last two (R/N budget per site). A lab probe of one more vector-element "unit" (an inline operator[] read used twice) after WWKeyboard->Clear() makes all five sites right: the original has exactly one more such unit with no code.
- OWNER DECISION: DynamicVectorClass::Delete in Westwood's `(*this)[i] = (*this)[i + 1]` form (Renegade wwlib vector.h:860) under RA2_VECTOR_DELETE_THIS_INDEX (retired 2026-11-09: Westwood Delete is the default; holdout macro RA2_VECTOR_DELETE_DIRECT) is a real library form: approved, provided every population row inlining Delete stays exact. Find_Type_Index 0x4A6B50's re-roll and the RA2_WDT_MAP_LOAD_LAYOUT Rect ctor are approved. Read_Dropship_Clock as a stand-in wrapper with no evidence is NOT deliverable: find the original's real clock helper or form (TibSun's clock code, the original's call structure) before landing.

## Scout881 (2026-11-07, closed; 0 B; Captured 0x444660 parked after three lanes; NOTES and rp.py in build/class-work/Scout881/)
- Root cause found: our compile inlines Set_Anim_Drawer 0x44D0F0 inside Update_Anim_Appearance 0x44D190 where the original calls it; with it out of line the newowner spill, zero web, moved Is_Present arm and tail order all match. The original needs about 800 more inlined-helper cost between the 44D600 site and UAA, or about 8 more inline sites after UAA. Real helpers: Enable/Disable_Cloak_Generator 0x44FA90/0x44FAD0 (TibSun building.cpp:8962/8979; seeds in population-3817) and TibSun's Init_Laser_Fence pair (unknown_44dbe0 + 0x44E570).
- OWNER DECISION: taking over seeds 0x44FA90/0x44FAD0 as BuildingClass members (guarded by RA2_BUILDING_CLOAK_GENERATOR) is approved for a round that needs them.

## Scout885 (2026-11-07, closed; 0 B; measurement; per-member IL table in build/class-work/Scout885/NOTES.md)
- Refuted: our container templates charge the same IL as Westwood's (TibSun, ra2-decomp, Renegade) within 0-6 units per member; destructors are free in every form (the "dtor 74" is VectorClass::Clear in the chain); layout, in-class definition, virtual dtors and /Zi have no effect. The missing late-site budget in Take_Damage, Captured, Grow_Water and Dropship comes from each function's own statements or non-container helpers.

## Scout884 (2026-11-07, closed; 0 B; Dropship_Screen 0x4A6B90 parked at 99.93; NOTES, w/MP2.cpp, h/shared in build/class-work/Scout884/)
- No real clock helper: all 17 sites call timeGetTime directly (TibSun too). The original has about 8 more depth-1 inline sites after the third `new BSurface`; natural ones found: TibSun's `dest_slot->Get_Shape_Data()` (3), Westwood _xmouse.h Hide_Mouse/Show_Mouse forwards (2), `Get_Mouse_Point()` (1), `money_point = screen_origin + Point2D(500, 385)` (1). OWNER DECISION: all four approved as natural (Westwood _xmouse.h inlines under RA2_XMOUSE_WRAPPERS, the accessor under RA2_SHAPE_BUTTON_SHAPE_DATA, the approved Point2D idiom); still one tail site and the "unit" at 0x1171/0x11C6 missing.

## Scout882 (2026-11-07, closed; 0 B; NOTES, w/e/c1.cpp, w/bf_cbi.cpp, p1/cbi.json in build/class-work/Scout882/)
- REFRESH_EOL scan: only Take_Damage 0x43EE70 and Set_Map_Dimensions 0x5484E0 compare 0x7FFF outside 0x570000-0x58FFFF; neither moved (Take_Damage 88.99 with the member Cell operators, was 89.46).
- Exit_Object 0x440520 (6,539 B) 84.49 -> 92.27 (loose 99.42): TibSun `.As_Cell()` at all eight sites plus `#define RA2_COORD_CELL_BASE_INIT` (TibSun coord.h `Coord(Cell const &, LEPTON z)`) in the Building first row 0x438500; population 215/215 exact. Two X-addition register ties left (0xB62 sum into ebp; 0x111B sum into edx). OWNER DECISION: the define is TibSun-evidenced and approved; land it with the first exact row that needs it, not as a zero-byte round.
- Psi detector 0x4386F0 82.58: original keeps ctor 0x41B630 out of line at all four sites, Length inline only at site 3; 36 natural forms inline the ctor (budget surplus). Draw_Placement_Cursor 0x473F20 89.63: blocked on the Cell_Object inline shape (c/L2 lifts it to 97.88 but row 0x471830 drops to 73.04).

## Scout883 (2026-11-07, closed; r1 rename + r2 0 B structural queued; NOTES, w/gw_n0_8467.cpp, w/ov_best.txt in build/class-work/Scout883/)
- Grow_Water_Region 0x5820B0: 72.66 -> 84.67 natural (Urban, Rural exact). Scout879's 84.82 needed `float &seedScore=seedNode->Key;` (alias spending budget; rejected, 81.30 without). Left: Angle_Score FP order (fxch) and `++used` store point, `nodes+used*8` in eax vs edi, and the -1 blocks at 0x728/0x829 (TibSun in-function form needs about 250 more charged units; every in-function form inlines operator+ and ??_G). Not tried: real rows for Set_Spread 0x56E9D0 and Get_Spread.
- Set_Spread/Get_Spread static declarations break Rural 0x589AC0 / flip Urban 0x587CF0 by the declaration-counter phase; spelled bodies in wrappers 0x5818E0/0x581910 keep every row exact. OWNER DECISION: spelled wrapper bodies approved for the Grow_Water round; 0x5818A0 in r2 approved (same TibSun wrapper family); moving gaussian 0x5798D0 in from population-953 with allow_split is approved under the 0x5798F0 ruling (a real row move; the strict audit and exact build decide).

## Scout887 (2026-11-07, pilot rung 1, closed; 0 B; Bounce AI 0x4370E0 parked at 99.77; NOTES, join.py, sc.sh in build/class-work/Scout887/; about 55 tool calls, 21 minutes)
- One extra `position` use at depth 0-1 (inside `if (has_impact)`) flips the ebp/ebx allocation to the original's; deeper uses weigh too little. The final code matches bt3 (`velocity.Z = velocity.Z - g`), so the missing weight is in intermediate code that never reaches the output. Most likely the three slope stores into velocity go through an inline's reference or `this` parameter that is later merged back into ebx. Scout874 e1/f1/f2 already get the allocation and the 0x130 frame but copy through operator=. Resume with a 30-line lab on whether VC6 keeps such a parameter until register allocation.

## Scout886 (2026-11-07, pilot rung 1, closed; 0 B; AnimClass::AI 0x421710 parked at 99.61; NOTES, pr.sh, cal.py, rd/ in build/class-work/Scout886/; about 64 tool calls, 43 minutes)
- The Union Y-bottom register tie is a symbol-count window, not Union/Rect text: k dead locals before `Rect overlay` give 100 for k in {13-16, 21-24, 29, 45-47} (the Union wants count mod 32 in [13,29], a second site count mod 8 in {5,6,7,0}); locals after `overlay` do nothing; 80+ distinct global data keys anywhere also flip it. ra2-decomp's YR AI reproduces `lea eax` only through its YR-only MakeInfantry branch. So the RA2 original has about 13-16 more symbols before `overlay` (or 3 fewer). All probes dead; not deliverable. Resume: a real helper expanded inline around the bounce/water/cell/coord statements. Possibly the same for Place_Tiberium 0x47C3A0's Union edge swap (98.91).

## Scout888 (2026-11-07, pilot rung 1, closed; 0 B; 0x5E9410 parked at 99.79; NOTES, j.py, w/keep/e9_k111A_9979.cpp in build/class-work/Scout888/; about 73 tool calls, 31 minutes)
- Drafts ported to HEAD's RA2_OWNERDRAW_CONTROL_DICTIONARY (`unknown_control_table_a73640.Get_Pointer`); best draft reuses 0x5E4780's Kind_Of/Is_Option_Kind helpers and `bool __fastcall Is_Listed_Kind_5e0da0`. One compare at +0x765 (`mov ecx,[old_h]; mov eax,[h]; cmp eax,ecx`). Only literal `x = x` self-copies after the else chain reach 100; no meaningful statement replaces them. Neither TibSun nor ra2-decomp has the function. Next: test the Scout886 symbol-count window here (a late-removed copy adds symbols).

## Scout889 (2026-11-07, pilot rung 1, closed; 0 B; 0x569320 (likely TibSun MapClass::Can_Repair_Bridge) parked at 99.49; NOTES, t/, w/keep/d_9949_head.cpp in build/class-work/Scout889/; about 52 tool calls, 27 minutes)
- Scores only inside the Map unit TU (operator[] 0x548070 must inline). `search` needs about 4 refs at slot choice (both arms store it) and arm 2 must fall into a non-empty latch so tail merge keeps arm 2's copy; arms-direct (TibSun form) gives [14] but keeps arm 1's tail (84.43); rotated loops 84.41. About 45 variants flat or worse.
- PILOT RUNG 1 RESULT (Scout886-889): 4 rows, 0 exact, 0 B, about 244 tool calls and 2 h of lane time. Fails the keep rule (2x of a fresh Opus lane's about 2.9 KB/run). OWNER DECISION: rung 1 stops; one rung-2 Fable lane runs on AnimClass AI 0x421710 (best diagnosed); rung 2 is kept only under the same rule. Usage 5h 9% / weekly 35% / Fable 8% at 03:56Z, 3 lanes (about 1%/h measured; budget to Sun 14:00Z is 1.07%/h).

## Scout892 (2026-11-07, pilot rung 2 Fable, closed; 0 B; AnimClass::AI 0x421710 still 99.61; NOTES, v/ in build/class-work/Scout892/; 22 tool calls, about 7 minutes by the harness (the lane reported 58), 17 local compiles)
- Flat: TibSun `->RandomNumber(a,b)`, As_Cell under RA2_COORD_AS_CELL. Byte changes: aircraft.hpp Adjacent_Cell (90.00), `Land_Type()==2` (87.77). Doubt on Scout886: ra2-decomp's YR-only branch that flips the tie is a plain virtual call with no inline locals, so the key may be IL/node size before `overlay`, not symbol count alone.
- Method: a `#define RA2_...` inside a draft is a no-op once the row is joined into a population file whose earlier rows already included the shared headers; macros go at line 1 of the joined file or in the plan. Earlier "flat under RA2_..." results measured that way (Scout886 RA2_VEIN_STAGE_ACCESSORS) may need re-measurement.
- PILOT RESULT: rung 2 0 B (a short run that compiled locally, not remote). OWNER DECISION: the pilot ladder stops; parked 99+ rows return to normal lanes only with a new mechanism.

## Scout893 (2026-11-07, closed; 0 B; twin map at ra2-decomp 6e6f6a1; NOTES, twins-unaccepted-6e6f6a1.md, probe.py in build/class-work/Scout893/)
- No new twins: 47 identical twins (7,184 B) still map to unaccepted RA2 rows, all old (asm codecs, parked Fill_Rect, RDTSC, LCW_Comp, MapGenerator ctor); 27 ca9b8ad rows are now accepted. The 14 upstream rows added since ca9b8ad have RA2 counterparts that are already accepted, or none (YR-only/reshaped). 407 unaccepted RA2 rows (94,444 B) have an identical YR twin upstream has not matched. Re-run only when upstream adds functions whose RA2 counterparts are unaccepted.

## Scout890 (2026-11-07, pilot rung 1, r1 queued: Create_Reinforcement 0x63A050 exact, 1,571 B; NOTES, sw.py in build/class-work/Scout890/; about 75 tool calls, 32 minutes)
- Exact from TibSun reinf.cpp shapes (flagged): `FacingType adj` loops with `Adjacent_Cell(newcell, adj)` and `if (adj >= FACING_COUNT)`, and `CoordStruct(newcell)` for the drop-pod position. Calibration: the two loop orders follow the symbol count mod 8 (dead int locals) and positioned inline locals; global data keys had no effect here. Each natural form shifts the (loop1, loop2) count; the TibSun forms reach (0,0).
- coord.hpp: the inline UnknownCoord434820(Cell, z) body is hidden under `#ifndef RA2_COORD_FROM_CELL` in this unit so Do_Reinforcements calls 0x61EA80. OWNER DECISION: accepted, flagged: 0x61EA80 is a separate body outside the reinf unit, so the original unit saw a declaration only; this is not forcing a visible inline out of line. Revisit when the Coord ctor's home file is known.
- REVISED (review session, 04:25Z): Scout892 quit after 7 harness minutes with local compiles, so rung 2 was not measured. OWNER DECISION: rung 2 is re-run properly as two Fable lanes (AnimClass AI 0x421710, Bounce 0x4370E0; remote compile, full hour or about 150 tool calls, written diagnosis), started in the next two free slots inside the three-lane total; Scout895 dropped those two rows. The keep rule then decides and the ladder closes either way. Rung 1 final: 5 rows, 1 exact, 1,571 B.

## Scout891 (2026-11-07, closed; 0 B; calibration tables in build/class-work/Scout891/NOTES.md, drafts v/)
- Exit_Object 0x440520 92.27 (loose 99.42): all three ties follow the function's TOTAL symbol count (insertion point does not matter); 0xB62 wants about +47 symbols (or 74+ global keys) and the refinery add at 0x111B wants a band those counts never reach. No single count fixes both; the refinery needs a structural lever (As_Cell temp at [esp+14], the 0x1108 store, the a40774 counter load order). RA2_COORD_CELL_BASE_INIT stays undelivered.
- Place_Tiberium 0x47C3A0 98.91 and 0x5E9410 99.79: not symbol-count windows (flat across dead locals and global keys; 16+ symbols grow Place_Tiberium's frame 0x84 -> 0x90). Scout888's `x = x` effect is a copy/web effect.

## Scout894 (2026-11-07, closed; r1 1,225 B + r2 127 B queued; NOTES, rs.py, dobj.py, unacc.json, rd/ in build/class-work/Scout894/)
- RTactical Action 0x62FE30 exact in the all-int twin form (replaces held Scout836 r1, no cast): direct `cell.X`/`cell.Y` reads earlier in the function let VC6 regroup `(X + Y) - b` as `(Y - b) + X`; reads through inline members do not. Rocket pitch 0x63DE10 (identical twin of YR Pitch_To_Target 0x00662240) becomes its own member row with TibSun's `(coord1 - coord2).Length()` Distance in Process. OWNER DECISION: both accepted; first-row macros RA2_COORD_FROM_CELL_INLINE (0x62EB00) and RA2_COORD_TPOINT3D (0x63D8D0) are existing coord.hpp guards.
- Rocket Move_To 0x63EA80 59.32. Pool survey: about 120 unaccepted rows of 16 B-1 KB (49.7 KB) outside Windows/asm ranges, nearly all with recorded plateaus. Next lead: sum/operand-order misses where our draft reads fields directly and the twin uses an inline accessor.

## Scout895 (2026-11-07, closed; 0 B; NOTES, ds/edg.py, ds/w/, a/ in build/class-work/Scout895/)
- Dropship_Screen 0x4A6B90 99.93 (MP2 keeps the stand-in clock site; 88.15 without): two whole-function count ties (add order 0x1171/0x11C6 and the 0x1508 register); lab exact only at MP2 + 2-3 tail inline sites + exactly 30 dead locals. The original seems to have about two more inline sites after the third `new BSurface` plus about 30 symbols. Candidates: inline forms around the RA2-only calls (CC_Draw_Shape x4, unknown_blit_49f3a0 x4, ZBuffer Clear_Region, Draw_Rect, GScreenClass::Blit); check with ds/edg.py (must read E at k=0).
- AnimClass AI 0x421710: with macros at line 1, no natural form moved the Union edge (a/r1.txt); Fetch_Stage at the Stage compare and the twin cell order only shift the second mod-8 tie by 4.
- Host_Dialog_Proc 0x5BEFE0 and Explosion_Damage 0x47E2C0 look like weight ties, not count ties.

## Scout896 (2026-11-07, pilot rung 2 Fable, closed; 0 B; AnimClass::AI 0x421710 parked at 99.61; NOTES, rdc.py (remote diff_candidate), calib.py, sw.py, combos.txt in build/class-work/Scout896/; 54 tool calls, 38 harness minutes (the lane reported 80), about 520 remote compiles)
- Diagnosis: the inlined Union compare puts the two bottoms in equal-cost temporaries; the allocator breaks the eax/ebp tie by visiting order, which follows the symbol number of the temporary created at `Rect overlay` through a period-32 window. Counted: scalar locals/temporaries, inline parameters, references, and distinct global data symbols anywhere in the function; not struct locals, this-> members, functions, immediates. Our draft and the ra2-decomp text sit at residue 0; the original needs 13-16, 21-24 or 29. Every natural lever moves the residue by +5 at most or -1 (the -1 forms do not add); 144 combinations never reach the window. The counter is per function (unit-level symbols shift nothing).
- OWNER DECISION: parked; whatever the original had emits no bytes (unused locals or debug-only constructs), which the no-dummy-locals rule excludes until there is evidence of what it was.

## Scout898 (2026-11-07, closed; r1 Infantry Scatter 0x504120 1,563 B queued; NOTES, js.py, acc.py, rd/ in build/class-work/Scout898/)
- Scatter exact from ra2-decomp 0x0051D0D0 head (operator!= threat test, Coord_Direction on a Coord copy, Cell_Fraction): second case of the direct-reads mechanism; here it decides whether a later product reuses its operand's register. The inventory's 544 B extent was wrong (0x50434F and 0x5044D2 are fragments inside the body; body to `ret 0Ch` at 0x50473B, 5 NOP to 0x504740).
- Misses: Area_Modify 0x6C5270 96.38 (w/am0.cpp; last-site `y + cell.Y` order; TibSun reads fields directly too; no twin); Repair_Bridge 0x555A60 99.75 (walk-loop Y sum; twin 0x557090 forms 46-73); Bullet Draw_It 0x4610D0 99.27 (accessor forms 91-97). Place_Tiberium 0x47C3A0 is the same Union Y-bottom tie as AnimClass AI.

## Scout897 (2026-11-07, pilot rung 2 Fable, closed; 0 B; Bounce AI 0x4370E0 parked at 99.77; NOTES, rdc.py, lab.py, ins.py, w/ in build/class-work/Scout897/; about 88 tool calls, remote compiles)
- The heavier of the position/velocity reference webs takes ebp. Weights: a depth-1 use is about 1/4 of a top-level use, depth 2 about 1/8; ties go to the first-declared web; weighting is post-CSE and post-inlining (an inline's reference parameter adds nothing; this-> spellings count for `this`). With the target's `fld [ebx+8]` read, our velocity web outweighs position by less than one depth-1 unit. The original has either a position reference at depth <= 1 that emits no code, a slope/cliff form whose velocity stores weigh less while emitting the same stores, or a block structure that lowers the depth-4 weight of the cliff statements.
- PILOT CLOSED. Rung 2 (Scout896, 897): 2 rows, 0 B at about 2%/h all-models per Fable lane; fails the keep rule (about 3 KB per Fable lane-hour). Rung 1: 5 rows, 1 exact (1,571 B). OWNER DECISION: the ladder closes; parked 99+ rows go to normal Opus lanes only with a new mechanism; lanes return to three Opus.

## Scout900 (2026-11-07, closed; r1 rename + r2 JumpJet_To_Walk 0x508AB0 575 B queued; NOTES, j.py, rd/run.sh in build/class-work/Scout900/)
- JumpJet_To_Walk from ra2-decomp 0x00521EB0: needs all three of the COM Move_To (RA2_SHIP_MOVE_TO_VALUE, first row 0x4FF450), comip `!= NULL` tests and comip's two-level destructor (0x509860 renamed to Release_Held, comip _Release); with them VC6 calls 0x509860 out of line at the converted temporary and `this` lands in ebx. OWNER DECISION: accepted (comip is the evidenced COM smart-pointer shape).
- Fly Move_To 0x4BC3E0 (835 B) 54.77 -> 67.02 (w/g2.cpp, overlay hf/): bisect of the twin TU says the `((Coord)to).As_Cell() != DestinationCoord.As_Cell()` test and the `locked` local decide; one refused operator-> inside Is_Locked_To_Straight_Flight is left. Landing needs a Move_To mangling rename and comip re-landing of 0x4BFA10, 0x4BCD50, 0x4BE720, 0x4BF8F0, 0x4BFB90/0x4BFBC0/0x4BFC20. Scenario NoInit ctor 0x65B780: their scenario.cpp fails C2373 against the merged headers.

## Scout901 (2026-11-07, closed; r1 AI_Building 0x4E9660 1,578 B + held Plan_Naval_Yard_Path 0x4EECB0 2,278 B queued; NOTES in build/class-work/Scout901/)
- AI_Building exact with ra2-decomp YR 0x004FE3E0's block shape: the rest of the body inside `if (node != NULL) { ... }` with one closing `return 15`, instead of `if (node == 0) return 15;`. With the early return VC6 kept the four copy stores in source order; inside the wrapper it moves the Type store past the Cell/byte/counter loads, as the original does. A temporary copy `BaseNodeClass(*node)` removes the alias but changes allocation (73.7).
- Insert_After settled as one body: object-first `Length()` unguarded (TibSun/ra2-decomp text); 0x4F7270 gains `#define VECTOR_IMPLEMENT_VECTOR_ACCESSORS` (0 B second plan). OWNER DECISION: accepted. Closes the Scout822 holds for 0x4E9660 and 0x4EECB0.

## Scout902 (2026-11-07, closed; r1 Fly Move_To 0x4BC3E0 835 B queued, Fly.cpp complete; NOTES, s.py, all.sh in build/class-work/Scout902/)
- Exact from ra2-decomp 0x004CCC80: Scout900's g2 plus `unknown_1c = LinkedTo->Position_Coord_004f3f40();` (the missing inline site). The comip header needs its _AddRef level (Add_Held) in operator= for every Fly row to stay exact; GetIID added (no bytes). Process_Landing 0x4BDFB0 changes to `Move_To(next)` under the COM parameter; 0x4BFB90 taken over from population-45 (allow_split). OWNER DECISION: accepted (comip levels are the evidenced header shape).
- 0x4BF8F0 is exact but still uses UnknownHeldComPtr (64.04 with the plain specialization).

## Scout904 (2026-11-07, closed; r1 Rocket Move_To 0x63EA80 202 B queued; NOTES, j.py, unacc.json in build/class-work/Scout904/)
- Rocket Move_To exact from ra2-decomp 0x006632E0 once Move_To takes COMCoordStruct (RA2_SHIP_MOVE_TO_VALUE in first row 0x63D8D0): `unknown_18 = to` goes through CoordStruct's conversion. Locomotor rows left: Drive Draw_Matrix 0x4A0050 (1,189 B, not ported), Ship Draw_Matrix 0x676010 (1,189 B) 95.91 (no twin; by-value Matrix3DStruct return 81.79, the original uses the explicit temp buffer), Mech 0x5919A0 (5,575 B) 88.22, Walk 0x71E220 (4,967 B) not attempted. No unaccepted non-library row uses a COM smart pointer.

## Scout903 (2026-11-07, closed; r1 Techno NoInit ctor 0x6C1F10 409 B queued; NOTES, j.py, rd/ in build/class-work/Scout903/)
- Exact from ra2-decomp 0x006F4300: in their headers CDTimerClass(NoInitClass) is a charged /Ob2 site because its BasicTimerClass base has a user-declared destructor; eleven timers spend the budget the VectorClass ctors would need, so those stay out of line. New guarded profiles in first row 0x49ED90: RA2_CDTIMER_BASIC_BASE (TibSun/YR BasicTimerClass{Started, Timer, user dtor}; layout unchanged) and RA2_STAGE_PLAIN_TIMER (StageTimer as plain CDTimerClass<FrameTimerClass>, Scout721). OWNER DECISION: accepted (TibSun/YR-evidenced class shapes).
- Scenario NoInit ctor 0x65B780 64.00 -> 93.48 (w/b780_a.cpp, overlay hd2/ with RA2_TTIMER_BASIC_BASE): the first TypeList<TechnoTypeClass*> DVC ctor 0x6634E0 still inlines, one site short; next compare UnknownIDSource's class-typed members with the YR ScenarioClass. Bullet Draw_It 0x4610D0 99.27 and Techno Take_Damage 0x6CDC40 93.87 flat (untried: the twin's `!(HeightAGL <= 10 && ...)` block in case 4).

## Scout906 (2026-11-07, closed; HELD 0x65B780 exact draft at build/class-work/Scout906/d/r1, 171 B; NOTES in build/class-work/Scout906/)
- UnknownIDSource (Scenario) NoInit ctor 0x65B780 is exact with Scout903's timer profiles (RA2_TTIMER_BASIC_BASE, RA2_CDTIMER_BASIC_BASE) plus RA2_SCENARIO_FLAG_CTOR: an empty user-declared default ctor on the 41-byte UnknownScenarioVariable_004B5AB0 so Variables[50]/LocalVariables[50] become charged arrays. No source has that ctor (TibSun/YR ScenarioFlagType has none); in YR the extra charge comes from YR-only StartingPoints[8]/HouseHomeCells[8]. OWNER DECISION: HELD; an evidence-free empty ctor that only spends budget is steering. Lands when a real RA2 member or ctor supplying one charge before AllowableUnits (or one site after AllowableUnitCounts) is evidenced. Fallback 93.48 (Scout903 w/b780_a.cpp).
- Ctor-budget rows still listed in older entries are already accepted (Options_Menu_Proc 0x4DD8A0, WDT Map ctor 0x729330, WDTState 0x72BEF0, Session ctor 0x66E380, ProgressScreen 0x61ECA0, PaletteName::Load 0x603380, Unit Read_INI 0x706AE0). VoxelAnim ctor 0x70C800 85.37 (draft needs BounceClass::Init rename). Untried: Create_Device 0x402C70 90.86.

## Scout905 (2026-11-07, closed; 0 B; NOTES, sm2.py (slot map), keep/ in build/class-work/Scout905/)
- Mech Movement_AI 0x5919A0 88.22 (keep/mech_v1_8822_goto.cpp; still has goto/empty-block steering, not deliverable): residue is frame-slot assignment (target slot map in NOTES). Lead: mech_h3b_8323_frame4c.cpp makes the 0x30 slot's members exact by using `CoordStruct(Cell(tube_ptr->ExitCell), 0)` but the frame shrinks to 0x4c; something keeps the 12 B temps out of the angle's slot. Natural same-score forms listed for cleanup.
- Walk Movement_AI 0x71E220 57.72 / shape 93.06 (keep/walk_W4_5772_shape9296.cpp): blocked by `and esp,-8` alignment (target plain `sub esp,0x38`, ebp = this). Ctor 0x41B630 out of line only at the first Adjacent site implies a deeper chain there or more inline sites later.
- OWNER DECISION: both parked; reopen only with a new mechanism (frame alignment trigger for Walk; slot packing for Mech).

## Scout908 (2026-11-07, closed; 0 B; rescore table in build/class-work/Scout908/NOTES.md, x/results.jsonl)
- No parked draft moved under SP3 (Scout818 had already rescored 60 rows at 90+ on 2026-11-06; my brief missed that). 707 unaccepted rows, 340,877 B. Older NOTES "90+" figures are mostly shape/loose scores; real scores there are 60-88. Rename-fixed drafts in w/fix/. The SP3 rescore idea is spent.

## Scout899 (2026-11-07, closed; r1 Dropship_Screen 0x4A6B90 10,797 B queued; NOTES, ds/ tools (rdc2.py, g2.sh, sr.sh) in build/class-work/Scout899/)
- Exact in the TibSun dropship.cpp shape without the clock stand-in: the target never calls Find_Type_Index 0x4A6B50 or Add_Type 0x4A6940; /Ob2 inlines them (5 sites, final loop), so the callee's source form sets Dropship's two count ties. Find_Type_Index re-rolled to one `TypeList<TechnoTypeClass *> &units` reference (stays exact with Add_Type/Remove_Index/Clear). Pilot roll through Random_Pick(0, 0x7FFFFFFE). ButtonFadeEffect/CrossDissolveEffect are `struct` (RTTI PAU). First row 0x4A6720 defines SHAPE_FILE_EMPTY_RECT and the four guard macros at line 1.
- OWNER DECISION: accepted. The `&units` reference is a used local (three uses), not an alias chain; Random_Pick is the existing template for TibSun's RandomNumber; Scout884's approved sites carried over. Earlier "tail sites + 30 symbols" calibration was a stand-in for the inlined callee's form.

## Scout907 (2026-11-07, closed; 0 B; NOTES, pair.sh, cut.py, rd/hdr (five RA2 declaration edits) in build/class-work/Scout907/)
- Techno Take_Damage 0x6CDC40 93.87: the twin case-4 block is byte-identical to the goto form. The twin text with their headers reproduces the original's case-1 reload `mov edi,[esp+0x20]` once five YR declarations are made RA2 (Voc PlayAt/PlayIndexAtPos and Combat_Lighting `__fastcall`, no `bool reverse` in AnimClass ctor, no extra HouseClass* in ParticleSystemClass ctor or Take_Damage), so a declaration in our tree decides the tie. Resume: bisect declarations between the trees (const Techno_Type_Class(), TypeList const Count/operator[], Random2Class operator int, CDTimerClass(int) assignment).
- Drive Draw_Matrix 0x4A0050 and Ship 0x676010 both 95.91 (w/d3.cpp port): parked; natural Slope_Ratio gives 82.37 (Value 0x4A4D20 inlines in chain 2); TibSun/ra2-decomp write `return RampTimer.Progress();`. Create_Device 0x402C70 was already accepted (24ba6f202); older entry stale.

## Scout909 (2026-11-07, closed; 0 B; NOTES, keep/ in build/class-work/Scout909/)
- Every unaccepted game row of 150 B-2.5 KB already has a draft; undrafted rows are CRT/asm at 0x77E000+ or classified fragments. mine.json "best" overstates (takes any number on the line).
- Read_Text_File 0x6F9790 (1,317 B) 70.92 -> 82.59 with lscore (keep/rte2.cpp): needs Collapse_White_Space inlined while the second Reverse_String stays out of line, reached only through Str430's `int duplicate ... if (duplicate) {}` placeholder (steering, not deliverable); three registers rotated in the inlined Convert_String (keep/rtr1.cpp static helper fixes `run` in ecx but breaks the window). Draw_Sync_Bars 0x626CB0 52.58 -> 56.63 (keep/g2a1.cpp; original keeps bar_rect.Width in edi).

## Scout910 (2026-11-07, closed; 0 B; NOTES, t/js.py, w/ in build/class-work/Scout910/; scored locally against the brief)
- Inlined-callee check found no lever: 0x5E0DA0 taken into 0x5E9410's population inlines into both callers (36.27), so it lives elsewhere; Bounce's Slope_Vector alternatives all lower; Place_Tiberium's Union overlay forms flat; Repair_Bridge's +0x25A operand order in `origin = Adjacent_Cell(origin, step)` is not a count tie.
- Bullet Draw_It 0x4610D0 lead: `double horizontal = Velocity.Horizontal_Speed();` keeps 99.27 on HEAD headers (Scout859 ov5 no longer needed); `double const &horizontal` (accepted Get_Pitch 0x41B6E0 form) with ov5 fixes the +0x114 miss but moves the direction reads (97.82). Next: a real BulletVelocity::Get_Pitch member with that body plus the real `Point2D const &` signature for +0x17D.

## Scout913 (2026-11-07, closed; r1 Bullet Draw_It 0x4610D0 918 B queued; NOTES, t/sc.py, t/fp_remote.py in build/class-work/Scout913/)
- Exact in the TibSun/ra2-decomp twin shape: `matrix.Rotate_Z(Velocity.Get_Yaw().As_Radian32()); matrix.Rotate_Y(-Velocity.Get_Pitch().As_Radian32());` with real guarded accessors (bullet.hpp BulletVelocityXY::Get_Yaw, DirType Get_Pitch, TibSun Horizontal_Speed body; dir_type.hpp TibSun face.h Round_To_32, As_Dir32, As_Radian32). Westwood `return(expr);` parentheses in the accessors are needed (bare `return expr;` 98.91). Get_Pitch returns DirType under the guard (TibSun type). OWNER DECISION: accepted; TibSun-evidenced accessors and Westwood return style.

## Scout912 (2026-11-07, closed; 0 B; NOTES, join.py, sc_eg.sh in build/class-work/Scout912/)
- Egos Show_Who_Was_Responsible 0x4B37C0 (2,924 B) 98.62 -> 99.54 (w/eg_f1.cpp, lscore): fade loop on fade_y (twin hint from ra2-decomp data/attempts.csv, YR 0x004C3E30 matched with an overlay, text unpublished; flagged). Left: frame/step 4-byte spill slots swapped ([esp+0x74]/[esp+0x50]); not declaration- or count-driven (about 70 variants).
- Peer 0x74E5E0 99.85: every Westwood/TibSun timer form 94.05; only the non-Westwood Probe reread reaches 99.85 (not deliverable). 0x68CCE0 99.37 (inner-loop exit reload order), IPX Service 0x525F60 97.99 flat. RadBeam 0x635C30 draft needs `abs` declared on HEAD; Wait_Callback 0x73E100 96.51 is the same slot-swap class as Egos.

## Scout911 (2026-11-07, closed; r1 Techno Take_Damage 0x6CDC40 4,432 B queued; NOTES, mix.py in build/class-work/Scout911/)
- Exact: separate `case RESULT_NONE: break; case RESULT_MAJOR: break;` labels (ra2-decomp shape) instead of `case 0: case 3: break;`, plus Scout907's twin case-4 block. Merged labels thread table entries 0 and 3 to the `cmp edi,4` merge point and keep result in edi, so the case-1 reload never appears. Not a declaration: our text in their headers shows the same miss (mix.py region swap found it). Scout907's "identical cut pair" differed in the case labels. Unit include trap: shared/building.hpp adds a 16th initializer; include building_type_class.hpp and building_class.hpp instead. OWNER DECISION: accepted (twin shape, attributed).

## Scout915 (2026-11-07, closed; 0 B; NOTES, rss.py (remote sweep_seeds), sweep/queue.md in build/class-work/Scout915/)
- Fresh SP3 seed sweep with the current seed_candidate over 201 unaccepted rows (252,826 B; 705 rows, 339,850 B in all): 0 byte-exact, none at 95+; every parked draft beats its seed. The automated seed queue is spent for game code. Preview_Tile 0x52E390 (52 B) flat at 81.25 (pt/w1.cpp; `level` load order before `pop esi`). Fill_Color_Combo 0x4D2080's 53 B bound is a Ghidra no-return cut; real body is the Near517 draft at 86.09.

## Scout914 (2026-11-07, closed; 0 B; NOTES, t/, w/pm*.cpp, h/all, h/u1 in build/class-work/Scout914/)
- Westwood `return(e);` across all 1,203 shared-header sites (lab overlay h/all) and TibSun's Union text moved none of AnimClass AI, Place_Tiberium, Bounce, Repair_Bridge, 0x569320, Mech. Ship Draw_Matrix: TibSun's whole timer chain leaves the natural Slope_Ratio at 82.37; parked.
- Projectile_Motion 0x593870 (2,101 B) 99.22 (w/pmD1.cpp): with double-returning sqrt/atan2 helpers, bare returns give 97.19 and `return(...)` restores 99.22; outer parentheses on As_Radian cost 97.34. Two FP scheduling ties left (sub esp,8 placement after 0x41B630; delta.Z load order). Landing needs porting onto shared dir_type.hpp / bullet_velocity.hpp / TPoint3D under first-row guards (0x593680).
- RA2_DIR_MISSILE_ANGLES in dir_type.hpp writes As_Radian as `double(...)` (TibSun `(double)(...)`); rows inlining As_Radian should be scored with the C-style form.

## Scout916 (2026-11-07, closed; 0 B; NOTES, rls.py (remote lscore), js.py, scan.py, x/scanall.json in build/class-work/Scout916/)
- No parked switch row is decided by merged/separate labels, default placement or break/return. Egos 0x4B37C0 99.54, Missile 0x448400 99.77 (two instruction-order ties in EMP case 2), Host_Dialog_Proc 0x5BEFE0 99.07 unchanged; Building Take_Damage 0x43EE70 now 88.74 on HEAD (site-2 inline budget). Wait_Callback 0x73E100 and Draw_Placement_Cursor 0x473F20 have no switch.
- Lead: Mouse_Left_Up 0x49B0F0 61.78 -> 62.84 by re-rolling the inlined helper DisplayClass::Unknown_0049EAD0 (switch on `mouse`; exact standalone in five forms) to `default: return mouse;` or an early-return guard; a helper's return vs assignment form moves where the caller loads the switch variable.

## Scout917 (2026-11-07, closed; r1 rename + r2 Veinhole Draw_It 0x710880 312 B queued; NOTES, s.py in build/class-work/Scout917/)
- Near-twin list: 20 of 111 rows still unaccepted; most are asm/CRT, pads, held or parked. Veinhole Draw_It exact from ra2-decomp 0x0074D490 once Tactical 0x6AA510 is Add_To_Selectables(ObjectClass *, Point2D) by value (twin name and ABI); the by-value parameter decides it (an (int, int) overload reproduces our 81.32).
- r1's header adds `void __fastcall Unknown_006AC420();` (a real function Render 0x6A45A0 calls with no arguments) to hold Print_CRCs 0x62A360's declaration counter; the twin's MAX_SELECTABLE_OBJECTS enum and Draw_Sparkles declarations break other rows. OWNER DECISION: accepted, flagged hypothesis: it declares a real function of the unit, not a dummy; owner/convention stay hypotheses until 0x6AC420 is recovered.
- Fogged Draw_Fogged_Objects 0x4C1010 (2,711 B): ours 50.26; twin text in twin headers 64.88 (about 51 YR-only instructions to strip, then region-mix). Main_Game 0x481BF0: twin has an `__asm` stack capture (needs a ruling). PlanningToken Destroy 0x6130B0 needs renames first.

## Scout918 (2026-11-07, closed; 0 B; Projectile_Motion 0x593870 parked; NOTES, h/a overlay, w/s0.cpp, w/p0.json in build/class-work/Scout918/)
- Ported onto shared headers (guards RA2_DIR_MISSILE_INLINE, RA2_BULLET_MISSILE_TVELOCITY, RA2_TPOINT3D_TIMES; TibSun face.h/velocity.h text): joined 95.86; operator+ 0x5940B0 then inlines. pmD1's `target_coord == Coord(unknown_geometry_l)` costs about 45 IL units that keep operator+ out of line; no natural source for that site found (ra2-decomp's YR row also sits at 95.3). The two FP ties stay flat at 99.22 (not type-count sensitive). OWNER DECISION: parked after two zero-byte lanes (Scout914, 918); reopen with a TibSun Coord class kept separate from CoordStruct or a measured budget window.

## Scout919 (2026-11-07, closed; 0 B; Building Take_Damage 0x43EE70 parked at 88.74; NOTES, rd/pp.sh, rs.sh, rp.py in build/class-work/Scout919/)
- The twin tree has the same miss (Length out of line at site 2), so region swaps cannot help. Budget probes: our root 3262, site-2 R2 2494, N2 17, b2 146; Deconstruction 0x445B30 (exact) needs b_D 143 out of line, so with one shared chain the inline-Length window's lower edge must sit in (143, 146] (now 180). Needs about +283 code-free IL, 4 fewer root sites after site 2, or such a chain-size change; none natural found. Parked.
- Tool: macOS `clang -E` preprocesses a ra2-decomp-tree TU into one file that scores remotely (rd/pp.sh, rs.sh), no local Wine.

## Scout921 (2026-11-07, closed; 0 B; NOTES, g3-g6.py, x/sig.txt, x/hi.txt in build/class-work/Scout921/)
- By-value struct ABI sweep: 104 byte-identical twins carry more struct parameters than our symbols, but only StripClass draw 0x67F800 (90.46, w/sd0.cpp; misses are 0xabcd64 subtraction order and SelectButton index form), LdPrgMgr 0x535BF0 (codex4) and Set_Map_Dimensions 0x5484E0 (already by value) call such callees from unaccepted rows. Other signature differences compile identically. The lever is spent for direct calls. Next ABI-shaped target: PlanningToken Destroy 0x6130B0 (77.68) after the 0x6144F0 and UnknownTechno408 renames.

## Scout920 (2026-11-07, closed; r1 Draw_Fogged_Objects 0x4C1010 2,768 B queued; NOTES in build/class-work/Scout920/)
- Exact from ra2-decomp 0x004D1890 (50.26 -> exact): the twin's "YR extras" were calling-convention effects (4-argument Intersect and Z_Lepton_To_Pixel `__fastcall`); RA2 has the same overlay byte save/restore. In our tree: twin text in our names plus five unit macros (RA2_RECT_POINT_INLINE, COORD_TPOINT3D, COORD_FROM_CELL_INLINE, TPOINT3D_DIFFERENCE, VECTOR_SIGNED_INDEX), `TPoint3D<int> *position = &data->Coord` (twin-shaped; sets the Draw_Shape argument copy order). body_bytes includes the 5-entry jump table and 31-byte index table. map_cell.hpp gains drawer/brightness fields copied from cell_class.hpp. OWNER DECISION: accepted.
- Trap: an `--include` overlay does not override a twin header that another twin header includes; test header edits with a full header-folder copy.

## Scout922 (2026-11-07, closed; r1 IPiggyback Query 0x454C70 117 B queued; NOTES in build/class-work/Scout922/)
- Identical-twin leftovers classified: 24 MASM rows (0x77EFC0-0x7813EB) and inline-asm twins (Get_RDTSC 0x5ABF70/0x5ABF60, LCW_Comp 0x534D40, XSurface::Fill_Rect 0x7743C0, BlitTrans 0x775980/0x4861C0) go to the evidenced-assembly ledger; MapGenerator ctor 0x577010 is Windows scope; ??_E 0x682540 has no evidence for its element type. Bogus rows inside accepted bodies (retire candidates, codex4 r106 precedent): 0x4D0020, 0x4EAB37, 0x50FCF0, 0x6221F8, 0x68633A, 0x704A9F, 0x75272B, 0x6B224E, 0x73B683; 0x5B8484 sits inside an uninventoried 9-byte InitializerBase ctor at 0x5B8480 (needs a bounds row).
- IPersist Query 0x454BF0 is exact alone but, once visible, Repair_Mission 0x447260 inlines it at depth 2 and emits an extra Attach<IPersist> COMDAT (best 92.40); needs the comip model (ComPtr297/299) or Repair_Mission's extra inline sites.

## Scout923 (2026-11-07, closed; r1 rename + r2 PlanningToken Destroy 0x6130B0 513 B queued; NOTES, env.sh in build/class-work/Scout923/)
- Destroy exact from ra2-decomp YR 0x00636310 (`Cancel_Owner(); Owner = 0; delete this;`) once 0x6144F0 is the free `__fastcall Planning_Unlist_Token(PlanningTokenClass *)` and Planning_Unlist_Techno 0x614550 is in the twin form; each alone 80.70/77.68.
- r1 adds three real accessor declarations to planning.hpp (Set_Loop 0x613D40, Get_98 0x613DC0, Get_99 0x613DD0; twin names) so Planning_Update 0x614010 stays exact (declaration-counter tie: 1-2 extra declarations 99.55, 3-8 exact). OWNER DECISION: accepted, flagged, as Scout917: declarations of real functions of the class, not dummies.
- 0x616A50 77.83 (`add edx,ebp; test; jl` vs our fused `js` at the first inlined Node_At(0)); recheck 0x614010 when it lands. UnknownTechno408 -> PlanningTokenClass rename is readability-only (wide header change). Left_Down 0x617340 not attempted (twin is a stub).

## Scout924 (2026-11-07, closed; 0 B; NOTES, hdr/ (RA2-ized twin headers), wscan.py, msr.sh, gp.py, v3.sh, d/r1_NOT_LANDABLE in build/class-work/Scout924/)
- ra2-decomp compiles with `/O2 /Ob2 /Gr /GR /MT /DWIN32`: unannotated free/static functions are `__fastcall`; the earlier `__fastcall` header edits only imitate /Gr. Compile twin TUs with /Gr. RA2-ization edits (Draw_Shape tint, AnimClass/ParticleSystemClass ctors, Take_Damage HouseClass* across all overrides, FUN_00457DE0(bool)) recorded with evidence.
- Twin-score table (twin text, RA2-ized headers): only Draw_Placement_Cursor 0x473F20 reaches shape 100 (89.44); others 31-69 (YR body changes; Major_Version 0x712E30 bound is mid-function).
- Draw_Placement_Cursor exact with the twin's Find_Object 0x471760 (inline Cell_Occupier(alt) accessor, while loop) and Cell_Object 0x471830 forms, but the cheaper Find_Object then inlines into Preview_Cell_Color 0x4710D0 (fixed by the twin's Building_Visual helper) and Closest_Free_Spot 0x4764B0 (68.24; needs about 30-60 more units before its first Get_Gate). Round held. Leads: Is_Clear_To_Build 0x4718B0 needs this 0x471830 rewrite (rename first); 0x764B30 without the YR early return.

## Scout925 (2026-11-07, closed; r1 IPersist Query 0x454BF0 117 B queued; NOTES in build/class-work/Scout925/)
- IPersist Query exact with Repair_Mission 0x447260 kept exact: all 14 `Contact(0)` in Repair_Mission become TibSun's `Contact_With_Whom()` accessor (radio.hpp, under RA2_RADIO_CONTACT_WITH_WHOM in first row 0x438500; unguarded it moves 0x589AC0/0x4F1190). The 14 wrapper sites supply the pending inline sites that keep the query out of line at depth 2 ((R - s_ctor) // N). comip header overlays were not the lever. OWNER DECISION: accepted (TibSun accessor; one rule for the whole function).
- Follow-up: 0x453EA0 (_AddRef row) still uses `#pragma auto_inline(off)`; a full comip model with comip forms in Mission_Unload might make it natural.

## Scout926 (2026-11-07, closed; 0 B; NOTES, js.py, cjt.py, jt2.py, srch.sh in build/class-work/Scout926/)
- DisplayClass left: Mouse_Left_Up 0x49B0F0 (2,145 B) 62.84 and MapClass Set_Map_Dimensions 0x5484E0 (5,322 B) 84.61; unit row Set_Cursor_Pos 0x4994D0 78.48. No YR bodies exist for them. Mouse_Left_Up: the shadow switch is a full TibSun-style switch in `if (shadow) {...} else {...}` (w/mu2.cpp, table 0..0x41 matches); open: which copy of merged identical blocks survives, and cell in ebp vs ebx. Set_Cursor_Pos: twin Passes_Shroud_Check takes `Cell const &` (ours `*`); with it the temp slot is right but the frame shrinks 0x14 -> 0x10 (65.47). OWNER DECISION: all three parked (several zero-byte lanes).

## Scout927 (2026-11-07, closed; 0 B; NOTES, v3.sh, w/ in build/class-work/Scout927/)
- Cursor trio still held: no Find_Object form serves both Draw_Placement_Cursor (cheap forms) and Closest_Free_Spot 0x4764B0 (fa only). Closest needs one extra inline site after the second Get_Gate or about 42-54 charged units before the first. Get_Gate is real row 0x476750 (rename `unknown_476750` -> Get_Gate, BuildingClass*). Best Closest 85.51 (w/cfB2.cpp, `coord = xcoord - Coord_Fraction(xcoord)`, but needs a Z-zeroing Coord_Fraction that is not TibSun's; X/Y/spot_index register tie left). OWNER DECISION: trio parked; next lane on this unit is the last unless it lands.

## Scout928 (2026-11-07, closed; 0 B; NOTES, w/K5n0.cpp, h1/shared in build/class-work/Scout928/)
- Psi detector 0x4386F0 (865 B): structure solved by calling the unit's accepted member helpers 0x44DB40 (cells) and 0x44DAA0 (technos) for the four distance tests (twin FUN_00452940/FUN_004528A0), inlined at depth 1; twin `Is_Foot()` reproduces the flag byte store. Natural draft 61.54 (shape 89.31); probes reach 79.25 only with +2 free sites after site 4 or about 250-330 charged units between the target block and Is_Foot. Flagged forms: early-return Is_Target_Cell, `bool hit = ...; if (hit) return hit;`. Accessor names did not move Closest_Free_Spot, Take_Damage, Read_Text_File, Mission_Attack, Area_Modify or the VoxelAnim ctor.

## Scout929 (2026-11-07, closed; r1 Audio_Event_Create 0x405170 383 B queued; NOTES in build/class-work/Scout929/)
- Audio_Event_Create exact from ra2-decomp 0x00405190 (Scout839 twin draft + operator new fallback): header bisect found AudioEvent +0x18 is `volatile int flags` (signed) in the twin; signed lets the inlined Free_Stopped loop hold 0x80 in bl. audio.hpp makes Flags `int volatile` under the existing RA2_AUDIO_EVENT_SERVICE. OWNER DECISION: accepted (twin field type).
- Stale table rows: 0x764B30 is inside accepted CChatEventSink::OnUserKick 0x764B00; Major_Version 0x712E30 is inside accepted Minor_Version 0x712E10 (retire candidates).
- Net2SetHouseAndColor 0x5BCCF0 (403 B) shape 98.88 (keep/N1.cpp; who/house register swap, twin not exact in its own headers). Do_Chrono_Reinforcements 0x63A880 (1,567 B) 94.67 (w/ch2.cpp; with RA2_SHIP_MOVE_TO_VALUE every instruction right but esi/edi swapped across the function, 83.71; w/ch10.cpp fixes registers but loses `and eax,0xff; test`).

## Scout931 (2026-11-07, closed; 0 B; NOTES, w/, x/ in build/class-work/Scout931/)
- VoxelAnim ctor 0x70C800 85.37 -> 89.25 (w/t2.cpp, PRE w/pre_th.h): `BounceClass::Init` call with RA2_BOUNCE_DECLARE_MEMBERS; meteor `coord.X - unknown_128 * velocity.X`; TibSun vanim.cpp:55 statement shape (attribute if landed); RA2_RADAR_ADD_THREADED changes the shared Add (whole-population check needed). Left: IsAllocated/IsMeteor tests as `mov; test` vs our `cmp [m], bl`; slot53(&start, 0) takes cached zero ebx (one zero use drives the meteor-block registers); untried: slot 53 as `Unlimbo(CoordStruct const &, DirType = DIR_N)`.
- BuildingLight AI 0x433970 78.88 (shape 98.45): frame 0xC4 vs 0xB4 (16 bytes of locals missing); the "separate Kind_Of call" was a diff artefact; draft helpers are invented; TibSun blight.cpp:173 is the shape source. Draw_It 0x433380 66.29 blocked on a coord.hpp decision. IPX Service 0x525F60 has no draft (heavy goto flow beyond TibSun ipxmgr.cpp:936).

## Scout932 (2026-11-07, closed; 0 B; NOTES, keep/ in build/class-work/Scout932/)
- Do_Chrono_Reinforcements 0x63A880 83.71 with RA2_SHIP_MOVE_TO_VALUE (94.67 without): a weight near-tie of the object web vs the cellptr web for esi; one extra depth-2 cellptr use (lab) fixes all registers. About 25 natural variants flat; not count-driven. Net2SetHouseAndColor 0x5BCCF0 shape 98.88 (keep/n1.cpp, twin slot_name local): ebp near-tie between who and house (about 0.5 weight). Both parked.

## Scout934 (2026-11-07, closed; 0 B; NOTES, inside.py, gap.py in build/class-work/Scout934/)
- Correction to Scout922/929 and my brief: the plan `retire` key only acts on accepted catalog regions (codex4 r106's 0x75272B was a 1-byte seed region). Inventory rows inside accepted extents are already skipped by the unaccepted count (831 such rows at 0c1b9736f). Already covered, no action: 0x4D0020, 0x4EAB37, 0x50FCF0, 0x6221F8, 0x68633A, 0x6B224E, 0x704A9F, 0x712E30, 0x73B683, 0x75272B, 0x764B30, 0x6CEA7F. The other 19 fragment rows sit in gaps of unaccepted functions and drop out when those land. Unaccepted: 694 rows, 330,040 B.

## Scout930 (2026-11-07, closed; 0 B; Set_Map_Dimensions 0x5484E0 84.61 -> 94.54 scored as a one-row unit; NOTES, keep/z3_9454.cpp, hI overlay, md.sh, res.py in build/class-work/Scout930/)
- Natural steps: TibSun `int cell_height` parameter, declaration order, `Cell dcell = c->Fetch_CellID();` accessor, `int cellcount;` assigned only in the then-arm (frees edi, fixes the frame slots). Left: the `cellcount = 0` store before `test al,al` (every outside-the-arm form 80-85), `test esi,esi` vs `cmp esi,edi`, the second loop's CellClass operator= bit-16 copy (3 vs 4 instructions), end-of-list compare in cx vs dx.
- Landing needs a rename (slot 28 third parameter bool -> int, TibSun signature; map.hpp:455, radar.hpp:200 thunk 0x630300) and scoring inside population-4310 (the one-row unit carried inline copies of operator[] 0x548070, In_Radar 0x54AAB0, Reset_Iterator 0x55A550). The uninitialised `int cellcount;` is used only under the same guard; acceptable, flagged.

## Scout935 (2026-11-07, closed; 0 B; NOTES, cfg.py (bounds/tables), norm.py, keep/ in build/class-work/Scout935/)
- OwnerDraw gap 0x5F4BA0-0x5F9FB0 holds two functions: ComboBox proc 0x5F4BA0 (6,500 B code, full extent 6,896 B with 3 dword + 3 byte tables) and ListBox proc 0x5F6690 (14,217 B code, full extent 14,624 B, 5 dword + 5 byte tables); 14 interior inventory rows are not functions. TibSun ComboBoxCtrlProc/ListBoxCtrlProc are the counterparts; ra2-decomp has no text (their own best scores 64.5 / 37.4).
- ComboBox 69.77 (keep/cb_c0_6977.cpp); keep/cb_v1_6835_n1959.cpp with TibSun's direct `Get_Pointer((unsigned int const &)window, &data)` is the first draft with the original's registers (shape 97.05) but lacks the original's by-value `window` key copy (frame 0x2B7C vs 0x2B80); every key-copy form flips the registers back. ListBox has no draft (31 KB seed).

## Scout936 (2026-11-07, closed; R r1 slot 28 third parameter bool -> int queued, 0 B; NOTES, x/real*.txt in build/class-work/Scout936/)
- Mangling: VC6 back-references `_N`, so the compiled form is `_NH1@Z`. Set_Map_Dimensions cannot join population-4310: Map.CPP rows use stand-in map_cell.hpp/map_techno.hpp; the draft's implicit CellClass operator= needs the real cell_class.hpp with RA2_CELL_FULL_ASSIGN, which breaks about 35 Map rows written with masks on unknown_12c/unknown_140 (VC6 merges consecutive constant bitfield stores into `and al,0xfc` / `or al,3`, so natural bitfield spellings exist). Ties unchanged; TibSun `int cellcount = 0;` hoists the store but moves slots (85.39).
- OWNER DECISION: land the evidenced rename; hold Set_Map_Dimensions (94.54 one-row). The Map unit swap to the real CellClass plus a bitfield rewrite of the mask rows is a recorded project for when the remaining ties have a lead.

## Scout933 (2026-11-07, closed; HELD BuildingLight AI 0x433970 exact draft, 1,818 B, build/class-work/Scout933/d/r1 with d/landing.held.txt; NOTES in build/class-work/Scout933/)
- AI 78.88 -> 100 from TibSun blight.cpp (attributed): `v = mtx * v`, case 3 `following->Distance(Owner->Center_Coord())`, TibSun cell scan, `CoordStruct::Length` as `x*x + (y*y + z*z)` with double locals, `ObjectClass::Distance` via Coord_Distance, under RA2_BUILDING_LIGHT_DISTANCE (coord.hpp, object.hpp). The last points come from two single-use unit-local helpers, `Spring_Light(building)` (one Spring call) and `Is_Light_Target(house, object)` (one condition); written in place the row is 90.57.
- OWNER DECISION: HELD. Single-use helpers with no TibSun/RA2 evidence whose only effect is inline budget are steering (consistent with the rejected Scout884 Read_Dropship_Clock wrapper). Lands when evidence for the helpers, or another natural source of the budget, is found.
- Draw_It 0x433380 66.29: blocked on the coord.hpp question (CoordStruct out-of-line ctor 0x41B630/Length 0x41B780 vs TibSun's separate Coord type UnknownCoord434820 0x434820); next: score Scout601 e1 with r1's guarded Distance headers first. The /Ob2 budget is not spent in plain source order here (late sites refused an earlier ctor).

## Scout937 (2026-11-07, closed; 0 B; first complete ListBox proc draft; NOTES, keep/m2_4979_n3295.cpp, keep/m3_5036_n3165.cpp, region.py, run.sh in build/class-work/Scout937/)
- OwnerDraw ListBox proc 0x5F6690 (14,618 B scored incl. tables) drafted from TibSun ListBoxCtrlProc (attributed): m2 49.79 / shape 88.78 / normalised 3295 of 4434; m3 (Length() spellings) 50.36. Per-case table in NOTES (4 cases 100%, most 60-99%). Main problem: the /Ob2 budget (the original calls Key_Hash 0x601C30/0x602020, cell copy ctor 0x601780 x3, column copy ctor 0x6025A0, Grow_Vector, Clear_Vector, cell dtor out of line; ours inlines more and hits the 35000 cap at the tail). Levers listed: two-level ~WolArrayList, Grow_Vector growth, wlib member forms. Landing needs a new owner_draw_list_box.hpp and a rename unifying UnknownListState_6025a0 / UnknownListEntry_602480.

## Scout938 (2026-11-07, closed; 0 B; ComboBox proc 0x5F4BA0 parked at 70.32; NOTES, sc.sh, keep/cb_c1_7032.cpp in build/class-work/Scout938/)
- Paint case order fix (drop.top/bottom first, then width/height and the two Rects; not TibSun's order, flagged) lifts c0 to 70.32 (n1810) and v1 to 68.53 (n1974). Only the Get_Record inline-return lookup reproduces the original's `data=0` store, key copy and unthreaded not-found path; direct address-taken locals thread the 0. The register colour flip is a weight balance in the small data-writing cases (0x498..0x497, 0x147). Paint region: the original caches 0 in ebp only inside the inlined Get_Item_Text and spills limit. OWNER DECISION: parked past its time box.

## Scout940 (2026-11-07, closed; 0 B; ListBox proc 0x5F6690 second lane; NOTES, keep/f2_4498_n3111_dd16.cpp, run.sh, calls.py, dd.sh, ov/, pre.h in build/class-work/Scout940/)
- One list model under RA2_OWNERDRAW_LIST_BOX_LISTS (wlib/TibSun arraylist.h: dtor `Clear_Vector(); operator delete(Items);`, Shrink_Vector on Remove, generic Clear/Grow/Shrink_Vector templates); tail calls TibSun's ODRemoveFromDict (the real 0x5EDD30); WM_PAINT calls the real 0x5FDA40. f2 (`->Count` reads): 44.98, normalised 3111/4434, 16 inline-decision differences, no fake symbols. 0xA73688 and 0xA73400 are one dictionary type. Case code is laid out in source order.
- Budget probes: the original refuses both top Key_Hash calls, has about 20 more inline candidates (or one deeper chain) late in the function, so more budget is left at the tail. Landing needs the UnknownListEntry_602480 -> UnknownListState_6025a0 rename, the new header, and seven helper rows rewritten as instances of the proc's out-of-line calls (they score 100 as explicit instantiations).

## Scout939 (2026-11-07, closed; 0 B; BuildingLight AI 0x433970 natural 99.61; NOTES, w/best_9961.cpp, ovTB in build/class-work/Scout939/)
- No evidence for Scout933's helpers (TibSun writes both in place). Natural budget source found: 0x41B630 is the TPoint3D<int>(x,y,z) ctor; with RA2_COORD_TPOINT3D + RA2_TPOINT3D_DIFFERENCE the accepted 0x434610 text inlined into AI calls it out of line as the original does, and TibSun's `Map[...].Cell_Occupier()` accessor after Detection_Radius does the helpers' job. All TibSun text (`following->Distance_To(Owner)`, in-place Spring and Is_Ally test). Left: two case-3 Center_Coord temporaries in swapped frame slots (0x28/0xc4). Alternative w/alt_9883.cpp 98.83.
- OWNER DECISION: case order default,1,2,3 (the bytes require case 3 last) and the Coord_Distance form of ObjectClass::Distance (existing shared helper) are acceptable; not yet population-checked under RA2_COORD_TPOINT3D.

## Scout941 (2026-11-07, closed; 0 B; ListBox proc 0x5F6690 third lane; NOTES, sites.py, keep/p0_4542_n3125_dd15.cpp in build/class-work/Scout941/)
- addcolumn through wlib `List_Add_Tail` (Add_Vector(node, Length()); same bytes as TibSun length+add) fixes both addcolumn Grow_Vector calls. p0 45.42 / n3125 / dd 15 adds a second item-text helper Get_Row_Text (getPointer form) beside Get_Item_Text. OWNER DECISION: Get_Row_Text is not accepted (an evidence-free duplicate whose only effect is budget); p0 counts as a lab state. An unqualified `p->~T()` costs two inline levels (??_G wrapping ??1), matching the original's out-of-line ??1. The column cases need extra wlib member levels of their own, and about 10 sites between the top Get_Record and WM_SIZE separate their Key_Hash decisions.
- OWNER DECISION: ListBox parked after three lanes (~45 score, 15 decision diffs); reopen with wlib/TibSun list member text (real member levels) as the source of the late sites.

## Scout942 (2026-11-07, closed; r1 BuildingLight AI 0x433970 1,818 B queued in natural source; replaces held Scout933 r1; NOTES in build/class-work/Scout942/)
- The case-3 Owner->Center_Coord() temporary gets its own top slot 0xC4 only when written at the call site (`following->Distance_YZX(Owner->Center_Coord())`, the accepted Drive/Ship Start_Of_Move helper for the x87 order), with a named `int dist` in a nested target test. Headers: existing Ship SOM Distance blocks also enabled under RA2_BUILDING_LIGHT_DISTANCE (guards only), TibSun `Cell_Occupier(bool bridge=false)` in cell_class.hpp. OWNER DECISION: accepted; Scout933 r1 is withdrawn.

## Scout944 (2026-11-07, closed; 0 B; NOTES, fa.sh (/FAs frame map), w/ in build/class-work/Scout944/)
- Egos 0x4B37C0 99.54: frame/step/pixels are 4-byte spilled webs (2 refs each) in slots 0x3c/0x40/0x64 (0x64 shared with the discarded Fancy_Text_Printf Point2D return buffer). The first web processed creates 0x40, the second 0x3c, the temporary joins the third's slot; ours processes `frame` first, the target last. Between step and pixels, the one with the earlier in-loop first definition is processed later (dead definitions count, definitions outside the loop do not). About 60 natural variants never move `frame`. Wait_Callback 0x73E100 needs more than one box (slot grouping, two push orders, `xor al,al`).

## Scout945 (2026-11-07, closed; 0 B; BuildingLight Draw_It 0x433380 48.81 -> 94.32 shape 100; NOTES, f/..._n1.cpp, sc.sh, calls.py, fa.py in build/class-work/Scout945/)
- Steps: Fast_Asin 0x4BA550 name, RA2_RECT_CORNER_INLINE, early `if (distance < detection) return;` (frame 0xC4), radius `(radius > 0) ? radius : 0; Set_Radius(min(radius, 89));`, `there + CoordStruct(0, 0, 430)` offset forms (TibSun-shaped, flagged). Left: a 12-byte frame-slot tie (there/vec) and stage at 0x30. Blocker: Draw_It needs a 0x434610 body that calls Length() and TibSun's `(double)X*X + ...` Length, but the landed AI 0x433970 drops to 98.83/80.75 under those. Next: a 0x434610 form whose Length inlines in AI but is refused in Draw_It's copy (probe the budget at AI's 0x434530 site). Inventory rows 0x432E95 and 0x434544 not checked.

## Scout946 (2026-11-07, closed; 0 B; NOTES, s.py, fa.sh in build/class-work/Scout946/)
- Frame maps: 0x68CCE0 99.37 is a loop-exit reload order, not a slot; 0x569320 99.49 needs `search` processed before the first-loop Map[] temps (more weight, not tie-break); IPX Service 0x525F60 97.99 is register coalescing (cached zero in ebp doubles as `i`); Team 0x6BDAA0 98.70 and Wait_Callback 0x73E100 96.51 need a missing weight/ref. Radar 0x634670, RadBeam 0x635C30, Repair_Bridge 0x555A60 and Peer 0x74E5E0 residues are not slots. Two zero-byte lanes on slot residue (Scout944, 946): parked.

## Scout943 (2026-11-07, closed; 0 B; Exit_Object 0x440520 still 92.27; NOTES, run.sh, gen.py, gl.py in build/class-work/Scout943/)
- No ra2-decomp BuildingClass::Exit_Object (only Aircraft/Techno/Object versions); TibSun building.cpp:2784 is the only shape source. Both ties follow the total symbol count only (dead locals inside an inlined helper count the same as function locals); Scout891's windows never overlap. About 25 natural spellings neutral, about 10 worse. Untried: re-rolling shared inline helpers that expand here (Dir_To_256/Dir_To_8, Random_Pick, vector Count()/operator[], the CBI Coord ctor) under a Building guard. Parked.

## Scout949 (2026-11-07, closed; 0 B; Bullet AI 0x45F710 ms 81.33 -> 87.78, frame now 0x198; NOTES, w/y1.cpp, h3/, pre3.h, s.sh in build/class-work/Scout949/)
- No ra2-decomp BulletClass::AI; TibSun bullet.cpp:318 is the source. Steps: TibSun bridge test and store order, vertical step via a velocity copy, BuildingLight first-row guards with `Distance_YZX`, HeightAGL `< 10`, Westwood MAX form, NUKEBALL anim lookup, TibSun velocity.h 3-arg ctor (RA2_BULLET_VELOCITY_TIBSUN_CTOR), explicit validity bools, cell lookups first. Largest residue: the original calls BulletVelocity::operator+= 0x4642A0 out of line (position's address escapes, float-to-int conversions redone after the bounce); ours auto-inlines it though its definition comes later in the unit. Lab helpers (Vector_Length_lab etc.) and extra bullet.hpp declarations outside the guard need real names/guards before delivery.

## Scout948 (2026-11-07, closed; 0 B; TechnoClass Fire_At 0x6CA890 still 83.80; NOTES, sc.sh, wr.py, scan.py, keep/ in build/class-work/Scout948/)
- No ra2-decomp body (declared only); TibSun techno.cpp:3781 is the twin. Most of the diff is one frame-order fault: `weapon` (ebx) must sit at [esp+0x64] after pitch, evicted from ebx in three cold arms (Building, EBolt, Temporal). TibSun TypeList::Pick at the sound site fixes that site (base keep/v1_pick_setyaw_7962.cpp, 79.62) but our drafts evict in only one of Building/EBolt. A probe scan says one more callee-saved value in the `abs_z > 200` Building block makes both evictions happen; about 30 natural forms flat. Not count-driven. Next: compare YR gamemd Fire_At 0x6FDD50 bytes (Scout812/yrdis.py).

## Scout947 (2026-11-07, closed; 0 B; NOTES, fin.sh, ai.sh, qscan.sh, w/, ovF/ in build/class-work/Scout947/)
- BuildingLight Draw_It 0x433380 exact with 0x434610 = `int distance = Distance_To(Owner);` (YR twin's banked Sweep_Stage form via TibSun ObjectClass::Distance_To, RA2_BUILDING_LIGHT_DISTANCE_TO), 0x434530 = TibSun Detection_Radius with a function-local `static const double _scale` bound to 0x79C7A8, TibSun Length (RA2_TPOINT3D_LENGTH_TIBSUN), and `Vector3 vec2 = mat * v;` for the second beam edge (fixes the frame groups). But under the TibSun Length the landed AI 0x433970 drops to 98.83: its occupier-loop sub/fild scheduling follows AI's total symbol count and needs +2..+8 natural symbols. Not landed. Inventory rows 0x432E95 (NOP run) and 0x434544 (mid-instruction) are not functions.

## Scout950 (2026-11-07, closed; 0 B; Bullet AI 0x45F710 still diff 61.11 / ms 87.78; NOTES, w/z2.cpp, lab/bis.sh in build/class-work/Scout950/)
- Lab helpers replaced by the real 0x461DE0 Vector_Length/Coord_Offset (moved into the AI row, 0x461DE0 stays 100) and TibSun `::Distance` delta; AI-only declarations under RA2_BULLET_AI. operator+= 0x4642A0: unit order is not the cause (VC6 inlines later definitions); our site has ample budget; in the original, 0x4642A0, 0x41B630, 0x434820 and 0x41B780 are deferred COMDAT copies, so the ballistic step must sit under at least two charged inline levels (Detach-style helpers) that starve it. Forcing += out of line (lab) gives the original's ftol count but frame 0x180, so the current 0x198 is partly accidental. Parked.

## Scout951 (2026-11-07, closed; 0 B; Infantry Per_Cell_Process 0x500AA0 natural 86.18, lab 93.45; NOTES, w/n0.cpp, w/lab0.cpp in build/class-work/Scout951/)
- No ra2-decomp twin (YR 0x519630 unmatched); TibSun infantry.cpp:727 is the source. The lab draft differs only by an As_Building mask at 0x741 (target plain `cmp eax,6; jne`). The natural miss is a margin of about one IL reference: the original has one more surviving `building` reference (or one fewer bridge-loop `y` reference) in the engineer block; not a symbol-count tie; about 25 natural forms flat. Untried: rewrite on the real CellClass instead of the UnknownCellClass/Map_Cell wrappers (bitfield reads add base-pointer references, Scout824).

## Scout952 (2026-11-07, closed; 0 B; TechnoClass Fire_At 0x6CA890 79.62 -> 89.02 natural; NOTES, keep/R_kind_ternary_8902.cpp, combo.py, perm.py in build/class-work/Scout952/)
- Frame-order fault fixed: in the Building arm `int kind = building != 0 ? building->Kind_Of() : 0; if (kind == 6)` (or the two-statement if form) gives weapon its [esp+0x64] home and evictions in all three cold arms. OWNER DECISION: the `kind` local is natural (a used value with a default). YR gamemd Fire_At 0x6FDD50's Building arm is identical; TibSun's `(double)abs_z < y` is code-neutral. Left (49 lines, register/operand order): the 0x3f2 imul pair (likely drives 0x41e-0x50a), the 0xdd2 Set_Pitch sum order (X,Z,Y vs X,Y,Z), 0x11e1 zadjust, the 0x1624 Team register, 0x170a Add operands (VECTOR_ADD_NAMED_LENGTH fixes it but breaks Greatest_Threat 0x6C6530). Not declaration-count sensitive.

## Scout954 (2026-11-07, closed; 0 B; Per_Cell_Process 0x500AA0 parked at 86.18 natural; NOTES, w/c4.cpp in build/class-work/Scout954/)
- Real-CellClass rewrite (cell_class.hpp, Cell_Unit/Cell_Aircraft, IsoTileIndex/OverlayIndex, IsUnderBridge bitfield) compiles in the population and scores exactly 86.18; `Kind_Of()==6` already gives the plain `cmp eax,6; jne`. The only miss is the engineer-block register contest (target keeps building in ebx). Over 300 code-identical variants across four lanes; parked. Possible lead: header-level declaration order/type count in BuildingClass/TechnoClass (no twin to bisect against).

## Scout953 (2026-11-07, closed; 0 B; NOTES, w/pa.cpp, w/H_pt1_n5.cpp, tohigh.py in build/class-work/Scout953/)
- Damage_Train_Bridge 0x5539B0: best deliverable still codex4's draft (73.90 here). Per-case full tails with `return(true)` in cases 6/7/8/15/16/17 (VC6 cross-jumps them into one tail) give the original's arm registers; `middle_cell + Cell(dx, dy)` coordinate sites add pending inline sites. w/pa.cpp 63.96 has entry/guard/switch registers right with only the NS Clear 0x42CFB0 inlining; a lab probe with 2-5 empty inline calls after the NS block gives every instruction (87.44, frame slots left). Needs natural 2-5 pending sites there. Damage_High_Bridge 0x559000 51.03 -> 56.15 (two group tails must stay apart).

## Scout956 (2026-11-07, closed; 0 B; NOTES, w/ in build/class-work/Scout956/)
- Laser 0x6C9DF0 (560 B; bound: ret 10h at 0x6CA01D, ends at accepted 0x6CA020) 78.05: the residue is one register decision (our cached 0 in ebp beats `depth`, original keeps depth in edi); about 30 natural forms flat. Evaluate_Object 0x6C5570 91.81 (method web in eax vs edx at the 0x800 test). Area_Modify 0x6C5270 96.38: VC6 normalises source operand order of the sums; the difference is a register-tuple tie at site 4. Tunnel depth 0x6CFB60 was already accepted.

## Scout957 (2026-11-07, closed; 0 B; NOTES, w/h4v.cpp, w/hm3.cpp, fa.py in build/class-work/Scout957/)
- Damage_Train_Bridge 0x5539B0 76.60 uniform (w/h4v.cpp: pa plus a file-static `Zone_Update(map, cell)` helper in all six per-case tails; NS Clear now out of line, but the two NS operator+ calls go out of line too). The helper in 2-3 of the six tails gives 87.44 shape 100 with the exact call sequence (not deliverable: mixed tails, and Zone_Update has no evidence). TibSun's own tail forms get the inline decisions right but not the arm registers. Damage_High_Bridge 0x559000 stays at 56.15 (the EW/NS group tails differ only by the &MapCoords reload register, eax vs ecx). OWNER DECISION: both parked after two lanes.

## Scout955 (2026-11-07, closed; 0 B; TechnoClass Fire_At 0x6CA890 89.02 -> 99.14 natural; NOTES, keep/F_9914_natural.cpp, lab/ in build/class-work/Scout955/)
- `Point2D delta = Point2D(target.X, target.Y) - Point2D(fire.X, fire.Y)` squares the first difference first; plus a named-local count window (+6..+19 over Scout952's base, period 32; inline parameters do not count): six code-neutral named locals for real values (projectile, tarcom, anim_count, two building, warhead). Set_Pitch `unknown_sqrt_4ba410((X*X + Y*Y) + Z*Z)` (parentheses decide the order), the IsFoot ternary for Team, `int dy = ...; int zadjust = dy / -4;`. OWNER DECISION: named locals holding real values are natural (not dummies); flagged: tarcom, the parentheses. Left (11 lines): 0x11e1 ZAdjust registers (flips with the sound statement), 0x170a Add operands (RA2_RADAR_ADD_THREADED fixes it but breaks four population rows).

## Scout958 (2026-11-07, closed; 0 B; Tactical::Render 0x6A45A0 41.62 -> 56.45 shape 94.74; NOTES, w/keep/render_b3_5645.cpp, ov/, pre1.h in build/class-work/Scout958/)
- No ra2-decomp Render; TibSun Render is the shape source. Findings: the techno loop tests `Is_Foot()` (bit 2; needs RA2_CELL_GOODIE_CHECK), a three-way strip-rect if/else-if/else (tail-merged; frame 0xF8), a single "moved" test chain in the render decision, `(yoffset < 0) ? -yoffset : 0`, `if (drawpass == 1) return;`. Left: register allocation (surface/i/planning), head fullredraw immediates, frame slots, timers.
- CORRECTION to Scout917: 0x6AC420 is a Tactical member (`mov ecx, ebp; call`, thiscall), not the free `void __fastcall Unknown_006AC420()` that tactical.hpp declares for Print_CRCs's declaration counter. OWNER DECISION: fix the declaration to the member form in a rename round once it passes fragile_probe and keeps Print_CRCs exact.

## Scout959 (2026-11-07, closed; 0 B; SuperClass::Place 0x69D850 79.05 -> 98.19 lscore, shape 100, frame 0x148; NOTES, w/keep/place_u1_9819.cpp, pre_u1.h, run.sh in build/class-work/Scout959/)
- RA2_COORD_TPOINT3D with case 3 `unknown_place_anim_69cb30(coord + CoordStruct(0, 0, 5))` fixes the frame; nuke velocity is -100.0 (0x7A5FC8; diff_candidate masked it); case 0 `BulletTypeClass *btype`; case 6 tail without `return;` cross-jumps into case 5; case 4 `delta + Map[cell].Center_Coord()` and the member directly; unit-local comip operator= specializations calling _AddRef 0x69ED20/0x453EA0 (codex2 0x449290 precedent). Left: case-4 piggyback block 0x605-0x677 with eax/ecx swapped. Flag to rule at landing: `bool const &is_foot` (an address-taken reference local reproducing a visible store; 76.51 without).

## Scout961 (2026-11-07, closed; R r1 Tactical 0x6AC420 member declaration queued, 0 B; NOTES, w/keep/render_c1_6469.cpp, ov/ in build/class-work/Scout961/)
- tactical.hpp: Scout917's free `void __fastcall Unknown_006AC420();` replaced by the member `void Draw_Radial_Indicators();` (TibSun name; Render calls it thiscall; the body walks CurrentObject like TibSun's Draw_Radial_Indicators). One declaration for one; Print_CRCs and all 84 including populations exact.
- Tactical::Render 0x6A45A0 56.45 -> 64.69 (frame 0xF8, separate per-loop count locals, `HouseClass *house = Houses[i];` flagged). The original's render decision is exactly TibSun's chain with the shared tail emitted once; TibSun text scores 63.75 because our DirtyAreas count load stays below the d7c branch. Left: head fullredraw immediates, strips 0x48A-0x67A, supers and houses loop registers.

## Scout960 (2026-11-07, closed; 0 B; Fire_At 0x6CA890 still 99.14 / 11 lines; NOTES, sw.sh, lz.sh, keep/lab_q1.cpp in build/class-work/Scout960/)
- 0x170a Add operands follow a function-wide count of struct temporaries/inline expansions (K copies of a Point2D difference anywhere give the original order at many K), not the Add body (the threaded Add breaks four accepted rows; the current Add body is the original's). 0x11e1 ZAdjust registers are local to the sound block: VC6 carries a register-choice state through calls; the original has hidden allocation history (a merged-away temp) in the sound/anim region; about 40 natural forms flat. Parked after four lanes at 99.14.

## Scout963 (2026-11-07, closed; 0 B; Tactical::Render 0x6A45A0 still 64.69; NOTES, mc.sh mini-TU, fm.sh, w/keep/ in build/class-work/Scout963/)
- Mechanism: VC6 hoists the DirtyAreas count load above the d7c `jne` only when the shared tail C is one block reached by a path with the count loaded; identical copies of C merge late, after register allocation (the original's `je END; jmp C`). The original needs TibSun's unsimplified false arm AND the count loaded on the d7c-true path; no TibSun form gives both. Scout958's restructured condition stays, flagged. The house local decides the foreground allocation (54.64 without). OWNER DECISION: Render parked after three lanes.

## Scout962 (2026-11-07, closed; r1 SuperClass::Place 0x69D850 4,388 B queued; NOTES, w/fin.cpp in build/class-work/Scout962/)
- Exact: case 4 `piggyback.Checked()->Begin_Piggyback(foot->Locomotor)` (comip checked operator->; TibSun/ra2-decomp reinf shape) fixes the piggyback block; ra2-decomp's ObjectClass::Is_Foot (`if (this == 0) return false; unsigned char flag = AbstractFlags.IsFoot; return flag != 0;`) under RA2_OBJECT_IS_FOOT replaces the flagged `bool const &is_foot`; `int count = Rules->XParaDropNum[i];` in the paradrop loops sets the operand tie. OWNER DECISION: accepted (natural locals holding real values; twin/TibSun shapes attributed).

## Scout964 (2026-11-07, closed; 0 B; NOTES, s.py, gp.py, tie.py, w/keep/ in build/class-work/Scout964/)
- Damage_Low_Bridge family: Spring 0x55EA50 is out of line in the original because of the auto-inline SIZE cap (not budget): the original's body is about 67-72 IL larger. w/keep/sEW_walkdirect_vE3.cpp (both walks and the start line as `tmp + AdjacentCell[f]`, end line Adjacent_Cell) is byte-exact for Spring AND over the cap, giving Damage 98.77 naturally (mixed styles, as accepted 0x557090 does; flag). Left: the +0x16F tie (original evaluates the rect2 side of Union first); only frame-slot sharing (rect2.Width's spill slot with Cell temporaries) has moved it. TibSun's Spring text is also byte-exact (under the cap).

## Scout965 (2026-11-07, closed; 0 B; Find_Path_Regular 0x427370 78.18 -> 78.55; NOTES, keep/a0.cpp, h1/shared, hm/shared in build/class-work/Scout965/)
- Path457 overlay rebased (cell-height split, guarded MAP_VIEW_DECLARE_CELLS); ra2-decomp priority.h queue form (operator< with (double) casts, Count() in Regular_Heapify) gave the gain. The residue is one face-loop register decision (original neighbor_cell in ebx, a separate node_index*4 copy in ebp, neighbor_id in ecx then slot 0x30). Byte shapes found (tunnel index through neighbor_id, `Cell &from_cell = working_from[0]->MapCoords`, a `short &` Fine_Subzone inline) move it the wrong way (73-75). Not count-driven. Parked.

## Scout967 (2026-11-07, closed; 0 B; NOTES, x/flagscan.txt, ed/ (Scout865 overlay rebased) in build/class-work/Scout967/)
- Twin flag accessors (Is_Techno/Is_Foot) and comip Checked() forms are code-identical to the flagged forms they replace (Per_Cell_Process `navigation->Is_Techno()` is a natural replacement for n0's uninitialised bool; Explosion_Damage Is_Protected twin Is_Techno replaces Scout865's `bool const &`) but move no parked row. Survey: only 8 unaccepted rows have the flag byte store (0x4386F0, 0x47E2C0, 0x49B0F0, 0x500AA0, 0x6A45A0, 0x6C5570, 0x6CA890, 0x6F7360) and only known plateau rows have comip E_POINTER checks; lever spent.
- Note for landing RA2_OBJECT_IS_FOOT in the Techno population: the member hides TechnoClass::AI 0x6C74C0's file-static Is_Foot; AI with the helper removed and `Is_Foot()` at both sites is exact (w/ai1.cpp).

## Scout966 (2026-11-07, closed; 0 B; IsoTile Draw_Tile 0x52C230 41.40 -> 49.64 plain / 87.77 register-blind; NOTES, keep/draw_tile_zr4_4964.cpp, isometric_tile_type.hpp in build/class-work/Scout966/)
- TibSun isotype.cpp text: always.h `max` template (the macro let VC6 hoist part of the run sum), declarations after the record null return, TibSun z-data if/else layout, `IsoDrawData.SrcPixel = (int)(record + 1); image = ...` (TibSun drawer statement with a renamed local, flag). Left: extra-image loops' register permutation (about 270 instructions; target spills row counters to dead parameter slots), main-loop scratch swaps, walk tail, ClipLeft immediate. Landing needs the caller 0x4754B0 rename and a guarded header for the local types. Parked.

## Scout970 (2026-11-07, closed; 0 B; Mech Movement_AI 0x5919A0 88.22 natural; NOTES, keep/mech_r1_8822_natural.cpp, fmap.sh, tab.py in build/class-work/Scout970/)
- goto and empty blocks removed (blocked branch as an if/else whose 5/4 path falls to the function-end `LinkedTo->unknown_57a = false;`); TibSun Adjacent_Tube for `what`. OWNER DECISION: a bare `{ }` block scope that holds real declarations (old_cell/new_coord/new_cell) is natural C++ block scoping, accepted, flagged. Frame map: the 0x40 hole is the double angle's alignment; the 12-byte C group joins whichever slot holds angle in every form (unexplained); the seven 57a tails are allocated once in the original (same register everywhere) vs per copy in ours. Next: a lab to settle slot creation vs address order.

## Scout969 (2026-11-07, closed; 0 B; Explosion_Damage 0x47E2C0 97.92; NOTES, fa.py (/FAs frame map with ref counts), sim2.py, w/b0.cpp in build/class-work/Scout969/)
- Frame layout is sorted by slot density (total references / size), denser at lower addresses; the miss is an exact 14-14 tie between the {m, j, rocker} slot and the {rings, damage, two Fetch_CellID temps, fild spill} slot; the sort is unstable so ties follow slot creation order (qsort simulations reproduce 23/25 and 21/25, creation-order model still wrong). b0 already has Recalc_Attributes (no unresolved @ref; use b0, not Scout767 ed7). About 40 natural forms flat. Passed to the Scout972 frame-slot lab.

## Scout968 (2026-11-07, closed; 0 B; Damage_Low_Bridge family parked at 98.77; NOTES, fa.py (remote /FAs) in build/class-work/Scout968/)
- The four family rows share the same rect2-first compare at +0x16F (one fix would cover all four; each calls its own Spring out of line: 0x55EA50, 0x55E930, 0x55FB90, 0x55FA60; only the EW Spring has a natural out-of-line form). Frame slot sharing matches the original exactly, so it is not the lever; compare source order does not matter (operand weights decide). In a small test the tie behaves like a hidden counter of Map[] lookups and piece calls, but the full function is in the spilled regime. Parked after two zero-byte lanes.

## Scout971 (2026-11-07, closed; 0 B; netshare; NOTES, c/, dx/, t/probe.py in build/class-work/Scout971/)
- 0x5CB8D0 and 0x5CA6C0 were already landed (brief stale); 0x5CBF20 is codex1's (R1293). Upload_Map_Preview 0x5C7EF0 76.90 (c/u1.cpp): a one-use weight tie (original gives ebx to 0x1C7, ours to the zero constant; deleting any one zero use fixes it); the NAT/IP block placement differs; landing needs the member-vs-free rename. Lobby_Dialog_Proc 0x5C69E0 65.90 lscore: budget probe says the mode-list vector fill sits under an inline helper (depth 2+) in the original. Netshare parked (two zero-byte lanes).

## Scout974 (2026-11-07, closed; 0 B; UnitClass Draw_Voxel 0x6FF690 85.13 -> 86.76; NOTES, best_8676.cpp, c4inc/ in build/class-work/Scout974/)
- ra2-decomp 0x73B470 helpers `Is_Cached(cache, key)` and `Is_Barrel_Ahead(FacingClass const &)` (twin-shaped) fix the first cache lookup; the twin's `goto plain` shadow-key form (flag). Left: the second (barrel) cache lookup calls Is_Present 0x70A350 out of line in the original (both lookups flip together in every probe), radian register picks, the translation-vector copy order, and `shadow_drawpoint += Shadow_Point()` (needs RA2_LOCOMOTION_COM_VALUE_TYPES, which does not compile against the held locomotion.hpp). Delivery needs codex4's RA2_MATRIX3D_COPY_ASSIGN matrix3d.hpp change. Parked.

## Scout973 (2026-11-07, closed; 0 B; Read_Text_File 0x6F9790 82.14 natural (was 82.59 with steering); NOTES, keep/n1_8214.cpp, keep/diag.cpp in build/class-work/Scout973/)
- Budget blocker solved naturally: Convert_String walks its own parameters and the letter-run loop is `char c; while ((c = *next++) != 0)`; Collapse_White_Space and the in-loop Reverse inline, the final Reverse stays out (robust to +12 stores). The `duplicate` placeholder is gone. Left: registers inside the inlined Convert_String (original out=edi, escape=ebp, in=esi; run=ecx with a separate start copy); triggers found only change code (two extra constant stores, `(unsigned char)*in`, a rotated Reverse loop). No twin.

## Scout972 (2026-11-07, closed; 0 B; frame-slot lab; MODEL.md, lab/, lab.py, kr.py, xsim.py in build/class-work/Scout972/)
- Tested frame-slot model recorded in docs/VC6_MATCHING_NOTES.md. Team 0x6BDAA0's predicted fix (a block scope for `point`) scores 100 but the row was already exact on HEAD (codex3 r298). Explosion_Damage 0x47E2C0: every strict density inequality reproduced; all 12 mismatches are density ties, but the reconstructed pass-1 input order is wrong (member sizes in mixed slots); next: re-run xsim.py with real member sizes. 0x569320: `search` needs 4+ refs or an earlier last reference.

## Scout975 (2026-11-07, closed; 0 B; NOTES, w/ot3.cpp in build/class-work/Scout975/)
- Barrel_Pitch 0x43B7E0 was already landed (Scout852 r1, 53c5566d3; brief stale). IonBlast One_Time 0x521A90 93.29 (ot3 shape 99.36): one scratch-register rotation in the write block and end copy; about 45 natural variants flat; not count-driven; no twin. Untried: inline forms of the BSurface/XSurface ctor and Point2D(int,int) (shared headers). Parked.

## Scout976 (2026-11-07, closed; 0 B; Building Mission_Attack 0x446920 81.94 -> 85.32; NOTES, w/b5.cpp, w/b6.cpp in build/class-work/Scout976/)
- FP-spill residue fixed with `TPoint3D<float> difference(...); int dist = (int)difference.Length();` under RA2_POINT3D_TIBSUN (frame 0x58 matches); TibSun `Current() - dir` facing tests; b6 (84.79) has the TibSun prism-loop `continue` form fixing the loop. Left: turret block rot register, a 4-byte slot pair (SAM temp vs bestdist; use the Scout972 frame model), loop count guard, two inline 0x44B870 sites. Flags: file-local Direction helpers (Can_Fire precedent), As_Aircraft helper for TibSun's dynamic_cast.

## Scout977 (2026-11-07, closed; 0 B; NOTES, bf.c, same.sh, lab.sh in build/class-work/Scout977/)
- Explosion_Damage 0x47E2C0: slot -64 is headed by `double force` (8 B); best-fit model treats the fild spill as a joining codegen temp; ours needs two inversions from R1 (hit before isbridge/ion, cptr before m), the target only cptr/m, which fits a layout-time reference later removed (e.g. by cross-jumping). TibSun bridge retry do/while form is code-identical. Egos 0x4B37C0: 256-byte frame (density mode); the miss is which slot $T6422 joins in pass 1: three 2-ref webs with the same last-reference group need the reverse processing order, which R1's keys cannot separate. Next: a lab to find R1's further tie-break.

## Scout978 (2026-11-07, closed; 0 B; Draw_Tile 0x52C230 still 49.64 / 87.77; NOTES, fm.py, lab/dc.cpp-dd.cpp, keep/probe_k6.cpp in build/class-work/Scout978/)
- Every frame-slot difference follows from two register-allocation differences (extra-region callee-saved registers: target record in ebx and surface in ebp; main wrapped depth loop: target spills `run`, keeps AlphaPtr in edx). Next: a clamp form that forwards ClipTop and reloads ClipLeft (probe k6 gains light/span/set/extra but loses clamp/bufs/main), the extra prologue's record/surface registers, the main loop's AlphaPtr.

## Scout980 (2026-11-07, closed; 0 B; MODEL2.md, eg/run.sh, slot.py, same.py in build/class-work/Scout980/)
- Egos 0x4B37C0 99.54: a register-allocator question (T3), not a frame tie-break. Deleting the Copy_From block ranks frame last; then `int step;` without an initialiser (W1), pixels declared before step (V3) or step inside the if (W6) gives the target reload order. Needed: a code-identical form in frame's live range that ranks it last (none found). Explosion_Damage: T1 explains the shared cptr-before-m order; the extra hit inversion has no duplicated tail to merge.

## Scout982 (2026-11-07, closed; 0 B; T1 merged-tail sweep; NOTES, w/ch2.cpp, w/lz2.cpp, w/p2.cpp, w/c4.cpp in build/class-work/Scout982/)
- Do_Chrono_Reinforcements 0x63A880 83.71 -> 88.45 (`tries++` at the end of both is_unit arms; the target really has two advance copies; registers fixed, the zero web in eax left). Laser 0x6C9DF0 78.05 -> 87.50 (`depth = 0;` in each arm; the target has one top init plus about one hidden depth reference). Per_Cell_Process 0x500AA0 86.18: the lever is one more 0 or this-member use in the engineer block (not a building ref); a repeated join tail ending in return is never cross-jumped. Net2Set, Upload_Map_Preview, Bounce unchanged.

## Scout984 (2026-11-07, closed; 0 B; one-attempt pass 0x600000-0x77E000; NOTES, w/, ov*/ in build/class-work/Scout984/)
- 29 drafted rows not worked today; none has ra2-decomp text. Draw_Laser 0x722CB0 52.67 -> 57.04 (real `(Point2D const &, Rect const &)` signature; needs a rename and the slot 67 caller cast). RadBeam Update_All 0x6354E0 79.45 shape 100 (five register ties). Get_Z_Adjust 0x6CFEA0 81.20, PCX Write 0x68C040 84.24, Draw_Sonic 0x7225B0 40.47, Create_Preview 0x61D660 62.63 (frame over 128 B) unchanged. OnPublicGameOptions 0x761890 has an untried route: a population without Unknown_0074DA60's body (wonline rows are already split), taking over the atexit thunk 0x765980.

## Scout985 (2026-11-07, closed; 0 B; UnitClass::Assign_Destination 0x7053F0 70.42 (codex1 r1287) -> 74.91 shape 99.71; NOTES, best-draft.cpp, t1.cpp, sc.sh, pre.h in build/class-work/Scout985/)
- Bound confirmed twice (pass 8 sweep and codex1's 5,664-byte extent). Found: an inline bool loop over Type->Dock (file-local helper), the held locomotor released inline (comip _Release specialization), teleporter AddRefs out of line (Place's operator= specializations); flags: casts at the tunnel AddRef sites, `(contact == 0 || drive == true)` form. Left: frame 0x78 vs 0x80 (teleporter clsid live across the tunnel code; t1 gives 0x84), a redundant `test ecx,ecx` in the head, the needsswap/useplan constant. The parameter is really `bool immediate` (the draft aliases `int`): a rename across six headers (incl. TechnoClass 0x6D48E0), H -> _N, can land on its own first.

## Scout983 (2026-11-07, closed; r1 MapClass 0x5653C0 581 B queued; NOTES, w/, h1-h4 in build/class-work/Scout983/)
- 0x5653C0 (TibSun Find_Bridge_Span_End_Cell) 73.28 -> exact: sibling 0x565610's `while (true)` loop form, TibSun declaration order, one `result == none || bdist < fdist` test (the second site gave bresult a ref and moved it into the dead `cell` argument slot, R1/R2), direct `->MapCoords` reads; RA2_POINT_LENGTH in the first row. One-attempt misses: Update_Cell_Subzones 0x566340 64.37, Zone_Span 0x54F250 33.5, AlphaShape Draw_All 0x41F5E0 34.72, Closest_Edge_Cell 0x5689D0 60.00, Reduce_Tiberium 0x475DB0 76.24, Beacon Place 0x42E370 87.04, 0x558660 76.61.

## Scout986 (2026-11-07, closed; 0 B; OnPublicGameOptions 0x761890 83.91 -> 96.40 (shape 100); NOTES, w/a2.cpp, ov/ in build/class-work/Scout986/)
- The original inlines Unknown_0073c370 -> 0073c340 -> 0073c3c0; file-local inline copies of those accepted bodies (the 0x761C50 precedent for Unknown_0074DA60; flagged); `preview_timer = 0;` via a BasicTimerClass Value()/operator long() under RA2_BASIC_TIMER_VALUE. Needs its own population with the atexit thunk 0x765980 taken over from population-3817 (joined into 4319 it drops to 66.78). Only difference: which epilogue the early `return S_OK` jumps reach (the original's after the request block, 0x36A). RadBeam Update_All 0x6354E0 79.45 unchanged (register ties not count-driven), parked.

## Scout987 (2026-11-07, closed; R r1 slot 260 Assign_Destination(AbstractClass *, bool) rename queued, 0 B; Assign_Destination 0x7053F0 75.52; NOTES, k1.cpp, best-draft.cpp, vr.sh, fmap2.py in build/class-work/Scout987/)
- Rename across Techno/Foot/Aircraft/Building/Infantry/Unit (TibSun name and signature, H -> _N; two unanchored mangling rules needed). Body: `bool immediate` removes the alias; TibSun target.h `Is_Target_Cell` file-local inline gives the head's `test ecx,ecx`; function-scope `GUID tclsid;` (provisional) gives the separate tc slot (frame 0x84 vs 0x80). One 4-byte slot too many below 0x2C: the harvester-dock condition `if (target != 0 && target->Kind_Of() == 6 && Contact(0) != target)` (placed after the power-on loop and jumped back into) stops three subterranean groups from sharing slots; not reproduced in a lab.

## Scout988 (2026-11-07, closed; 0 B; one-attempt pass; NOTES, pool.py, w/ in build/class-work/Scout988/)
- Pick_Random_Tile_Variant 0x55D640 75.88 -> 82.49 (w/q1.cpp, overlay h1: map_isotile ArrayIndex +0x264; not-clear tested first in the last arms). Sidebar slot 54 0x67E210 99.04: only its else-arm site has the (62c - term) - abcd64 tree; ternaries give the tree but wrong registers. Wait_For_Players 0x65C520 90.40 shape 100 (drop-loop register permutation). Reset_Subzone 0x563D80 76.89 and Place_Veins 0x47AD00 78.39 unchanged.

## Scout989 (2026-11-07, closed; r1 OnPublicGameOptions 0x761890 946 B queued (new population with the 0x765980 atexit thunk); NOTES, lab/ in build/class-work/Scout989/)
- Exact: preview else-arm without a return, then `if (request) { ...; return S_OK; } return S_OK;` (TibSun Handle_Public_Game_Options ends the request block with `return(S_OK)`). OWNER DECISION: accepted with flags (file-local inline copies of accepted 0x73C3C0/0x73C340/0x73C370 per the 0x761C50 precedent; the request block's own return; the inherited `goto checked`).

## Scout991 (2026-11-07, closed; 0 B; NOTES, w/, ovz/ in build/class-work/Scout991/)
- RadBeam 0x636130 (429 B) 71.90 on HEAD -> 95.83 (`StepDelta * step` under RA2_COORD_TIMES; needs crt_memory.hpp and the deg-to-rad extern in rad_beam.hpp); sibling 0x635C30 96.92. Both miss only the colour tail (the original loads Red before the a8 fmul/fdiv/fst, Green/Blue after); one fix would close both (885 B). Zone_Reset 0x54EBD0 84.41 needs Scout641's clamp form of 0x54FAB0, which costs Collapse_Cliff 0x562F50. Populate_Dialog 0x739B70 85.55, UnVQ1_4x2_Table 0x70C0A0 75.95 unchanged.

## Scout990 (2026-11-07, closed; 0 B; Assign_Destination 0x7053F0 75.52 -> 76.96 shape 99.77; NOTES, best-draft.cpp, lab/m4-m5.cpp, vr.sh in build/class-work/Scout990/)
- Cause of the slot refusal found (lab-reproduced): `target = Plan_Route_00707f60(target);` inside the block declaring `Cell from`/`to` keeps them live until target's last dereference (R4 refinement). Natural fix (TibSun-shaped, flagged): `useplan = true` inside the block, `if (useplan) { target = Plan_Route(...); surface = true; }` after it. With block-scoped `tclsid` the frame is 0x70 (< 112 enables arg reuse) vs the original's 0x80; tclsid must live slightly past the tele block (likely the same aliasing rule). needsswap/useplan threading (about 10 instructions) open. Lane scratch (E*/X*/V*/cA-cD/b1-b3/S2/S3/N1a/N2a/a1/G1 drafts, cut.py, labout/) left for manual deletion (the safety check refused the removal).

## Scout992 (2026-11-07, closed; r1 Pick_Random_Tile_Variant 0x55D640 848 B queued; NOTES, keep/ in build/class-work/Scout992/)
- Exact from the jump-threading rule (predicted, first compile): the last arm ends with a `place` flag whose threaded `if (place)` test lays the Set/region run after the main return (TibSun's `continue` stays at 82.49; the layout is the evidence; flagged). Headers: map_isotile.hpp `int ArrayIndex` at +0x264 (TibSun HeapID), map_cell.hpp `unknown_47b7c0` declaration. OWNER DECISION: accepted. Upload_Map_Preview 0x5C7EF0 76.90 -> 88.77 (keep/upload_k7_8877.cpp; `direct &&` in the player-loop condition). Get_Z_Adjust 0x6CFEA0 81.20 is not a threading case. Stale: 0x516F00, 0x55CEF0, 0x629220, 0x466A50, 0x467330 are already accepted.

## OWNER RULINGS SITTING (2026-11-07 ~19:00Z, per the endgame process)
Most "pending" mentions in this file are pending inline sites (measurements), not rulings. The real open rulings and their decisions:
- RulesClass::Process 0x6433A0 returns void (rename pending, line ~24): APPROVED as a rename round when the row is next worked.
- AI_Build_Wall (unknown_func_4f2350, Scout680) and Update_Present_Super_Weapons (unknown_func_4f4b20): APPROVED renames (TibSun names), land with the next House round.
- Init_Drawer rename (LightConvertClass *, line ~730): APPROVED (evidenced type).
- Barrel 0x43B7E0 file-local XY helper: moot (landed by Scout852 with the helper flagged).
- Main_Game 0x481BF0 (YR twin with an `__asm` block storing esp/ebp/return label): HELD for the evidenced-assembly ledger (AGENTS.md: no original inline assembly in C candidates; such bodies go to the separate ledger category, which is a user-level project).
- Scenario NoInit ctor 0x65B780 (Scout906 empty ctor): HELD (stands).
- Get_Row_Text helper (ListBox, Scout941): REJECTED (stands). Spring_Light/Is_Light_Target (Scout933): REJECTED, superseded by Scout942.
- Set_Map_Dimensions Map unit header swap (Scout936): HELD as a layout-completion task (Map is a candidate for the standing layout slot).
- UICmnds 0x6F7020 declaration question (Scout991): DEFERRED to the next lane that works it with the true 353 B body.
New rulings are recorded at their rows as before.

## Scout993 (2026-11-07, closed; 0 B; RadBeam 0x636130 95.83 / 0x635C30 96.92 parked; NOTES, scan.py, w/ in build/class-work/Scout993/)
- Two separate causes: (1) a channel read through the inlined `RGBClass const &from` cannot move above the `fst [esi+0xa8]`; a direct this-based `Color.Red` can (aliasing); (2) the `xor` zero-extends interleaved into the abs sequence are a back-end scheduling effect after a call-fed abs; a non-intrinsic abs gives the interleave but not cdq. Only 0x636255 in the binary has a xor inside a call-fed abs. Parked.

## Scout994 (2026-11-07, closed; 0 B; Assign_Destination 0x7053F0 76.96 -> 85.14 / loose 99.11, frame 0x80 and all slots matching; NOTES, best-draft.cpp, tibsun-bridge.cpp, lab/m6-m8 in build/class-work/Scout994/)
- The frame comes from the tunnel doswap condition written as a declaration `bool canburrow = ... && ...; if (canburrow)`: temps of an `&&` chain share one slot inside an if condition but interfere in a declaration (identical code). Member-pointer stores do not extend an escaped local's life (refines R4). Only the needsswap/useplan region is left (10 lines): splitting the bridge block reproduces the needsswap reload (not TibSun nesting, flag); useplan in al with a spill slot not reproduced. OWNER DECISION: `canburrow` (a named condition) and the bridge split are acceptable, flagged.

## Scout995 (2026-11-07, closed; 0 B; Upload_Map_Preview 0x5C7EF0 natural 87.21 with exact block layout; lab 99.46/99.73; NOTES, keep/ in build/class-work/Scout995/)
- Layout solved (firewall if/else with the loop in the else; rotated `for (i = 1; i < Count(); i++)`; NAT/IP else-if prints then `if (!direct) break;`; `if (!direct) { Z3; return; }`): flag threading, rotation and ebp=-1 now match. Left: Scout971's ebx tie (original holds 0x1C7 in ebx 0x1c8-0x37b, zero web from 0x3df; ours holds zero throughout). The original has about one plain-weight zero reference fewer (or one 0x1C7 more) at allocation time; threaded duplicates never count. About 90 natural variants flat (NOTES).
- OWNER DECISION: parked under the yield redirect (no retry without a new mechanism). Resume ideas recorded: a post-allocation-merged 0x1C7 duplicate (Scout797), a TU-local CDTimer Value() copy lab (Scout709), a two-use position scan (Scout796). The member-to-free rename (map_preview.hpp:19; callers 0x5C08A0, 0x761C50, 0x57A0D0) lands only with an exact body.

## Scout999 (2026-11-07, closed; status.py ledger split landed 80e55dcf2; passes 0 B; NOTES, j.py, w/ in build/class-work/Scout999/)
- VoxelAnim ctor 0x70C800 89.25 unchanged: original tests IsAllocated/IsMeteor via `mov cl/al,[m]; test` while ebx=0 is live, so it is not zero-register reach; reading via `type` 88.98/88.71; option variants 0-2 no better.
- Wait_For_Players 0x65C520 90.40 (shape 100) unchanged: score joined (anchor 0x65C480, needs shared/session_state.hpp; alone 84.65 as vector accessors go out of line); only the drop loop's registers differ (original i=esi, entry=edi, name=ebp). Increment/declaration order, hoisted counters, named locals flat; inline name calls 85.4-85.6.
- Not ruled as handwritten (left in scope): 0x474260, 0x487080, 0x535530 (Scout805: plain C).

## Scout997 (2026-11-07, closed; r1 UnitClass::Assign_Destination 0x7053F0 5,651 B + 13 NOP LANDED 2cebbb01c; NOTES, exact.cpp, lab/ in build/class-work/Scout997/)
- Closed from 85.14: one `if ((isbridge || isunderbridgeto) && !needsswap) useplan = true;` (equivalent to TibSun's nesting since needsswap implies isbridge) keeps useplan in al with the memory home read at the join; the head passenger message is `if (target && ... )` (dd.sh masks jump targets, so the null-target path hid there); `if (useplan) {...} else if (immediate) {...}` fixes the edi reload. Ctor 0x6FA400 rewritten as an explicit `UnknownComPtr` construction because the new row's comip copy-assignment specialization is TU-wide.

## Scout998 (2026-11-07, closed; CellClass layout H patch, 0 B; NOTES, w/, h2/ in build/class-work/Scout998/)
- cell_class.hpp now documents the full 0x148 layout with TibSun/YR names (YR-identical to +0x144; +0x144 RA2-only, not copied by the implicit operator=). Bit names under `RA2_CELL_FLAG_NAMES` only: any extra union member moves AI_Build_Defense 0x4F1190 to 99.89.
- No Cell row is missing an offset; re-scores: Place_Veins 0x47AD00 78.39, Is_Clear_To_Build 0x4718B0 69.21 (calls all match; 3 duplicated `xor al,al` epilogues), Place_Tiberium 0x47C3A0 98.92, Reduce_Tiberium 0x475DB0 76.76.
- OWNER DECISION: the remaining layout task is the Map unit's swap from map_cell.hpp to CellClass (Set_Map_Dimensions 0x5484E0 94.54, held). It is a project, not a header edit: ~12 stand-in manglings to keep, Display shroud rows 0x499BB0/0x499FC0/0x49A0F0/0x49A370/0x49CDB0 compare +0x120/+0x121 as unsigned (char in TibSun/YR). Next layout slot goes to it only with that scope.

## codex2 r2875 (2026-11-07, Sidebar batch, 0 B; drafts in C:/ra2/w/codex2/build/class-work/codex2/d/r2875 README)
- 0x67C530 72.12 (was 51.87), 0x67CA50 59.51, 0x67DC90 62.90 (was 57.77), 0x6819A0 94.60 unchanged, 0x6802D0 (Recalc) 30.30 refused (0x6809F0 control 97/98; old 25.62 stands). A natural visible-count member helps Add, but Scout624's two free inline sites still have no evidenced source form. All five now have 2+ attempts.

## Scout1001 (2026-11-07, closed; r1 MapClass::Destroy_High_Bridge_Span 0x558660 1,381 B; NOTES, keep/, ps.sh/pj.py in build/class-work/Scout1001/)
- 0x558660 exact on first compile from the accepted sibling Destroy_Train_Bridge_Span 0x553000 with only the high-bridge swaps (76.61 before). New row shifts the unit's `_$E` counters (0x55B520/0x55CBC0/0x567CC0 renumbered in-plan).
- 0x5E8720 48.71: inventory extent wrong (body 1,136 B, ret 8 at +0x46D; plan needs body_bytes 1136 + bound_evidence); original expands Get_Pointer in the 5e12a0 inline and calls Key_Hash 0x602020. 0x6F7360 50.20: only 0x6F6790 is inlined by us and called by the original; needs an R spec moving 0x6F7610 into population-4189 first. 0x5FE9B0 22.54 (shape 93.66): original reads the red mask twice. 0x622290 Make_Closest 38.35 (/Ob1 67.20): /Ob1-like inlining inside an /Ob2 unit, mechanism unknown. 0x760853 is not a row (interior of CChatEventSink::OnChannelJoin, Scout746).
- OWNER DECISION: sibling twins inside RA2 itself (an accepted function with the same algorithm) are a source of evidence like TibSun/YR; pass briefs should check for one.

## Scout1000 (2026-11-07, closed; 0 B; NOTES, w/, ov_h1/ov2/ov3 in build/class-work/Scout1000/)
- MapClass::Zone_Span 0x54F250 34.72 -> 99.59 (shape 100; w/zs_9959.cpp, overlay ov_h1, PRE pre_zs.h): declaration order fbegin, fbegin2, fend, fend2; `skip = end - data - 1;` before `begin++`; one `adjacent_zone` local for both reads; begin/end pointers declared before passability; one named `HashObject<K,V> pair(packed, packed)` in the guarded TibSun Add_Object. Only the 4th inlined Add_Object site's add orientation is left. `#define VECTOR_ADD_NAMED_LENGTH` in first row 0x42AD30 gives 100.00 but breaks 0x565EB0, 0x566F90, 0x567710 (239/242).
- Smoke system AI 0x60BB70 37.95 (inline budget: Add 0x60D050 out of line at two Spawn_Held_Particle sites); AlphaShapeClass::Draw_All 0x41F5E0 34.72 (frame 0x74 vs 0x70; FrameCount re-read); 0x6282D0 needs the RA2Whom POD-union ruling; 0x4ECA50 and 0x5E8130 not attempted.
- OWNER DECISION: Zone_Span under VECTOR_ADD_NAMED_LENGTH is allowed if the three affected rows are re-made exact with natural source under the macro (same rule as any accepted-source replacement). Queued for the Map unit after Scout1002's CellClass swap lands, so the two do not collide in population-4323/the Map unit.

## Scout1002 (2026-11-07, closed; r1 f79b01d95 + r2 96245f7ed, 0 B; NOTES, w3/, h2/, ob.sh/objdiff.py in build/class-work/Scout1002/)
- Map units now on the real CellClass (map_cell.hpp includes cell_class.hpp under RA2_CELL_MAP_VIEW; 15 stand-in manglings kept; Cell_Tube 0x47A130 keeps the old text under #else because ghidra_types.hpp clashes). r2: RA2_CELL_FULL_ASSIGN (Map unit first row only) gives the Westwood form; +0x144 is an unnamed `unsigned :32` (no named member both pads to 0x148 under /Zp4 and stays out of operator=); 38 Map rows use bit names.
- Set_Map_Dimensions 0x5484E0 92.02 in the swapped unit (one-row best 94.54; w3/smd0.cpp; needs h2/shared map_techno.hpp/main_loop.hpp additions): we inline both tube-cell `+= offset` (original calls 0x56AA20); the original calls TPoint3D ctor 0x41B630 twice (RA2_COORD_TPOINT3D fixes it but changes 8 Map rows); Scout930 register ties; inserting it shifts _$S/_$E by 2. Fast check: per-section object diff with relocations by symbol (ob.sh/objdiff.py) before check_plans.

## Scout1004 (2026-11-07, closed; 0 B; NOTES, keep/, ovl*/ in build/class-work/Scout1004/)
- Extract_Compressed_Events 0x6282D0 56.53 (register priority; RA2Whom not needed: HEAD has xTargetClass / Data.MegaMissionF.Whom from codex1 r969, overlay adds only Variable). 0x5E8130 31.24 -> 49.20 (keep/e8130_ke.cpp; inline budget: original calls Get_Pointer inside inlined 0x5E06C0 and inlines 0x5E1820). Draw_Laser 0x722CB0 57.04 -> 59.41 (depth as three statements from sibling IonBlastClass::Draw_It 0x521CE0 reproduces `sub bp; sub ebp,esi; sub ebp,2`). Draw_Sonic 0x7225B0 39.15 (frame 0x34 vs 0x3c). Laser/Sonic need a rename spec for the real (Point2D const &, Rect const &) signatures and slot 67 caller 0x722530 first.

## codex2/codex3 hand-over (user ended both workers 2026-11-07 ~21:00Z; claims released)
- Windows drafts copied to build/class-work/handover-20261107/ (Mac) and worked by Scout1005: Building 0x448400 99.88 (codex2; weapon-argument PUSH/load schedule), MapClass Nearby_Location 0x5502E0 99.72 (codex2; commuted Y/radius loads), VoxelAnim ctor 0x70C800 98.67 (codex2; vector-growth ADD/PUSH, abs/angular FP schedule), Netshare 0x5C69E0 94.87 (codex3; middle/final VectorClass::Clear inline decisions swapped).
- Also parked by codex2 (on Windows C:/ra2/w/codex2/build/class-work/codex2/): Animation 91.36, BuildingLight 57.27 (address in codex2 status), Sidebar batch r2875 (above). codex3: Bullet AI 0x45F710 own draft 70.41 (Mac Scout950 w/z2.cpp 87.78 is the better start).

## Scout1003 (2026-11-07, closed; 0 B; siblings.py, uu.py, NOTES, x/table.md in build/class-work/Scout1003/)
- Sibling finder (opcode stream with placeholders + normalised pass-6a decompile, difflib, size +-15%): of 130 in-scope unaccepted rows >= 40 B (171,667 B), only five have an accepted sibling at >= 0.85: 0x558660 (landed), 0x555A60 <-> Repair_Train_Bridge 0x552570, 0x70C0A0 <-> UnVQ2_C4 (parked 75.95, Scout845), and two unreferenced `??_E` copies 0x73A680/0x682540 (no element-type evidence). Repair_Bridge 0x555A60 stays 99.75 (walk-loop Y sum: original loads origin.Y from [esp+0x1a] first).
- OWNER DECISION: the sibling mechanism is spent as a sweep (stop rule); lanes still check siblings per row.

## Scout1005 (2026-11-07, closed; 0 B; codex2/codex3 hand-over drafts; NOTES, keep/h<entry>/ in build/class-work/Scout1005/)
- Mission_Missile 0x448400 99.88 (codex2 draft): Create_Bullet arguments, original loads [ebp+a4]/[ebp+a0] before `push edx`; eight spellings flat; /G5 push-vs-load tie, mechanism unknown (remote scorer reads 97.87 from unresolved $L tables).
- Nearby_Location 0x5502E0 (2,570 B): BYTE-EXACT at HEAD under `RA2_COORD_TPOINT3D` + `RA2_COORD_CELL_BASE_INIT` at line 1 of the Map unit (keep/h5502e0/exact-under-coord-profile.cpp, pre_coord.h); undeliverable alone: 0x54B560/0x54BE80 98.81, 0x5629D0 37.74, 0x562F50 69.51, 0x56A660 92.26 under the profile. 99.72 without it.
- VoxelAnim ctor 0x70C800 98.65 -> 99.19 with the existing `RA2_RADAR_ADD_THREADED` Add profile (unchecked on the other 29 rows; not ruled); left: abs(r1) cdq/mov ebx scheduled before the Vector3 FP stores.
- Lobby_Dialog_Proc 0x5C69E0 93.62 at HEAD (switch row: score with Scout828 lscore.py): Clear 0x5CD6E0 inlined/called at the wrong one of the two sites; the draft's static inline helpers have no evidence.
- OWNER DECISION: the Map unit may move to the TPoint3D Coord profile (`RA2_COORD_TPOINT3D` + `RA2_COORD_CELL_BASE_INIT`), under the same rule as Zone_Span's macro: every accepted Map row it moves must be re-made exact with natural source. Payoff: 0x5502E0 exact, and Set_Map_Dimensions' two TPoint3D ctor calls (Scout1002). One Map-unit profile lane at a time: this follows Scout1007's VECTOR_ADD_NAMED_LENGTH work. `RA2_RADAR_ADD_THREADED` for 0x70C800 is NOT ruled (the original reaches the same growth code from the plain Add at 113 accepted sites); it needs evidence before use.

## codex4 r165 (2026-11-07; rename landed 2dbd8ba79, 0 B)
- WaveClass Draw_Sonic 0x7225B0 / Draw_Laser 0x722CB0 now take their real reference parameters (the prerequisite Scout1004 named). Batch misses: Sidebar Recalc 0x6802D0 26.72 fresh baseline (24.80 corrected receiver), Draw_Sonic 38.43, Smoke AI 0x60BB70 37.95 -> 53.12, AlphaShape Draw_All 0x41F5E0 35.08.

## Scout1006 (2026-11-07, closed; 0 B; NOTES, keep/, jn.py/ps.sh in build/class-work/Scout1006/)
- TechnoClass arc link line 0x6D0990 46.96 (pads) -> 70.83 natural (keep/q2_7083.cpp; joined in population-4309, anchor 0x6D0510): end-marker code in its own block; loop-local `Point2D start, end;` keeps both Rect ctor calls 0x453E40 out of line and the frame at 0x90; `for (int i=1;i<=32;i++)` with `32-i`, `i*8-phase` gives the i/j/k reduction. Left: loop registers (original i=esi, k=ebp, phase in memory, tests k against 256), block slot offsets, and `fchs; fadd 1.0` after t*t (every `-(t*t)+1.0` spelling folds to fsubr).
- Find_Path_Regular 0x427370 78.55 and Draw_Pixel_Effects 0x6A7E80 86.26 unchanged. 0x68FEE0 and 0x6D10BD are not rows (0x68FEE0 starts mid-instruction inside a Startup.CPP frame; 0x6D10BD is inside 0x6D0DC0).
- NEW ROW 0x6D0DC0: TechnoClass line helper, real body 1,508 B (ret 0x20 at 0x6D13A1; plan needs body_bytes 1508 + bound_evidence), 8 argument dwords, likely (CoordStruct from, CoordStruct to, RGBClass color, bool shadow); combines 0x6D0510's shadow markers and 0x6D0990's end markers with a 64-step gradient loop. Never drafted.

## Scout1007 (2026-11-07, closed; 0 B; NOTES, w/, site.sh in build/class-work/Scout1007/)
- Zone_Span 0x54F250 under VECTOR_ADD_NAMED_LENGTH is BLOCKED by Register_Subzone_Connection 0x566F90: the macro flips all six inlined Add sites and shrinks the frame 0x50 -> 0x4C; every source form (YR twin shape, helper, temporaries, dead-local probes) stays at 75.87, so the Add body itself is the cause. Mark_Fill_Area 0x567710 99.04 under the macro (YR twin `Cell c; c.X = x; c.Y = y;`; first Add tie left), Build_Reachable_Subzones 0x565EB0 97.85.
- Without the macro Zone_Span stays 99.59; the 4th Add site depends on what the two span-end Add_Object blocks contribute (deleting them flips it), about 3 inline sites of budget spare. OWNER DECISION: parked; resume only with a natural form for the two span-end blocks.

## Scout1008 (2026-11-07, closed; r1 BuildingClass::unknown_4444b0 0x4444B0 205 B; NOTES, w/, keep/ in build/class-work/Scout1008/)
- 0x4444B0 exact from the YR twin FUN_00448070 demote body (`if (take) { ...; } goto done;`; Scout610's form was 34.78).
- Misses: Beacon Place 0x42E370 87.04 (free-slot loop exits straight to `delete beacon; return;`; only `goto found` reproduces it and it costs two spills; `slot != -1` arm relocated to the end, Scout878 rule), Draw_Pixel_Effects 0x6A7E80 86.26 (px/py swap, pitch multiply hoisted), SchemeTable lazy make 0x603750 70.35 (edi/ebp swap, shape 98.84), Create_Preview 0x61D660 62.63 (real body 1,558 B; frame 0x98 vs 0x84, slot order).

## Scout1011 (2026-11-07, closed; 0 B; twinwin.py, twinall.py, rank.py, calls.py, NOTES in build/class-work/Scout1011/)
- YR-twin-shape pass: no workable row is left whose matched twin shape has not been tried (anchor-window and whole-YR searches against ra2-decomp 6e6f6a1; Scout808 twinmap rechecked). Table and reasons in NOTES. The MISSES_INDEX "twin" column over-reports (the word appears in multi-row summaries) and some rows with history are missing from the index (0x6F81B0, 0x5BEFE0, 0x70BBC0).
- UICmnds 0x6F81B0 99.60 unchanged (Scout778 keep/lb_9960.cpp): epilogue tie, original `test eax,eax; pop ebp; mov [0xAC132C],0`.
- OWNER DECISION: the twin-shape and sibling sweeps are both spent. The slot is not refilled until the 22:30Z usage reading; two lanes (Scout1009, Scout1010) run meanwhile.

## Scout1009 (2026-11-07, closed; r1 TechnoClass::unknown_6d0dc0 0x6D0DC0 1,508 B LANDED b5325bc26; NOTES, keep/, roles.sh, dsm.py in build/class-work/Scout1009/)
- Exact from TibSun's `Build_Hicolor_Pixel(RGBClass const &)` overload (local static inline) and `int i=1; int j=63; while (i<=64) {...; i++; j--; }` with ratio j*4 (`64-i` 96.33; `j--` in a for header 85.44). techno.hpp declaration guarded under RA2_TECHNO_STATIC_TIMERS (unguarded moves Print_CRCs 0x62A360, 0x589AC0, 0x4F1190). False inventory row 0x6D10BD dropped. If 0x6D0990 lands, the pixel helper and Line_End_Rect move to its file (earlier in the unit).
- 0x6D0990 70.83 unchanged (keep/990_while_6991.cpp 69.91 reproduces the multiplies and k-vs-0x100 test but gives phase esi and spills k).
- codex1 r1318 landed BlitTransXlat<unsigned short>::BlitForward 0x4861C0 (70 B, evidenced inline asm, TibSun blitblit.h:2352/2362); evidenced inline assembly now 850 B.

## Scout1010 (2026-11-07, closed; r1 LANDED 34386123d: Map unit on the TPoint3D Coord profile + Nearby_Location 0x5502E0 2,570 B (codex2 r2875 draft); NOTES, jn.py, sco.py in build/class-work/Scout1010/)
- Exactly 5 rows move under the profile (per-section object diff); each restored with TibSun map.cpp statements: Find_Nearby_Shroud 0x5629D0 `CoordStruct coord = CoordStruct(cell, 0);` (37.74 was an inline-budget collapse from Cell_Coord's extra ctor level); Repair_High/Train_Bridge_Span 0x54B560/0x54BE80 `Cell next = Adjacent_Cell(cursor->Fetch_CellID(), direction);`; Place_Wall 0x56A660 TibSun locals; Collapse_Cliff 0x562F50 TibSun debris statements (RandomNumber directly, `AnimClass *anim = new AnimClass(...)` unused result local as in TibSun, no (Cell) casts) so 0x54FAB0 inlines at its 4th site again.
- Next in the unit: Set_Map_Dimensions 0x5484E0 (5,322 B; Scout1002 w3/smd0.cpp) now has its TPoint3D ctor calls from the profile; left the tube `+= offset` inline decisions and the _$S/_$E +2 renumbering.

## Scout1012 (2026-11-07, closed; r1 LANDED 8058f3a7d: Audio_Event_Channel_Done 0x405A10 184 B (no row in any pass; ra2-decomp audioEventSampleDone shape) + Unknown_Load_Palette 0x6F1FA0 269 B (inventory 39 B; `int offset = index * 3;`); NOTES, bsweep.py, gaps.py, sweep.json, keep/ in build/class-work/Scout1012/)
- Bound sweep of 394 unaccepted rows (calibrated rule reproduces 17,408/17,421 accepted bodies): 19 rows run past their inventory bound (largest 0x75F530 1,165 -> 5,780, 0x56EF20 61 -> 4,012, 0x5E5150 1,293 -> 3,535 never drafted, 0x68C040 97 -> 1,460, 0x60D110 360 -> 1,635, 0x61D660 315 -> 1,558); 287 false rows (245 alignment crumbs, 41 inside other bodies; droppable: 0x5F11CA, 0x54290A, 0x68D149, 0x5F5450, 0x5F7170, 0x5F7D90, 0x5EF340, 0x535F90, 0x5E5DE0, 0x6F1F97, 0x6A8552); 39 uncovered code runs (29,922 B, nearly all tails of the above). MISSES_INDEX byte counts for these rows are inventory bounds, not real sizes.
- Select_Serial_Dialog 0x5CDF00 (2,580 B; real entry, 0x5CDEFA starts in fill): instruction-exact from TibSun nulldlg.cpp (97.85 = four unresolved jump-table relocations) but joining population-3001 drops Destroy_Null_Connection 0x5CEBA0 to 68.12 (inlined Delete goes out of line). Scout1014 on it. Needs PhoneEdit 0x8C, queue.hpp Options.Seed int, two timer macros in 0x5CDD10.
- 0x4E1350 (108 B, uncovered) 67.42; Fill_Color_Combo 0x4D2080 86.09 (identical to ra2-decomp text; ebx/ebp swap; next a header bisect).
- OWNER DECISION: the bound sweep is the best remaining source of bytes; rows (a) are worked by real size (Scout1015 on 0x5E5150). The false rows are left in the inventory for now (no byte effect).

## Scout1013 (2026-11-07, closed; 0 B; Set_Map_Dimensions 0x5484E0 92.01 -> 94.60 (loose 98.86, shape 99.50); keep/smd_9460.cpp, keep/pre_c.h, ov/shared, cc.sh in build/class-work/Scout1013/)
- Tube `+= offset` calls fixed (92.01 -> 94.32) by a forwarding member on Cell under RA2_CELL_ADD_IN_PLACE: `Cell const &operator+=(Cell const &rvalue) { BASECLASS::operator+=(rvalue); return *this; }` (TibSun point.h TPoint3D forwarding pattern), so the base operator is refused at depth 2 and 0x56AA20 is called as in the original. Zero sections of the unit move without the new row. REFRESH_EOL cx/dx fixed with a loop-local `CellClass *src = &cells[i];` (94.60).
- Left (likely one allocation choice): `cellcount = 0` stored before `test al,al` (every outside-the-arm form moves slots and drops to ~85), and the implicit operator= copying +0x140 bit 16 in 3 instructions vs our 4.
- OWNER DECISION: the Cell forwarding operator+= is allowed as a guarded type hypothesis (evidence: the original and the YR twin both call the operator out of line; TibSun uses the same forwarding pattern on TPoint3D); flag it in the landing message. Landing needs the _$S/_$E +2 renumbering and fragile_probe for coord.hpp/map_techno.hpp/main_loop.hpp.

## Scout1014 (2026-11-07, closed; r1 Select_Serial_Dialog 0x5CDF00 2,580 B LANDED ee452133c; NOTES in build/class-work/Scout1014/)
- The 0x5CEBA0 regression was an include-order effect, not an inline budget: the new row became the unit's first include of vector_class.hpp, so the VECTOR_IMPLEMENT_* defines in later rows came after the include guard and Delete was only declared. Fix: the four defines before the new row's includes. Header changes landed unguarded as layout facts (PhoneEdit 0x8C, queue Options.Seed int). Endgame cleanup: 0x5CE920's "first include" comment is stale.

## Scout1016 (2026-11-07, closed; 0 B; NOTES, w/, hJ/ in build/class-work/Scout1016/)
- All three rows had already been scored at full size by earlier lanes (Scout749, Scout609, Scout984); the short inventory bound was not their blocker. Bounds proven: OnChannelJoin 0x75F530 5,780 B (holds false rows 0x75F9C1/0x760853/0x760B9F), Read_PCX_File 0x60D110 1,635 B, CacheBMP 0x68C040 1,460 B.
- CacheBMP 84.24 -> 85.14 (w/c4.cpp): TibSun srfcache.cpp:137 SurfaceCacheClass::CacheBMP (argument 1 is the cache key) and `int source = (biHeight-1-y)*row;`; left: the inner loop's source+x before `cmp format,2` without strength reduction to a stepping pointer. Read_PCX_File 89.68 unchanged (branch-three register roles). OnChannelJoin 94.15 (Add operand commute and memmove cluster; needs a guarded wol_sink.hpp overlay).
- Lesson: before briefing a bound-sweep row, check `misses_index.py --entry` for an earlier full-size attempt; the (a) list includes rows whose drafts already covered the real body.

## Scout1017 (2026-11-07, closed; 0 B; NOTES, lz/, sr/, rz/, rt/, mu/ in build/class-work/Scout1017/)
- Full-extent bounds proven and rescored: Split_Region 0x56EF20 4,012 B 70.68 (frame 0xA8 vs 0xA0: original keeps cell_index on the stack and reuses its slot; needs a Get_Angle_Score member rename, Get_Region __fastcall, and 0x56E9A0 moved into pop-4295), Mouse_Left_Up 0x49B0F0 2,608 B incl. tables 62.84, Read_Text_File 0x6F9790 1,469 B incl. index table 82.14, Laser 0x6C9DF0 560 B 87.50, Random_Cell_In_Zone 0x4ECA50 1,276 B 53.85. None was blocked by its bound.
- Laser lead: YR twin CreateLaser 0x6FD210 text (lz/y1.cpp) 78.05; plus a `depth = 0;` at the top of the `source != none` arm 94.31 (diagnostic only: every register and slot matches, one extra `xor edi,edi`), so the original has one more code-free reference to depth.
- OWNER DECISION: two zero-byte lanes in a row on the bound-sweep overrun list (Scout1016, Scout1017): that list is spent except never-drafted bodies (Scout1015 0x5E5150). The free slot is not refilled until Scout1015/Scout1018 report.

## Scout1015 (2026-11-07, closed; 0 B; OwnerDraw::unknown_5e5150 0x5E5150 never drafted at full size -> 90.02 (loose 96.36, shape 99.35); NOTES, keep/, ps.sh in build/class-work/Scout1015/)
- Bound: 3,535 B, entry after accepted 0x5E5140, rets at 0x5E5F05/0x5E5F1E, no tables, ends at accepted 0x5E5F20 with no fill; 0x5E5DE0 is a false row (branch target). bound_evidence text in NOTES. YR twin DrawCampaignMenuTransition (declared only); no TibSun counterpart.
- Left: VC6 reuses `pieces*4` from `new int[pieces]` for `order[pieces - 1] = 0` (original recomputes `lea esi,[ebp+3]`, zero in ebx); and the d7 `order[pieces - 1]` index (writing it keeps pieces*4 in a stack temp: 80.00; f2 uses `order[count + 2]`). Key facts: never convert the bool to int; one CC_Draw_Shape per phase branch; Slide_Phase inline with -1/-2 sentinels; d5 rect override order x, width, y, height.

## Scout1018 (2026-11-07, closed; 0 B; NOTES, keep/, ps.sh/rls.py/dd.py in build/class-work/Scout1018/)
- StripClass draw 0x67F800 (2,760 B incl. 16 B table) 90.19 -> 90.91 (keep/draw_67f800_h1_9091.cpp): rows sum written in place with a tiny inline `Bottom_Extra()` gives the term order and registers (needs a guarded sidebar.hpp home; 0x6820A0 stays exact with it). Left: SelectButton index at +0x166 (original spills ID*15, all 7 registers live; ~30 spellings canonicalise identically). Bottom_Extra does not fix slot 54 0x67E210 (99.04).
- 0x535BF0 LdPrgMgr draw (3,978 B) is C, not asm; Scout691's 63.76 draft no longer compiles (population now uses RA2_LOAD_PROGRESS_RECTS); 0x535F90 is a false row inside it. Fill_Color_Combo 0x4D2080 86.09: header bisect done (ra2-decomp's own TU shows the same swap), so the RA2 text itself differs from YR. 0x5E7EB0 49.40 at HEAD dictionary form (Scout720's 89.55 used an old registry form). 0x4E1350 67.42 (TibSun rgb24_to_rgb1555 shape fixes the schedule; dst/accum swap left).

## Scout1019 (2026-11-07, closed; r1 OwnerDraw::unknown_5e5150 0x5E5150 3,535 B LANDED e0ec2e587, from Scout1015's draft; NOTES, lab/ in build/class-work/Scout1019/)
- Closed from 90.02: max loop as an inline `Last_Step(int const *order, int pieces)` (order in edx, zero in ebx); `int total = count + 3;` defined after `new int[pieces]` with the -1 store and the d7 index as `order[total - 1]` (reproduces the original's recompute `lea esi,[ebp+3]` / `add ecx,3`); d5 index `order[pieces - 2]` keeps limit's stack home.
- OWNER DECISION: `total` is accepted. It is a used local, not dead code, and the target's recompute of count + 3 after the call is evidence that the source named that value separately.

## Scout1020 (2026-11-07, closed; 0 B; NOTES, keep/ in build/class-work/Scout1020/)
- Laser 0x6C9DF0 94.31 -> 99.46 (loose and shape 100; keep/lz_c103_9946.cpp): YR text plus `else { depth = 0; }` on the Kind_Of() == 6 test; only one jump target differs (cross-jumped into the clamp's xor). The extra reference must be a store that survives to register allocation; everything removed earlier stays at 78.05.
- OWNER DECISION: the redundant `else depth = 0;` is NOT deliverable (a redundant store chosen to steer allocation, no TibSun/YR text shows it), even if a variant reaches 100. Resume only with a form evidenced by source text.
- CacheBMP 0x68C040 85.14: mechanism found (diagnostic keep/cb_q4_diag.cpp): the target's inner loop appears when both pixels and offset are memory variables (address-taken), so in the original they are not register candidates (struct fields, a const& helper binding, or VC6's variable limit). Resume from TibSun do-while d1 + q4.

## Scout1021 (2026-11-07, closed; 0 B; LoadProgressManager draw 0x535BF0 63.76 -> 69.60; NOTES, keep/, bchk.py, slots.py in build/class-work/Scout1021/)
- Bound proven: 3,978 B, rets at 0x536182 and 0x536B79, 6 B padding to 0x536B80; 0x535F90 is a false row. Ported to the Rect members; Pixel_To_RGB2 replaced by two exact re-rolls (0x536ED0 in the RGBClass ctor form, 0x536D30 calling it), land only with the draw. Unit_Area per-arm stores and X-then-Y campaign origin give 69.60.
- Left: frame 0x1180 vs 0x1184 (one extra 4-byte slot below screen; multiplayer `side` alone at 0x58; return temps at 0x5C), the stored-then-reloaded point copy at every 0x6F1AE0 site, BitFont spill at inlined 0x536D30 sites; inline budget at its edge.

## codex1 r1334 (2026-11-07, Astra; LANDED Build_Region_Border_Cell_List 0x581EE0 459 B + 5 padding)
- Uses the existing In_Zone_Map_Bounds helper from Create_Zone_Region. Same helper in the batch: 0x57D3A0 74.12, Forest 0x585DC0 98.58 (still expands the deleting destructor), Water 0x5820B0 69.17 (Mac best 84.67 stands).

## Scout1024 (2026-11-07, closed; 0 B; LoadProgressManager draw 0x535BF0 69.60 -> 90.55 (loose 97.16, shape 99.20), frame 0x1184 and every inline decision matching; keep/ld_u3_9055.cpp, s.sh, NOTES in build/class-work/Scout1024/)
- 0x536C70 takes `Point2D point` by value; `Rect area = Rect(point.X, point.Y, w, h);` keeps it under the ~175-unit auto-inline cap (exact; `Rect area(...)` 66.67). Briefing/Unit_Name/Country_Name as if-return chains with a trailing `return 0;` restore the budget. 0x536D30 with `BitFontClass *font = BitFont;` first reproduces the BitFont spill (exact). Name_Area/Unit_Area: X/Y in the arms, Width/Height once after.
- Left: Text_Color_Scheme 0x61EE80 is called before To_RGB's hidden return pointer is pushed in the original; every order-correct form swaps ebx/ebp globally and grows the frame to 0x1188.
- Landing needs a signature spec first (0x536C70 `int x, int y` -> `Point2D point`) plus the three exact re-rolls (c70, d30 font-local, ed0).

## Scout1022 (2026-11-07, closed; 0 B; CacheBMP 0x68C040 85.14 natural; NOTES, keep/, loopcmp.py in build/class-work/Scout1022/)
- Mechanism: the function's own pre-optimisation size gates the inner-loop shape. c4 plus 11-21 dead increments in an `if (0)` block is byte-exact (diagnostic only, not deliverable); <=10 stays ~85, 22-70 flips the loop with an esi/edi swap. Not unit-wide, not position-dependent. Scout1020's address-taken reading is not needed (the frame argues against it). hicolor.hpp's inline Build_Hicolor_Pixel adds about one unit with identical code.
- Resume: about 10 more units of natural, code-neutral source (inline per-pixel/row helper, folding Surface accessors, an MSBitmap struct view, inline wrappers on the dictionary calls); calibrate each against the dead-block probe.

## Scout1023 (2026-11-07, closed; 0 B; Set_Map_Dimensions 0x5484E0 94.60 unchanged; NOTES, bits.py, yrdis.py, fa.py in build/class-work/Scout1023/)
- YR 0x565C10 disassembled from the read-only gamemd.exe: instruction-for-instruction the RA2 original (masked) except one extra Houses loop and no bit-16 slip; it stores cellcount = 0 before `test al,al` like RA2. So the true shape is TibSun's `int cellcount = 0;` before `if (!reset_cells)` (85.30 here: edi/ebp swap, own cellcount slot) and the bit-16 slip comes from RA2-only context, not the bit-field declarations (int/short/char/long ruled out).
- OWNER DECISION: parked after three lanes today (Scout1013, Scout1023; Scout1002 before). Resume only from the TibSun cellcount form with a candidate that shifts allocation ties (inline helper temporaries, Set_Radar_Scale vs the global store, MapRegionClass statics, waypoint call forms), using bits.py as the signal.

## Scout1025 (2026-11-07, closed; 0 B; LoadProgressManager draw 0x535BF0 90.55 unchanged; NOTES, lab/, mk*.py, h/ in build/class-work/Scout1025/)
- The colour call comes before To_RGB's hidden pointer push only when its result is held (named local, inline parameter or inline member `this`); every such form flips ebx/ebp globally (72-77). Register allocation follows use counts, not declaration order or scope. When 0x536C00 inlines at the tail the swap undoes itself (81.04, frame 0x119c, matching to 0xCB6), so the original has more variable uses in the multiplayer tail with identical code.
- OWNER DECISION: parked after three lanes (Scout1021, Scout1024, Scout1025); resume only with a natural form that adds tail uses without inlining c00, from ld_k2_7700_order.cpp.

## Scout1026 / Scout1027 (2026-11-07, closed; LANDED 2c6e90313 BuildingLightClass Draw_It slot 67 0x433380 1,510 B (Scout947 draft) and 59f5a9195 TechnoTypeClass::Damage_Smoke_Offset 0x6DF6C0 212 B; NOTES, keep/ in build/class-work/Scout1026/ and Scout1027/)
- 0x433380 joined population-43xx; AI 0x433970 re-made exact with two named locals (`int radius = ...; int detection = radius + 30;`, `TechnoClass *techno = (TechnoClass *)occupier;`), flagged as score-chosen. OWNER DECISION: accepted (used locals, not dead code), same rule as Scout1019's `total`.
- 0x6DF6C0: file-local `Projected_Coord(Point2D const&)` helper (as BuildingClass units define) + `Point2D screen = Point2D(x, y);` copy-init (direct-init 76.39).
- Misses: Per_Cell_Process 0x500AA0 86.18 (register priority, flag mechanism does not fit); Ship Draw_Matrix 0x676010 82.46 natural with TibSun `explicit Matrix3D(bool init)` (342/342 instructions; one Value out of line in the wrong chain; same should apply to Drive 0x4A0050); Draw_Voxel 0x6FF690 86.76; Allocate_Ports 0x673090 94.42 (not IL-size gated); Damage_Low_Bridge family decayed to 44.98 at HEAD (needs a rebase); GadgetClass::Extract_At 0x4CF290 90.91 (plateau, YR twin same); Compute_Zone_Connections 0x54FDA0 60.63; AlphaShapeClass::Draw_In_Area 0x41F1C0 41.92.
- Tool note: treemap.py marks "draft" from any `0xADDR ... NN.NN` line in OPEN_MISSES, while misses_index.py reads only `## Lane` sections, so rows in old bullet lists are draft but unscored in the index.

## Library identity (review session, 2026-11-07; tools/original_target/library_identity.py, build/library-identity/)
- 85,618 B of 0x781000-0x79A000 identified in 505 archive sections (LIBCMT 83,789 B, COMSUPP 1,829 B). OWNER DECISION: 0x781000-0x781C8C (tail of the VQA32 handwritten family) and 0x797440-0x7995CC (Westwood MMX lighting code, 25 rows) moved to the handwritten ledger in status.py. 71 identified library sections (7,146 B) are accepted as seed C source (e.g. _free, __heap_alloc, _fread); they move to the library category when the linking step lands. tzset.obj differs by one byte (jg vs jge) from the RTM LIBCMT: likely SP3's LIBCMT; the SP3 disc image is not on either host now (only the extracted compiler in private/compiler-vc6sp3-8447), so the rerun with SP3 libraries waits on the image.

## Scout1029 (2026-11-07, closed; 0 B; Damage_Low_Bridge family 0x55DEF0/0x55E410/0x55F020/0x55F540 98.73 each, shape 100; keep/, NOTES in build/class-work/Scout1029/)
- The 44.98 decay was only the Spring calls inlining under the cap; four exact out-of-line Spring re-rolls (0x55EA50, 0x55E930, 0x55FB90, 0x55FA60; `tmp + AdjacentCell[f]` steps, `Adjacent_Cell(tmp, f)` end line; mixed styles as in accepted 0x557090) are ready in keep/. The three twins now have real drafts (constants in NOTES).
- Single remaining tie in all four, at +0x16F: the first inlined Union's third compare evaluates the result side first (original: rect2 first). Union text, operator[] spellings, signed indexing, profile macros, init forms, statement order and count calibration all flat.
- OWNER DECISION: parked (eight lanes on this tie). Remaining ideas are unit- or library-wide and unevidenced (a `Rect const` return on 0x474EB0/0x475100, a TRect<T> template).

## Scout1028 (2026-11-07, closed; 0 B; Draw_Matrix Ship 0x676010 / Drive 0x4A0050 95.91 each, shape 100, 342/342; NOTES, w/, ovs/, fam.py in build/class-work/Scout1028/)
- Has_Completed2 and Slope_Ratio are both free wrappers over Progress with identical /Ob2 accept conditions, so natural source gives all-inline (82.37) or the wrong chain refusing (82.46). Writing Has_Completed2 out (`if (unknown_0c == 0) return true; return (double)Time_Spent() / (double)unknown_0c >= 1.0;`) plus TibSun `explicit Matrix3D(bool init)` / `Matrix3D tilt(true);` places the out-of-line Value correctly (95.91, no steering). Left: three 48-byte slot pairs in reversed order.
- OWNER DECISION: the written-out Has_Completed2 is NOT accepted: TibSun and ra2-decomp both write `return(Progress() >= 1.0);`, so it contradicts the source evidence (and it is a shared inline). Parked; a resume needs a form consistent with that text.
- OWNER DECISION (lanes): the evidence-backed pools are spent (twins, siblings, bound sweep, unscored rows, today's mechanisms); no new Mac lane until a new mechanism or source of evidence appears. The SP3 library identity rerun (owner) is next.
- SP3 rerun (owner, 2026-11-07, user-approved re-download of TNSB9908.iso, hash f3eefbd0...a004a928 verified; LIBCMT.LIB and LIBC.LIB from VS6sp3 cabinets into private/original-target-20261020/toolchain/media-sp3/VC98/LIB/; SP3 ships no COMSUPP update): with the SP3 LIBCMT first, 86,188 B identified (+570 B over RTM) and **no near-identity candidates left**: tzset.obj at 0x79294E is the SP3 member, so the original links SP3's LIBCMT and the final link should use it. Still unexplained: 0x783B93 114 B, 0x783DFB 81 B and about 1 KB of runs under 60 B (build/library-identity-sp3/table.md); the 11,295 B run at 0x7973E1 is the MMX block plus zero fill.

## Scout1031 (2026-11-08, closed; 0 B; NOTES, w/ in build/class-work/Scout1031/)
- OwnerDraw CtrlProc 0x5EE460 is one 7,252 B window procedure (0x5EE460-0x5F00B4, frame 0x36C, last `ret 0x10` at 0x5F00B1, fill to 0x5F00C0); 0x5EF340 and thunk 0x5EF3F1 are inside it; a lane needs body_bytes 7252. 0x70BD92 and 0x5E8A35 are false rows. Misses: AlphaShapeClass::Draw_In_Area 0x41F1C0 41.92, Wait_For_Players 0x65C520 90.40 (register roles only), OwnerDraw darken bevel 0x5FE9B0 22.54, Compute_Zone_Connections 0x54FDA0 60.63 (cptr/x+y roles block a cross-jump).

## Scout1032 (2026-11-08, closed; lab; corpus.tsv, heldout.json, fit.py, NOTES in build/class-work/Scout1032/)
- Frame-slot tie-break fitted on accepted bodies (2,291 parsed, 511 with ties; 200 fit / 200 held out): no rule reaches 95%. Best is R1 "earlier last reference first": 76.5% of held-out functions (80.7% of pairs). Memory objects and temporaries only, frames <= 128 B: 92.6% held out (96.5% of pairs). Dominant failure: register-web homes (spilled/split webs take refs and position from the allocator); then /G5 store scheduling below argument pushes; big-frame K&R scrambles follow from those.
- OWNER DECISION: below the 95% bar, so nothing goes into VC6_MATCHING_NOTES as a rule; the partial rule stays in Scout1032 NOTES as a hint. Next lever recorded there (whether layout counts IL references or final instructions).

## Scout1030 (2026-11-08, closed; 0 B; NOTES, w/, ovr/ in build/class-work/Scout1030/)
- The <3-attempt rows with twin/TibSun evidence are used up. Beacon Place 0x42E370 87.04 (a `bool found` flag threads the loop like the original but moves registers; the else arm's jmp still open); 0x6F7360 50.20 -> 54.20 (static `Select_Named(list, names)` helper keeps 0x6F6790 out of line; needs the 0x6F7610 rename); RadBeam Update_All 0x6354E0 79.45 (five register ties); 0x6F71E0 73.33 (real 371 B); VQA_Reset 0x77C7D0 75.68 not reworked; 0x682540 99.75 is an unreferenced `??_E` copy.
- OWNER DECISIONS: false rows 0x432E95, 0x620FDB, 0x6FA20F (initializer padding) and Scout1031's 0x70BD92, 0x5E8A35, 0x5EF340, 0x5EF3F1 added to manifests/original_target/false_rows.json. 0x487080 BlitForward (C prologue + `__asm` blend, no TibSun `__asm`) is booked in the handwritten ledger in status.py.

## Scout1033 (2026-11-08, closed; 0 B; OwnerDraw CtrlProc 0x5EE460 7,252 B; NOTES, w/c16.cpp in build/class-work/Scout1033/)
- Bound proven (seven `ret 0x10`, last at 0x5F00B1; 12 B fill; no jump table: if/else chains and range tests). Accepted 0x5F00C0/0x5F00E0 are the atexit destructors of CtrlProc's statics; a landing that declares them must drop or replace those rows. Best exact 51.43 (w/c1.cpp); best shape 95.29 (w/c16.cpp, frame 0x350 vs 0x36C).
- Blocker: mixed inline decisions on Key_Hash 0x601C30/0x602340 and the UnknownControlRecord ctor 0x6002F0, which HEAD can never reproduce because Key_Hash comes only from explicit specialisation rows placed after CtrlProc in the file. OWNER DECISION: parked; the fix is a population restructure (template Key_Hash and ctor visible before 0x5EE460, specialisation rows dropped, whole population re-proven), a project in its own right. codex4's draft (credit it) uses a second Dictionary template over the same globals, which breaks one-declaration-per-object.

## Scout1034 / Scout1035 (2026-11-08)
- Scout1034 r1 LANDED 92bb78b03: MSTimerClass::operator long 0x5B6A20 / operator() 0x5B6A30 (12 B + 20 padding, own population; YR twin mstimer.cpp; naming flag for the endgame: the twin's order makes 0x5B6A20 operator()). Evidence refresh: no row gained twin evidence after its last attempt; TibSun counterparts exist for 12 no-evidence-word rows but were already used. False rows added (0x54BE75, 0x4AF547, 0x4ABB39, 0x451BEE, 0x56CD5F, 0x6A8552, 0x6F1F97, 0x4488F0).
- Scout1035: retired the 71 accepted seed-C CRT regions (3,134 B of accepted body) to the linked library ledger; re-run on HEAD by the owner with its retire.py (the patch conflicted with later landings), library_link.py --write now links 507 sections (86,188 B), full build exact.
- codex1 r1369 LANDED 70ec9b4ba: Find_Dirt_Road_Tile 0x58A6E0 734 B.

## Scout1036 (2026-11-08, closed; 0 B; d/r1 restructure frozen, NOT landed; NOTES, popscore.py, calls.py, w/pr1.cpp in build/class-work/Scout1036/)
- Population-4339 restructure exact (192/192 on d12d1d9d0): the RA2_WOL_DICTIONARY_KEY_SPECIALIZATIONS branch gets a non-inline template Key_Hash with wlib keyHash's masking statement, and row 0x602020 becomes an explicit instantiation (only form keeping all 192 rows). Correction to Scout1033: definition order was not the blocker; later definitions still inline. CtrlProc 0x5EE460's own inline budget is (pr1.cpp: both HWND Key_Hash sites and the pair site expand where the original calls; the ctor is called where the original expands). Adding any CtrlProc row swaps two slots in trackbar 0x5FB270 (+0xE9).
- OWNER DECISION: r1 adds no bytes, so under the bytes-first rule it lands only together with a CtrlProc round. Resume: port hwndarray to WolArrayList first; landing list in NOTES (instantiations for 0x601C30/0x602340, false rows 0x5EF340/0x5EF3F1, atexit rows 0x5F00C0/0x5F00E0, retype 0x6022A0/0x602890, credit codex4/Scout1033).

## codex1 r1378 (2026-11-08, Astra; LANDED Place_Forest 0x585DC0 1,267 B + 13 padding)
- Uses the cell-record lookup from Init_Start_Points at seed and neighbour. Batch: Starting Points 0x576420 64.79, Land 0x57D3A0 74.41, Water 0x5820B0 90.35 (prior 93.72 draft retained).

## Handwritten assembly ledger (review session, merged 3e177d422; owner landing 2026-11-08)
- Twelve TibSun .asm files and three .inc tables adopted unchanged in src/recovered/asm/; MASM 6.15.8803 (Processor Pack, user-approved, hash-pinned) assembles 51 procedures, 16,999 B, each proved against .text. 19 more seed-C CRT rows (403 B) retired to the library ledger (878 sections, 88,941 B). Reproduced .text 91.66%.
- OWNER DECISION on adapted archive text (Iso_Blit_Asm1 with RA2's `add eax,[ebp]` where TibSun has `add eax,48`; Detect_MMX_Availability): NOT accepted under the current rules. The user's exception (2026-11-07) admits "the archive's instructions only"; lines taken from the binary instead of the archive are not evidenced source. They stay scaffold in the handwritten ledger unless the user extends the exception.

## Scout1037 (2026-11-08, closed; r1 MapClass Repair_Bridge 0x555A60 2,743 B LANDED; NOTES, keep/ in build/class-work/Scout1037/)
- Walk as `Cell const &from = origin; origin = Adjacent_Cell_L(from, step);` (the same statement as accepted twin 0x557090; accepted as sibling evidence), walk-back `Adjacent_Cell_L(origin + AdjacentCell[back & 7], back)`, `advance` as if/else, one `Cell middle;` at the top of the Has_Cell block (keeps neighbour 0x565EB0 exact; it follows the unit symbol count).
- Unchanged: Mission_Missile 0x448400 99.88 (/G5 push tie), UICmnds 0x6F81B0 99.60 (epilogue store after `pop ebp`; not counter-driven), Laser 0x6C9DF0 stopped under the owner decision (natural forms max 83.82).
- 2026-11-08: merged dd120165c (positional pass places unplaced sections between placed ones by index; codex4 r171's rtti.obj rule generalised, +459 B overall) and retired 5 more seed-C rows (41 B). Library 891 sections / 89,058 B.

## Scout1038 (2026-11-08, closed; 0 B; OwnerDraw CtrlProc 0x5EE460 53.45 (shape 97.11), call/expand census matches the original exactly; NOTES, w/best.cpp, preU1.hpp, pl3.json, multi.py, lab.py in build/class-work/Scout1038/)
- How: hwndarray on WolArrayList<HWND> (0x602940 = Grow, refused twice); 0x602040 an instantiation with a Remove_Entry template sized 344 (preU1.hpp, REMOVE_SPECIALIZATION branch only); 0x601C30/0x602340 instantiations; the WM_NCDESTROY block moved before `cleanup:` as in the binary; tail Rects via constructors and Offset_Rect. Rest of population 4339 exact (192 + atexit rows).
- Left: frame 0x350 vs 0x36C (28 B more locals in the original), registers from +0x119, 52 B short; trackbar 0x5FB270 +0xE9 slot swap whenever CtrlProc's declarations are present. Landing list in NOTES (rename spec for 0x6022A0/0x602890/0x602940/0x5F00C0/0x5F00E0 first).

## Scout1039 (2026-11-08, closed; lab; NOTES, lab/, ev.py, vw.py in build/class-work/Scout1039/)
- Layout counts final instructions (mechanism recorded in VC6_MATCHING_NOTES). IL-proxy keys do worse on held-out (46.8-62%); a moved-block correction adds one function (77.0%). Unexplained violations: 0x411D80 (outer web reloaded after an inlined helper sorts ahead) and 0x710BB0 (2-ref webs ahead of 3-ref load/add/store webs). Next lever: reduce those two functions in a lab until the violation disappears.

## Scout1040 (2026-11-08, closed; 0 B; OwnerDraw CtrlProc 0x5EE460 53.45 -> 55.15, length 7248/7252, frame 0x370 vs 0x36C, census still {}; masked 97.24%; NOTES, w/best.cpp, sdiff.py, align.py in build/class-work/Scout1040/)
- Paint `else` block with one `RECT intersect;` and `Rect sibling_rect;` shared by the tooltip and sibling IntersectRect calls (the missing slots); `HWND topwindow = 0;`; TibSun tail `if (message == 0x110) { result = 0; } return result;`; TibSun min/max reset and owner/state block; `anim_state >= 1`. Trackbar 0x5FB270 exact with this draft (a lucky tie: recheck after every CtrlProc change).
- Left: global register assignment (original: data ebx, zero esi, message reloaded; constant 1 cached in ebp only from 0x5AB; anim_state not propagated on the null-ownerdata path); 4 B frame surplus follows from `changed` in bl and the WideString temp slot.

## Scout1041 (2026-11-08, closed; lab; NOTES, lab/c0-c29 in build/class-work/Scout1041/)
- Mechanism recorded in VC6_MATCHING_NOTES (split-web reload at an emptied if-join, counted per edge). Held-out: 76.5% -> 77.5% (small frames all-pairs 79.1% -> 81.3% with Scout1039's moved-block key). Remaining classes: 8/12-byte slot order, `$T` temporaries, density/size interplay. 0x710BB0's `top` (plain memory web, 2 refs) still sorts ahead of key/steps.
- OWNER DECISION: the frame-tie lab line stops here (three labs, +1 point each); further frame work happens per row with these notes.

## Scout1043 (2026-11-08, closed; 0 B; NOTES, w/ in build/class-work/Scout1043/)
- The new frame notes moved no slot: Wait_Callback 0x73E100 96.51 (block 1 needs one hidden layout ref on i1 and first1; memory webs, so the per-edge rule gives no lever), Explosion_Damage 0x47E2C0 97.92 (14/14 density tie), Egos 0x4B37C0 99.54 (frame/step homes swapped; untested: second loop with its own counter), MapClass 0x569320 99.49 (address-taken `search`; cross-jumped tail). Bullet AI, Mech, Exit_Object, Shrapnel and Draw_Matrix skipped (causes outside the notes or under owner decisions).

## Scout1042 (2026-11-08, closed; 0 B; OwnerDraw CtrlProc 0x5EE460 55.31, census {}, trackbar exact; NOTES, w/best42.cpp, w/y1.cpp in build/class-work/Scout1042/)
- `BOOL allow_proc = 1;` before `int anim_state = 0;`; owner block with a `skip_paint:` label inside the `state < 1` arm. Key finding: the register assignment flips (64.60 diagnostic, R3 exact) when about two `x += y` statements' worth of code is removed between Contains and the update_rect block, while probes at the top, after Add or in cleanup do not matter: the draft carries extra code in R3/R4 that the original lacks (or lacks something before Contains). Next: block-by-block comparison of R3/R4 (inlined Contains/Remove/Add from preU1, the in_focus block, Get_Record).
- Two full StringTable arms reproduce the arm code (55.76) but break tail merging (census 1/2, 3/4). TibSun data form 59.62 drops the key copy (not a real gain).
- OWNER DECISION: four lanes have moved CtrlProc 51 -> 55 with the structure now right; continue only with the R3/R4 block comparison as the brief.

## Scout1044 (2026-11-08, closed; 0 B; NOTES, w/ in build/class-work/Scout1044/)
- Egos 0x4B37C0 99.54: Scout1043's `++frame` hypothesis is wrong (removing it keeps the swap); step follows its first definition, frame's reload rank follows none; next a /FAs weight map of the fade loop. CacheBMP 0x68C040 85.14: `= 0` initialisers cross the size gate but shift header-copy slots (66-70); ~11 units of natural code still missing. 0x6F7360 54.20: unused static `None_Named_On_Screen(list, names)` helper reproduces the flag set and site 3 (w3 44.63), w7 matches all three ctor sites but inlines 0x6F6790 (50.20); inline decisions are not monotonic in source order. Wait_For_Players 0x65C520 90.40: no stack homes in the drop loop; register priority only.

## Scout1045 (2026-11-08, closed; 0 B; OwnerDraw CtrlProc 0x5EE460 still 55.31; NOTES, sig.py, bt.sh, w/y1_a2.cpp in build/class-work/Scout1045/)
- With registers masked R3/R4 match block for block; preU1's dictionary bodies match Westwood DICTIONARY.H/TibSun dict.h. Real fix found in the 0x4A9 block: no `found` local; the loop reuses topwindow (`hwndarray.Get(topwindow, scan); if (topwindow == target)`), 64.60 -> 67.68 on the diagnostic base (keep it for the final form). R4's zero/one constant registers sit on a one-use margin: any one extra 1-use or one fewer zero-use flips it, but each such change alters code the original has; the original likely loses a use after allocation (a split or late removal we do not reproduce).
- OWNER DECISION: CtrlProc parked after six lanes today (51.43 -> 55.31, structure and census right). Resume only with a mechanism for the post-allocation use difference (lab first).

## Scout1046 (2026-11-08, closed; 0 B; NOTES, w/, ov1/ in build/class-work/Scout1046/)
- Ranks 11-30 left only three unworked rows. Techno health bar 0x6C3F00 49.73 (58.26 diagnostic under the TPoint3D profile), Infantry Tunnel_AI 0x5025C0 60.32 (call list exact under the profile, shape 95.01; Scout719 helper ruling still open), Random_Cell_In_Zone 0x4ECA50 54.60.
- Common finding: the TPoint3D Coord profile reproduces the original's out-of-line 0x41B630 ctor sites in the Techno and Infantry units too (as in Map, Scout1010). Moving those units (Techno 239 rows, Infantry 111) is untested. OWNER DECISION: not scheduled now (payoff rows are far from exact); recorded as the next layout-slot candidate.

## Scout1048 (2026-11-08, closed; 0 B; NOTES, keep/, ov/, ovt/ in build/class-work/Scout1048/)
- Infantry unit under the TPoint3D Coord profile: 169/169 sections identical (no row moves; the profile is free there). Tunnel_AI 0x5025C0 60.32 -> 61.13 natural (keep/c0m.cpp); Scout719's invented Tube_* helpers replaced by TibSun forms (ruling no longer needed); new guard RA2_COORD_COM_VALUE (Force_Immediate_Destination takes the COM coordinate via `operator COMCoordStruct()`) matches the tail. Left: inline budget at Distance (op- 0x4348F0 must stay out of line; 8 extra free call sites fix it, no natural source), Move_Coord ctor 0x41B630 out of line at both sites (breaks Start_Driver 0x504BC0 when shared), frame 0x78 vs 0x80.
- Techno unit measurement: the profile needs RA2_TPOINT3D_DIVIDE and Scout1046's ov1 headers; 5 rows move (0x6C3950 name only; AI 0x6C74C0 reorder; In_Range 0x6C4BB0, Draw_Post_Render 0x6C2C40, Draw_Pre_Render 0x6C3B30 size changes).

## Scout1047 (2026-11-08, closed; lab; NOTES, web.py, q.py in build/class-work/Scout1047/)
- Register-priority corpus (4,303 functions from accepted bodies): best rule 46% held out (85% of forced pairs); facts recorded in VC6_MATCHING_NOTES. Wait_For_Players 0x65C520 90.40: original i=esi, entry/house=edi, name=ebp, player=ebx (cached 1, `mov esi, ebx` initialises i); our i is coloured after name despite more refs, so a hidden web or a split. Untried: find a fifth web live in our drop loop (Count() reload, array base, hp); declare i outside the for.

## Scout1049 (2026-11-08, closed; 0 B; NOTES, w/ in build/class-work/Scout1049/)
- Wait_For_Players 0x65C520 90.40 -> 96.97 (w/wfp_9697.cpp, shape 100): `i--` in both Am_I_Master arms (merged by VC6 into one `dec esi` at the join; lab fact 1: merged uses still count) gives every callee-saved role; `player++, i++` in the for header. Left: scratch ties in the Destroy_Connection/Houses[house] block (our hp reuses the dying house register). OWNER NOTE: the both-arm `i--` needs a naturalness ruling before landing (check TibSun's Wait_For_Players arms first).
- Unchanged: Extract_At 0x4CF290 90.91, RadBeam Update_All 0x6354E0 79.45 (scratch registers only), Net2SetHouseAndColor 0x5BCCF0 86.25.

## Scout1051 (2026-11-08, closed; 0 B; Wait_For_Players 0x65C520 96.97 unchanged; NOTES, w/b0.cpp in build/class-work/Scout1051/)
- TibSun scenario.cpp:573 Wait_For_Players_To_Load has one `i--` after Destroy_Connection and no Am_I_Master branch (RA2-only); TibSun order with the master block after scores 95.96. The both-arm `i--` (96.97) has no source evidence. OWNER DECISION: not deliverable on score alone; resume with TibSun's order.
- Remaining miss is the eax/ecx/edx rotation: the original's second Players.Vector load reuses eax; ours rotates to ecx, shifting every later scratch. With the name/Debug_Printf section removed, the no-hp `Am_I_Master(Houses[house])` form gives the original's Destroy/Houses code exactly (probably the real shape). Draft has a duplicate declaration of Unknown_006FA120 to delete before any delivery.

## Scout1053 (2026-11-08, closed; 0 B; NOTES, keep/ in build/class-work/Scout1053/)
- UICmnds 0x6F7360 54.20 -> 56.17 (shape 98.72; keep/u_w3_5617.cpp), call pattern exact: two UICmnds.cpp functions missing from the population-4189 join lowered the budget (pending inline sites, Inline248). keep/m7610.cpp (0x6F7610 with the planned R-spec signature) and keep/m58e0.cpp (0x6F58E0, Add_Message in the player's colour; today an accepted seed in population-124) are byte-exact in 4189. Zero margin (`!= 0`, buffer position, by-reference list each flip site 2). Left: register roles (original zero=edi, list=ebp). Landing: R spec for 0x6F7610, take 0x6F58E0 over into 4189, body, check_plans over all of 4189.
- Egos 0x4B37C0 99.54: the two frame homes follow the reload order at the fade_y latch (Scout1039 rule); the original reloads in reverse definition order, ours puts frame first in every variant.

## Scout1055 (2026-11-08, closed; 0 B; UICmnds 0x6F7360 56.17 unchanged; NOTES, roles.py, rows.py, lab.py in build/class-work/Scout1055/)
- The planned landing fails even with an exact body: joining 0x6F58E0 into population-4189 makes sibling 0x6F6D00 inline it (95.53; the original calls it), and no natural 58E0 form or position changes that, while 0x6F7360 needs 58E0 present as a refused site. The unit's /Ob2 budget model is wrong somewhere 6D00 and 7360 share; 6D00 is exact today only because 58E0 is outside the unit. Next: UICmnds functions still outside 4189 (0x6F8A70, COMDATs 0x6F8A80/0x6F8B40/0x6F8B90) and a fuller natural 6D00. Registers: 25 census-preserving variants all give the same roles (two failed coalesces).
- OWNER DECISION: 0x6F7360 parked (four lanes); resume only with the missing-unit-members check.

## codex1 r1429 (2026-11-08, Sol/Astra boundary; LANDED Zone_Span 0x54F250 1,386 B + 6 NOP, 24743e8f0)
- Type-specific DynamicVectorClass<HashObject<unsigned,unsigned>>::Add in the accepted RadarEvent 0x63B5B0 growth form, guarded by RA2_MAP_ZONE_SPAN (flagged; evidenced by the identical accepted codegen). Validation ran on D: because the Windows C: drive filled; owner deleted the ended workers' gate outputs (codex2/codex3 build/check, ~54 GB): C: free 7.9 -> 61 GB.

## Scout1057 (2026-11-08, closed; 0 B; NOTES, cg3.py, ps.py in build/class-work/Scout1057/)
- No parked inline row has the 0x6F58E0 pattern (small same-unit function before the row, called by it, accepted elsewhere); eight joins tested, no score moved. Pass-6a instructions.jsonl drops code after operator new 0x782017 (treated as noreturn): use capstone on the bytes for call graphs. New fragile rows: 0x5FB270 and 0x5E5150 (population 4339) break when one declaration is added (added to LANE_BRIEF's fragile list).

## Scout1059 (2026-11-08, closed; 0 B; Techno unit (population-4332) on the TPoint3D profile; NOTES, keep/, ov4/, oh2/ in build/class-work/Scout1059/)
- Model P1 (profile + RA2_TPOINT3D_DIVIDE + RA2_TPOINT3D_DIFFERENCE; TibSun `class Coord : public TPoint3D<int>` with two ctors): every moved row re-made exact (Draw_Post_Render 0x6C2C40 keep/pa4.cpp via TibSun's `unknown_talk_techno_ac01c4 == this` and an @ref for the out-of-line /4 at 0x6D9770) except AI 0x6C74C0 at 99.44 (TPoint3D sum converted for the ParticleSystemClass argument evaluates the right operand first). Model P2 (own CoordStruct operator+, RA2_COORD_OWN_SUM): AI exact, Take_Damage re-rolled (keep/td3.cpp), but 0x6C2C40 99.91 from the declaration counter (bad at 0-4 extra declarations).
- Payoff: health bar 0x6C3F00 58.26 with matching calls; 0x6D0990 unchanged. MISSES_INDEX draft paths for several Techno rows point at wrong files (tool issue: path picked from a summary line).

## Scout1060 (2026-11-08, closed; Techno unit TPoint3D move frozen exact, NOT landed; d/r1, NOTES, keep/ in build/class-work/Scout1060/)
- Model P1 closes: population-4332 238/238 exact, whole-file exact on 08d041af3. AI 0x6C74C0 needed the ParticleSystemClass ctor 0x60AA70 position parameter as `TPoint3D<int> const &` under RA2_PARTICLE_SYSTEM_POINT3D (type hypothesis, flagged; TibSun's `Coord const &` still converts); Take_Damage 0x6CDC40 `TPoint3D<int> difference = a - b;`. Health bar 0x6C3F00 still 58.26.
- OWNER DECISION: the round adds no bytes and its payoff row is not exact, so under the bytes-first rule it is held (like Scout1036's OwnerDraw restructure) until a Techno row it unlocks lands with it.

## Scout1062 (2026-11-08, closed; 0 B; NOTES, keep/, rx.env in build/class-work/Scout1062/)
- Scout1060's Techno TPoint3D round unlocks no row (stays held): Area_Modify 0x6C5270 96.38, Evaluate_Object 0x6C5570 91.81, Laser 99.46, Fire_At 0x6CA890 99.14 (Scout955 F_9914_natural.cpp), Get_Z_Adjust 0x6CFEA0 81.20, 0x6D0990 70.83 unchanged under the profile; 0x6CD340 and Rock 0x6D5F40 drafts no longer compile. MISSES_INDEX draft/score errors: 0x6CA890 points at a lab file, 0x6D5F40 shows Area_Modify's score (real best 64.37).
- Health bar 0x6C3F00 mechanism: the original's eax read is TibSun's TPoint3D::operator/ inlined with its second ctor refused one level down; needs ~7 more pending inline sites after the half (Nop probes, diagnostic only). Natural plateau 58.26.

## Scout1063 (2026-11-08, closed; 0 B; NOTES, keep/ in build/class-work/Scout1063/)
- Fire_At 0x6CA890 99.14 -> 99.37 (keep/F_9937_random_double.cpp): Random_Direction's fmul order fixed with the accepted Veinhole AI 0x710250 Random_Double helper shape. Left: zadjust scratch registers at 0x11E1 and the inlined DynamicVectorClass::Add orientation at 0x170A (RA2_RADAR_ADD_THREADED fixes it but breaks 0x6C0CD0, 0x6C1F10, 0x6D6850, 0x6D9080). Area_Modify 0x6C5270 96.38 (site-4 Map[] argument scheduling), Evaluate_Object 0x6C5570 91.81 unchanged.
- OWNER DECISION: no tree-wide Add form change without evidence; the Add orientation question goes to a corpus lab (Scout1065).

## Scout1064 (2026-11-08, closed; LANDED 4f17146fb + 343910893 (renames, no bytes) + 3ee6ad5d6 (native))
- 29 of 30 shared signature mismatches fixed byte-neutrally for the native link (owner full build exact). Held: 0x49CFD0 DisplayClass::unknown_slot32 -> (CCINIClass &) moves Print_CRCs 0x62A360 and SidebarClass 0x6809F0 (needs a natural Print_CRCs re-roll; header copy at build/class-work/Scout1064/d/held/). Flags (casts under the 2026-11-05 rulings, an unused WOL::User * parameter on 0x74D7D0) in d/r1/README. Native: wrong ctor/dtor suffix alias removed (~UnknownArtData had been bound to the free-all-art function).

## Scout1065 (2026-11-08, closed; lab; NOTES, lab/, corpus.py, popvar.py in build/class-work/Scout1065/)
- Add orientation mechanism recorded in VC6_MATCHING_NOTES. Fire_At 0x6CA890 stays 99.37: its site is L in ours, G in the original, and no natural count change flips it (only deleting ~15 sub-blocks). The generic Add is right for 438/440 functions; RA2_RADAR_ADD_THREADED 393/440, VECTOR_ADD_NAMED_LENGTH 196/440.

## Scout1067 (2026-11-08, closed; 0 B; NOTES, w/ in build/class-work/Scout1067/)
- Ranks 31-60 left four eligible rows. SpotLight One_Time 0x5DD760 37.01 -> 61.54 (copy-initialised `Rect source = Rect(0, 2 * j, 255, 1);` in both copy loops; needs a One_Time declaration in spot_light.hpp; register priority left). Tunnel_AI 0x6FAA30 50.39 -> 58.99 (TibSun `if (finished)` tail and Snap_To_8 form; Move_Coord takes CoordStruct by value; left: out-of-line 0x41B630/0x4348F0 sites, frame 0x90 vs 0x70). Spark AI 0x609540 66.45 unchanged. MISSES_INDEX best scores were wrong for both (index picked another row's score from a summary line): One_Time real prior 55.83, Tunnel_AI 50.39.
- Tool issue to fix: misses_index.py attributes scores and drafts from multi-row summary lines to the wrong row (Scout1059/1062/1067 all hit it).

## Scout1070 (2026-11-08, closed; 0 B; NOTES, cmp.py, c/ in build/class-work/Scout1070/)
- Rows that rose after the index fix: Draw_Sonic 0x7225B0 (real 40.47, draft Scout1004 keep/sonic_t4.cpp), Damage_Train_Bridge 0x5539B0 (76.60; its draft had been shown on 0x559000 too), Reduce_Tiberium 0x475DB0, Draw_Placement_Cursor 0x473F20, Net2SetHouseAndColor 0x5BCCF0, RadBeam 0x635C30.
- Draw_Placement_Cursor 0x473F20 (832 B): exact with RA2_TACTICAL_PLACEMENT + RA2_CELL_OCCUPIER together with TibSun Find_Object fo2, Cell_Object lp3, Preview pc1, but Closest_Free_Spot 0x4764B0 drops to 68.24 (cheaper Find_Object inlines at its second Get_Gate site). The real Get_Gate is accepted row 0x476750; HEAD's Closest_Free_Spot carries a duplicate file-local inline (calling the real one, c/cf3.cpp, is exact with HEAD's Find_Object). 1-3 extra pending inline sites after Get_Gate site 2 would close it; none natural found yet. Landing would need a rename unknown_476750 -> BuildingClass *Get_Gate() const.
- Reduce_Tiberium 0x475DB0 76.24 (Union result/join register sharing); 0x5BCCF0 86.25 is a split web (country spilled at entry, reloaded into ebp after the loop).

## Scout1071 (2026-11-08, closed; 0 B; NOTES, c/, ov/ in build/class-work/Scout1071/)
- Draw_Placement_Cursor 0x473F20: no Find_Object form serves both the cursor and Closest_Free_Spot 0x4764B0 (the cursor's budget at the call is lower than Closest's site-2 budget). Closest needs ~30 IL of real charged work before Get_Gate site 1 (Spot_Index +30 IL works, Get_Gate +16 works), or extra pending sites after site 2; no natural form found (TibSun/YR text has the same shape). Get_Gate rename (unknown_476750 -> BuildingClass *Get_Gate() const) simulated: safe, Closest exact with HEAD Find_Object; spec details in NOTES (not written: renames land only with bytes).
- OWNER DECISION: parked; resume only with a real charged helper or site in Closest.

## Scout1073 (2026-11-08, closed; 0 B; NOTES, w/ in build/class-work/Scout1073/)
- Net2SetHouseAndColor 0x5BCCF0 86.25 parked: a one-use weight tie between name and country (not count-driven); lab forms give the whole allocation but drop or move real code (declaring `entry = slots[slot]` before the second Find reaches 97.76 with the entry load early). Reduce_Tiberium 0x475DB0 76.24 parked: the surrounding code decides the Union result's colouring order (Reduce_Wall 0x475FE0 has the same Union text and is exact). RadBeam 0x635C30 not worked (scheduler).

## Scout1074 (2026-11-08, closed; LANDED StripClass draw 0x67F800 2,741 B + 16 B table; NOTES in build/class-work/Scout1074/)
- Mechanism recorded in VC6_MATCHING_NOTES (named constant local). Misses: Mouse_Left_Up 0x49B0F0 61.75 (original merges identical switch blocks), OwnerDraw 0x5E8130 49.20 and 0x5E8720 48.71 (caller inline budget; 0x5E8720 needs body_bytes 1136), Sidebar AI 0x67DC90 skipped. 0x68CCE0 99.37 (one swapped reload at the outer-loop exit).

## Scout1075 (2026-11-08, closed; 0 B; NOTES, keep/ in build/class-work/Scout1075/)
- Pixel_To_Cell 0x6A6BD0 55.19 -> 79.35 (keep/ptc_q4_7935.cpp, call list exact; needs the twin operator form, copy-initialised topcoord and `tmp = coord; tmp.X &= 255; tmp.Y &= 255;` together). Set_Cursor_Pos 0x4994D0 78.48 now in natural source (register rotation left). Beacon Place 0x42E370 87.04, Read_Text_File 0x6F9790 82.14, One_Time 0x5DD760 61.54, darken bevel 0x5FE9B0 22.54 unchanged.

## Scout1077 (2026-11-08, closed; 0 B; NOTES, keep/ in build/class-work/Scout1077/)
- The named-constant lever reaches only 0x67F800. Sidebar slot 54 0x67E210 99.04 (rows-sum tree order at the else arm; ternary forms give the tree but swap eax/edx function-wide, 91.08, keep/s6a.cpp), slot 34 0x6819A0 98.22 (same rows-sum puzzle), UnVQ1_4x2_Table 0x70C0A0 75.95 (`mov ebp,2` hoist is a use-count threshold; no single TibSun arm causes it) parked.

## Scout1078 (2026-11-08, closed; 0 B; Pixel_To_Cell 0x6A6BD0 79.35 -> 93.70, shape 98.90, 365/365 instructions, call list and frame exact; keep/ptc_xy1_9370.cpp, s.sh, NOTES in build/class-work/Scout1078/)
- TibSun forms together: bridge statements inline (no Bridge_Edges helper), TibSun Coord_Fraction, `Cell_Coord(...) - CoordStruct(128,128,0)`, `top.Y += 30*h/-2` (new note), operator-form xy. Inline budget at the second Coord_To_Pixel measured (must stay < 102). Left: one zero register held in esi across the first Coord_To_Pixel, and the Cell copy registers in three returns (likely one allocation cause).

## Scout1085 (2026-11-08, closed; 0 B; NOTES, ion/, w/ in build/class-work/Scout1085/)
- IonBlast One_Time 0x521A90 89.61/94.19: one scratch-cursor shift from `row` (VC6 allocates mirror before row; the original row first with mirror still computed after the stores); ~20 natural forms flat. Wait_For_Players 0x65C520: TibSun order with no-hp form 91.92 (w/wfp_t0_9192.cpp; all callee-saved roles right; second Players.Vector load in ecx, dec placement). Exact needs both more weight on i and two hidden cursor steps; only the ruled-out both-arm i-- supplies the first. Parked pending a new mechanism for loop-variable weight.

## Scout1084 (2026-11-08, closed; 0 B; Sidebar slot 54 0x67E210 99.04 unchanged; NOTES, keep/D1.cpp in build/class-work/Scout1084/)
- Likely original shape: the hide branch is `Column[unknown_4ed8].Deactivate();` (TibSun Activate/Deactivate pair), inlining 0x67E9A0 -> 0x6820F0 -> 0x6820A0, byte-identical to s0 (99.04). The miss is a context effect: at the hide site ebx/edi are free so VC6 puts abcd64 in a free callee-saved register and subtracts it first; in 0x67CF80 and 0x67F800 every callee-saved register is busy at the sum. Next: truncation bisection of 0x67F800 to find what keeps abcd64 out of a free callee-saved register. Population is now 4357 (anchor 0x67F7C0); slot 34 defines Max_Visible_Cameos.

## Scout1086 (2026-11-08, closed; lab; NOTES, lab/, corp*.py in build/class-work/Scout1086/)
- Scratch-cursor rule recorded in VC6_MATCHING_NOTES. Wait_For_Players 0x65C520 stays 91.92 (natural): V2 stays in ecx in ~30 natural variants; next is a Players.Vector second use removed after allocation (cross-jumped duplicate in an RA2-only arm).

## Scout1087 (2026-11-08, closed; 0 B; Sidebar slot 54 0x67E210 99.04; NOTES, keep/D1.cpp, keep/AT.cpp, lab/ in build/class-work/Scout1087/)
- Cause proven in the lab: the hide site's subtraction order depends on the number of named locals declared in the function plus the locals of inline expansions before the site (D1 + 15-18 dead locals is byte-exact; +19/20 flips the next site). Own locals, `StripClass &current`, `Activate_Tab(...)` and helpers inlined before the site count; later expansions, globals, calls, padding and file-scope declarations do not. The original has ~15 more counted locals before the hide site than D1; no natural source found (untested: show-branch inline helpers whose locals fold away). Same family as Scout1065's Add-orientation count.

## Scout1088 (2026-11-08, closed; LANDED RadBeam Update_All 0x6354E0 459 B (8a57ab050); NOTES, keep/ in build/class-work/Scout1088/)
- Closed with the scratch-cursor rule: `int total = RadBeamList::Array.Count();` read once and used by both loops (a two-use value takes first-free). OWNER DECISION: the accepted 0x635E00 is rewritten from `return ++unknown_6c >= Period;` to `unknown_6c++; return unknown_6c >= Period;` (TibSun's shape; same bytes for that row, keeps it out of line in Update_All as in the original); accepted as evidenced by TibSun although the YR twin uses `++`.
- IonBlast One_Time 89.61 (row's register does not follow the cursor), Fire_At 0x6CA890 99.37 (0x11E1 = fire_coord.Y first-free in the original; best partial 95.47; the 0x170A Add orientation still blocks).

## Scout1090 (2026-11-08, closed; 0 B; NOTES, keep/ in build/class-work/Scout1090/)
- Only two rows fit the scratch-only filter. Evaluate_Object 0x6C5570 91.81: the single 0x40 `method&` site decides the method web (replacing just that read with a global gives loose 99.89, shape 100); no natural form keeps the 0x901 test out of the web. Area_Modify 0x6C5270 96.38: probes alias the Cell const & loads; site-4 order recorded.

## Scout1093 (2026-11-08, closed; 0 B; NOTES, keep/ in build/class-work/Scout1093/)
- Beacon Place 0x42E370 87.04 -> 92.94 (keep/beacon_bf4_9294.cpp, shape 99.63): `bool full` flag set in the `slot == -1` arm and tested after the if/else (Scout989 jump threading) puts the found arm after the player ret; left: the break path re-tests `cmp eax,3`; fully threaded forms recolour (this in esi vs the original's ebp). Evaluate_Object 91.81, Fire_At 99.37, Set_Cursor_Pos 78.48, CacheBMP 85.14 unchanged.

## Scout1095 (2026-11-08, 0 B; NOTES and keep/ in build/class-work/Scout1095/)
- Area_Modify 0x6C5270 96.38 (am0): site 4 cell reload lands in eax after the X store; original reloads into ecx first and builds Y as `mov ax,di; add ax,[ecx+2]`.
- Damage_Low_Bridge family 0x55DEF0/0x55E410/0x55F020/0x55F540 98.73: first inlined Union third compare, original computes rect2 sum first. Unused locals (1-32) change nothing; 5+ initialised dead locals inline the second Union.
- Do_Chrono_Reinforcements 0x63A880 88.45 (ch2; index 94.67 was pre-SP3): original keeps zero in eax across the loop, which needs a single latch; single-latch ch0 swaps esi/edi (83.71).
- 0x5E9410 99.79 (e9_k111A): one eax/ecx step in `height != old_height`.

## Scout1096 (2026-11-08, 0 B; NOTES and keep/ in build/class-work/Scout1096/)
- Colouring-time-block sweep. Lab probe `if (zz1) zz2 = 1;` locates where one vanishing block flips colours; only duplicated tails merged after colouring vanish (jump threading runs before colouring).
- Net2SetHouseAndColor 0x5BCCF0 86.25: flip zones after the slot loop / in its break arm; `if (i < 8) slot = i;` form gets all registers but keeps `cmp ebx,8; jge` (91.85).
- Do_Chrono_Reinforcements 0x63A880 88.45: RA2_SHIP_MOVE_TO_VALUE macro not needed (keep/chrono_zm2_8845_nomacro.cpp); one extra zero use after `int tries = 0;` gives loose 99.90 (lab).
- Bounce AI 0x4370E0 99.77: flip window between `double elasticity` and the gravity line has no if.

## Scout1097 (2026-11-08, 0 B; NOTES and keep/ in build/class-work/Scout1097/)
- StripClass draw 0x67F800 91.18 (keep/strip_67f800_s0_9118.cpp): VC6 rewrites `row*2 + ID*60` as `(row + ID*30)*2`; only `int slot = row*2;` in the row loop stops it (89.18) but slot is hoisted. Dead IL padding is flat (not IL-gated).
- Shrapnel 0x462C50 now 76.03 at HEAD (recorded 88.69: metric or header drift unexplained): frame 0xB0 vs 0xA8, original shares slot 0x4C between the first-loop Cell copy and the inlined Create_Bullet spill.
- MISSES_INDEX 0x52C230 81.25 is Preview_Tile's score; Draw_Tile is 49.64.

## Scout1099 (2026-11-08, 0 B; NOTES and keep/ in build/class-work/Scout1099/)
- Get_Z_Adjust 0x6CFEA0 81.20 -> 91.41 (keep/zA_9141.cpp): rock return as a flag (new note). Left: one scratch-rotation step from the first loop's `return zadjust - 1` (target's own copy in edx), the -2 return and single ramp2 return follow from it; `behind` Cell sum operand order is a tie-break.
- Walk 0x71E220 57.72 -> 74.48 (keep/walk_W5f_7448_float_angle.cpp, Scout905 W5 base): `float angle` removes `and esp,-8` (new note). Left: frame 0x54 vs 0x38, CoordStruct ctor 0x41B630 inlined at the first Adjacent_Coord site (target calls it), 0xd4-0x13e +0x480/+0x48 virtual call order.

## Scout1101 (2026-11-08, 0 B; NOTES, keep/, bin/ in build/class-work/Scout1101/)
- Walk 0x71E220 74.48 -> 89.52 (keep/walk_n1_8952.cpp): frame 0x38 exact via TibSun `if (dir == 8) {tube} else {...}` (by-address `cell` live over its block); LinkedTo passed to slot19/slot46 (slot46 param is likely TechnoClass*: needs a declaration spec); slot93(2); one shared IsNewNavCom store. Left: CoordStruct ctor 0x41B630 out of line at first Adjacent site (likely UnknownVector3 = TPoint3D<int> header identity), two vtable-load rotations, first_pass/tail store scheduling, one tail merge.
- Get_Z_Adjust 0x6CFEA0 91.41 unchanged: target keeps loop1's return as its own copy; `goto done` from dir-else fixes it (diag 91.08) but shifts the cptr arms.

## Scout1104 (2026-11-08, 0 B body; slot 46 TechnoClass * spec landed; NOTES and keep/ in build/class-work/Scout1104/)
- Walk 0x71E220 89.52 -> 89.83 (keep/walk_best_8983.cpp). CoordStruct/TPoint3D<int> ctor 0x41B630 mechanism: TibSun `coord + AdjacentPoint[dir & 7]` as a TPoint3D `operator+(TPoint2D<T> const&)` (keep/ovl1/shared/coord.hpp) plus one more inline call site after site 1 (TibSun `Map[...].Land_Type() != 10`, accessor under RA2_SHIP_CELL_ACCESSORS) moves site 1 out of line, exact at 0x6dc-0x737/0x43f-0x474 (keep/walk_site1_G4_8727.cpp). Needs table 0x851AC0 typed as TibSun Point2D (data rename across Hover/Jumpjet/Object/Building). Then left: one `&unknown_1c` CSE web runs 0x41-0xa71 in ours (target splits it; esi/edi swapped throughout), no-destination arm copy at 0xe37, vptr rotations 0x12c/0x10b6, first_pass stores.

## Scout1106 (2026-11-09, 0 B; NOTES and keep/ in build/class-work/Scout1106/)
- Walk 0x71E220 stays 89.83 (parked; 9 lanes). Point2D table prerequisite not byte-neutral: retyping 0x851AC0 as TPoint2D<int> moves Print_CRCs (restored only by +2/+3 declarations, none natural); deriving UnknownFacingOffset from TPoint2D<int> moves 0x4F1190. The long `&unknown_1c` web appears exactly when site 1 is out of line; the target has both, so the site-2 copy (X/Y/Z into ecx/edx/edi before the table add) is the open mechanism.

## Scout1112 (2026-11-09, 0 B; NOTES and d/r1 in build/class-work/Scout1112/)
- Explosion_Damage 0x47E2C0 stays 97.92: frame slots 0x20/0x24 tie exactly ({m, j} vs {rings, &damage, Fetch_CellID temps, fild spill}); ~10 local-type/scope variants flat or worse.
- Single declaration spec (d/r1, TechnoClass * source, bool last arg) held: the anim.hpp redeclaration drops Print_CRCs' declaration counter by 2 (+0x638 latch reload swap). OWNER DECISION: not landed; exact means exact. Print_CRCs/0x4F1190 counter sensitivity now blocks Scout1100/1106/1109/1110/1112 header items.

## Scout1118 (2026-11-09, 0 B; calibration tables in build/class-work/Scout1118/)
- Declaration-count hypothesis tested and false for 0x5E9410, Bounce AI 0x4370E0, Damage_Low_Bridge 0x55DEF0 (and twins), Area_Modify 0x6C5270, Explosion_Damage 0x47E2C0, Net2SetHouseAndColor 0x5BCCF0, Get_Z_Adjust 0x6CFEA0: flat across 64 before-function and 21 line-1 probe counts (Print_CRCs control flips). Their residues are body-level weight/cursor ties.

## Scout1123 (2026-11-09, 0 B; NOTES, keep/, probe.py/burn.py in build/class-work/Scout1123/)
- Smoke AI 0x60BB70 37.95 -> 49.78 (keep/smoke_4978_v15.cpp, shape 93.49): Is_Foot-style flag helper (`unsigned char flag = p->AbstractFlags.IsObject; return flag != 0;`) reproduces the stored-then-dead [esp+0x13] byte (Cell351 candidate). Add 0x60D050 placement is an /Ob2 budget effect (root 1960, 1792 before the first spawn; probe.py/burn.py measure it). Left: `this` spilled to [esp+0x14] at entry in the original. Native draft 0x60BB70 should take this text.
- AlphaShapeClass::Draw_In_Area 0x41F1C0 41.92 unchanged: original frame 8 B larger (two 8-byte frame objects), FrameCount cached, Height stored on both paths; lead `r1 += TacticalRect.Top_Left()`.

## Scout1124 (2026-11-09, 0 B; NOTES, keep/, ca.sh/ad.sh in build/class-work/Scout1124/)
- Sidebar Select_Tab system (population-4392): Add 0x67C530 72.12 -> 75.53 and CA50 0x67CA50 59.51 -> 66.67 natural-only; both reach 100.00 with two /Ob2 size pads (not deliverable). Natural pieces: Select_Tab 0x67D990 writes out Activate_Tab's body (YR SetTab 0x6A7590 shape, byte-exact standalone), C850 compares against Unknown_006820F0(), CA50 does its own strip-search loop. Open: Select_Tab needs ~149-166 /Ob2 units (written-out form is 130); F0 0x6820F0 needs > 40 units while keeping `this->A0()` (`Map.` form is 42 but loads `mov ecx, Map`).

## Scout1127 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1127/)
- Smoke AI 0x60BB70 49.78 -> 54.23 (keep/smoke_5423_m6.cpp, no Spread helper): TibSun third block with a held `Random2Class &random` reference, loop spreads written out (`Random()()` and `Random() % 6` mix), `CoordStruct const &coord` reads. Left: register priority (original reads x/y/z via `lea edx,[esi+0x88]`, x edi, y ebp, Z stored into a 12-byte temp sharing Center_Coord's slot, `this` spilled to [esp+0x14]). Native draft should take this text.
- Draw_In_Area 0x41F1C0 41.92: extra 8 B is one dead 8-byte object (dx slot at 0x90); r1.Y kept as a scalar at 0x54; TibSun `r1 += Top_Left()` identical. Next: an inline taking a Point2D temporary as `this`.

## Scout1129 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1129/)
- Only 17 rows untouched since before 11-07; all blocked (WinMain 0x68E280 needs SEH acceptance support; XSurface/DSurface parked; CRT; codex1 range; 0x4BBAF0 10 tries) or tiny.
- Compute_Zone_Connections 0x54FDA0 60.63 -> 62.12 (keep/czc_r1_6212.cpp): shared `index != -1 && _bridge_subtiles2[index] == SubTile` test reproduces the cross-jumped arm. Left: cptr must win ebp (one extra cptr use in the walk gives 83.37 in lab); lead: TibSun's `const` In_Radar (header change, Map-wide rescore).
- Projectile_Motion 0x593870 tie 1 is emission order: a named `float sq` in TVelocity3D::Speed moves `sub esp,8` but the FP pops follow (98.91).

## Scout1128 (2026-11-09, 0 B; NOTES, keep/, tools in build/class-work/Scout1128/; Sidebar unit now population-4410)
- Sidebar AI 0x67DC90 62.90 -> 91.11 (keep/ai_9111.cpp, calls 22/22): direct Voc_Play, strip Page(false/true) for the scroll buttons, TibSun `xy - Point2D(...)`. Left: visible-rows value term-first in the original (18/26 subtracted before abcd64; two unmerged copies).
- StripClass::Recalc 0x6802D0 30.30 -> 37.12 (keep/rc1.cpp; needs TibSun BuildType ctor/operators in sidebar.hpp, unprobed). Blocker: original inlines CA50 0x67CA50, ours measures 193-196 IL above the ~175 auto-inline cap; with CA50 inline (diag) 59.13 and calls 26/26.
- VC6 lab: a non-inline function is never auto-inlined above ~174-180 IL units (27 global stores inline, 28 do not).

## Scout1130 (2026-11-09; SEH acceptance support landed; NOTES, w/wm2.cpp, dc.sh/join.sh in build/class-work/Scout1130/)
- WinMain 0x68E280 (10,080 B) 25.98 -> 49.19 (w/wm2.cpp; 3976 vs 2887 insns). RegisterClasses written in place (VC6 will not expand a separate one), 74 REGISTER_CLASS lines in w/regs.inc. Left: about a third undrafted (video-mode loop, surfaces/buffers/mouse/CD/options, shutdown, `__except` body, the a4168c branch); original calls DynamicVectorClass<unsigned long>::Add 0x698620 and INIClass() 0x51AD50 out of line (likely the /Ob2 caller budget; SEH is not the cause). Plan needs body_bytes 10080 plus bound_evidence, retiring split rows 0x68FEE0/0x690891/0x69089E, `@ref $T=007ab990` and `@ref __except_handler3=007852d4`; RA2_IUNKNOWN_PTR_LIFETIME at line 1 of the joined unit.

## Scout1131 (2026-11-09, 0 B; NOTES, keep/, kscan.sh/bis.sh in build/class-work/Scout1131/)
- Sidebar AI 0x67DC90 byte-exact (keep/ai_x2_exact.cpp; scroll-down names `StripClass &strip` and writes Page out with the rows as a ternary; provisional naming local). Mechanism: the inlined 0x6820A0 copies come out term-first only when AI's own text references unknown_abcd64. Blocked: with AI in the unit, fragile 0x6809F0 misses (+0x43D reload swap); exact only for +14..+27 or -8..-13 counted declarations before Action line 89. Lead: land with slot 54 0x67E210 (99.04, reportedly needs ~15-18 more counted symbols) or an honest header cleanup, measured together.

## Scout1132 (2026-11-09, 0 B; NOTES, w/wm8.cpp, tools in build/class-work/Scout1132/)
- WinMain 0x68E280 49.19 -> 89.78 (w/wm8.cpp, shape 99.84, 2887/2887 insns). Fully drafted. Key: TibSun RegisterClasses() is a separate inline function above WinMain (`if (RegisterClasses()) exit(1);`); its divided /Ob2 budget refuses the 75 Add calls (57.5 -> 81.9). Init_Keys() also a separate inline. Left: INIClass() 0x51AD50 still expands inside Init_Keys (needs ~1000-1600 IL more charged before it; forced out gives 91.9 diag), frame 0xdf4 vs 0xe0c (block/slot sharing; original slot list in NOTES). Landing needs KeyboardClass in keyboard.hpp, Is_WinNT4 in windows_version.hpp, externs for 0x7CE008/0x8523E8/0xA41664/0xA4168C.

## Scout1135 (2026-11-09, 0 B; NOTES, w/wm9.cpp, lab/bk.sh in build/class-work/Scout1135/)
- WinMain 0x68E280 89.78 -> 90.41 (w/wm9.cpp, standalone): TibSun names in RegisterClasses, `retval`; top-level and RegisterClasses slots now at the original's offsets (new VC6 note: SEH frames sort by name hash). Left: if-block slots (original has hidden bucket-0 locals after `options` and differently named or scoped rects; 0x70/0x3c gaps are named locals, not temporaries) and INIClass() 0x51AD50 inline in Init_Keys (needs ~1000-1600 IL natural charge before it or ~14 pending sites after).

## Scout1137 (2026-11-09, 0 B; NOTES, w/wm10.cpp, hash/bh.py in build/class-work/Scout1137/)
- WinMain 0x68E280 stays 90.41 (w/wm10.cpp; DestNet block at the original's offsets with `netnum`/`netnode`/`i`). SEH name hash solved (VC6 note). If-block: original's block is 0x100 B vs ours 0x50 and its temp group holds only IPX + 4, so ~0xa0 of our temps (window-Rect, ABuffer/ZBuffer, `new` statements) are named if-block storage in the original; identity unknown (TibSun names cannot give the order). INIClass() 0x51AD50 unchanged.

## Scout1136 (2026-11-09, 0 B; NOTES, keep/, sz.sh/spend.py/ws.py/grid.py in build/class-work/Scout1136/; Sidebar unit now population-4411)
- Recalc 0x6802D0: CA50 under the inline cap is the YR FS-call form (`int first = Unknown_00681980();`, 148-152 IL); with it Recalc has the original's call sequence (59.13 in world W2), but FS's ~70 IL charge breaks CA50/Add/AI. 84-world grid: a consistent world needs a natural C850 of about 142 IL or less (padded diag confirms), or a lower AI budget.
- Slot 54 0x67E210 stays 99.04: only top-level locals before the tie count toward Action's window (flip at +8).

## Scout1139 (2026-11-09, 0 B; NOTES, w/wm11.cpp, ov/ in build/class-work/Scout1139/)
- WinMain 0x68E280 90.41 -> 97.75 with two diagnostic pads (not deliverable). Frame solved in structure: DestNet in an inline Read_Destination_Network(), window rects named in their branch blocks, surface rects in their own block, S1 names ordered by bucket, Mix/Mouse `new` in inline Init_Language()/Init_Mouse() (provisional helpers). Left: pad_a (0xc nested bytes before the surface block), pad_b (4 bytes between DestNet `x` and the IPX temp), INIClass() needs ~2 more natural inline sites after Init_Keys (TibSun CDList.Get_First_CD_Drive() is one), then the `mov edi,[config]` reload (TibSun `ABufferPtr->Set_Scroll(0x8000)` fixes it but is fragile).

## Scout1140 (2026-11-09, 0 B; NOTES, keep/, ov/, ks2.py/szb.sh in build/class-work/Scout1140/)
- Sidebar population-4411: budget-consistent natural world W3 found (FS-call CA50, C850 IL 158, Select_Tab with button refs, C910 `int first = Unknown_00681980();` nested, AI unbraced with one `int index`, A0 unbraced); all rows exact except the fragile pair (windows need re-measuring once Recalc exists).
- Recalc 0x6802D0 37.12 -> 62.52 (keep/rc_r1.cpp in W3 + ov/ BuildType overlay): TibSun `int max_visible = Map.Unknown_006820F0();` fixes the rows order. Left: original calls UnknownStage() 0x682520 per vector-new element (needs 3-4 more natural inline sites after the new; `last.Stage.Set_Stage(0)` is one), then frame slots and registers.

## Scout1141 (2026-11-09, 0 B; NOTES, w/wm12.cpp, ov/, lab/ in build/class-work/Scout1141/)
- WinMain 0x68E280 97.75 -> 98.98 (w/wm12.cpp, still has diagnostic pad_a). pad_b solved from RA1 STARTUP.CPP's DestNet locals (`net_ptr`, `found`, `net`/`node`, `x`). INIClass() now out of line via WinVersion.Is_WinNTx(), CD::Get_Required_CD(), CDList.Get_First_CD_Drive(), ABufferPtr->Set_Scroll(0x8000) and a speculative empty inline ~WolRegistryOptions(). Frame 8 B over at the bottom; SEH cost rule: a member inline call costs a 4-byte bottom slot per non-constant argument, non-constant `this`, or return value passed as an argument (free/static inlines cost nothing). The `mov edi,[cfile]` reload is a declaration-count tie (7/64 good), read from check_plans once exact. Lab: everything else gives 100.00.

## Scout1143 (2026-11-09, 0 B; NOTES, keep/, kp.py/kp2.py in build/class-work/Scout1143/) - Sidebar Recalc parked
- Recalc 0x6802D0 best 62.52 natural (63.03 with lab sites): `int last = BuildableCount - 1;` reset block byte-exact; refusing UnknownStage() 0x682520 at the vector new needs 3 more inline sites under the TibSun/YR `Timer(0)` stage ctor overlay (ovB) or ~40 IL less; none natural found. Even then Action 0x6809F0's window moves (+24 declarations). Parked after 1128/1131/1136/1140/1143.

## Scout1144 (2026-11-09, HELD round d/r1 in build/class-work/Scout1144/)
- WinMain 0x68E280 exact in population-3021 (23/23, body_bytes 10076 + frozen pad). Surface block's three named ints (sidebar_width, screen_height, width) close the frame (YR gamemd 0x6BB9A0 has the same extra 0xc); catalog names on local declarations fixed the edi reload. Held: the unevidenced inline `~WolRegistryOptions() {}` (the site that keeps INIClass() out of line) moves fragile Print_CRCs 0x62A360 (99.97 at +0x9A8). OWNER DECISION: no unit-guarded steering; next lane finds an evidenced site in Startup.CPP or a natural Print_CRCs re-roll that holds with the dtor. Split rows 0x68FEE0/0x690891/0x69089E are false_rows entries to drop at landing.

## Scout1145 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1145/)
- Get_Z_Adjust 0x6CFEA0 91.41 -> 99.59 (keep/zA_r1c_9959.cpp): ramp2 return behind a flag (`bool ramp`), iso-none arm `iptr = ...; subtile = 0;`, overshadow test as an early return. Left: 2 instructions, X operand order of the cell sums at the ahead/behind sites (local-symbol numbering tie; header counts and period-8 local probes never hit). Native draft can take this text.
- Smoke AI 0x60BB70 stays 54.23: target spills `this` and the loop index only in the NextParticle region; 36-way coord form grid flat.

## Scout1148 (2026-11-09, 0 B; NOTES, w/, h3/, lab/ in build/class-work/Scout1148/)
- BulletClass::AI 0x45F710 stays 87.78 (Scout950 z2 rebased; h0d is the better native text). YR twin gamemd 0x4666E0 matches apart from the ROT branch. Budget measured: the ballistic block needs a remaining /Ob2 budget of ~44-88 (ours ~6,650 at AI level), so the original has one more nesting level above it; no natural source found. No depth limit on auto-inlining (lab: depth 3 expands). Rebased h3/shared/bullet.hpp overlay.
- Mech 0x5919A0: YR twin gamemd 0x5B01C0 is instruction-identical after masking constants; not iterated (resume Scout970 keep/mech_r1_8822_natural.cpp).

## Scout1151 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1151/)
- Mech 0x5919A0 stays 88.22 but the draft is now clean (keep/mech_s2_8822_clean.cpp: rebased to HEAD names, static inline Step_Along instead of a bare scope; better native text). YR twin 0x5B01C0 is identical in mnemonics, offsets and registers, so it adds nothing. Left: frame packing (target keeps temp group C at 0x44 separate from the angle slot D; candidate: escaped `visual_cell` conflicting with D, untested) and one scratch-cursor step at 0x1539 and the 57a tail.

## Scout1152 (2026-11-09, 0 B; NOTES, keep/, sc.sh in build/class-work/Scout1152/)
- Draw_Tile 0x52C230 49.64 -> 51.29 (keep/draw_tile_w4_5129.cpp; better native text): TibSun IsoBlitState with HalfbrightMask as an unsigned short member at +0x68 (struct no longer pack(1)), walk loop `for (; cell_variation != 0; --cell_variation)`. YR twin 0x547CF0 identical but for four field offsets. Main residue is one allocation choice (`image` vs ZBufferPtr for ebp); diag dropping `&& record->IsHasZData` gives 54.20. Landing needs a rename for caller CellClass 0x4754B0 and a guarded shared IsoTile header.

## Scout1154/1155 (2026-11-09; NOTES and keep/ in build/class-work/Scout1154/ and Scout1155/)
- Exit_Object 0x440520 stays 92.27: refinery (k16/24) and B62 (k48/56) windows never meet, also with an early inline helper; needs a different mechanism.
- Egos 0x4B37C0 99.54 and MapClass 0x569320 99.49 are not count windows.
- Damage_Low_Bridge family 98.73 and Place_Tiberium 0x47C3A0 98.91: Union tie is not a count tie (inline budget has no slack: dead locals inside helpers change code). Parked.
- Sidebar slot 54 0x67E210 99.04: exact at +9..13 local symbols before the tie; Action 0x6809F0 tolerates only 0-4 (or 28-68) unit-counter shift. Calls to existing helpers (`Activate_Tab(unknown_4ed8);`, code-identical) count for slot 54 only; four more such forms needed.
- Per_Cell_Process 0x500AA0 86.18 natural refreshed for HEAD (keep/pc4.cpp); reference-weight margin, not a count tie.

## Scout1157 (2026-11-09, 0 B; NOTES, keep/, yr/ in build/class-work/Scout1157/)
- Damage_High_Bridge 0x559000 56.15 -> 91.17 (keep/high_rt_pa_9117.cpp): earlier drafts had a semantic bug, the original returns TRUE after a middle span collapses (TibSun too; Train 0x5539B0 falls through). Scout953's per-case full-tail switch form plus `return(true)` reproduces registers, frame and tails. Left: the m2 block's DynamicVectorClass dtor inlines Clear 0x42CFB0 (original calls it); needs 3-6 natural inline sites after it or ~170 IL less budget (lab with empty sites: 100.00).
- Damage_Train_Bridge 0x5539B0 stays 76.60 (Scout957 h4v); lab residue is frame slots (ittype vs the dead `cell` arg slot). YR twins 0x576BA0/0x571490 identical.

## Scout1159/1160 (2026-11-09; NOTES in build/class-work/Scout1159/ and Scout1160/)
- Landed: BuildingClass Captured 0x444660 (Scout1159 r1; Update_Anim_Appearance calls Tinted_Brightness 0x4521E0 as the YR twin does, TibSun contact-loop order). Cloak generator members guarded by RA2_BUILDING_CLOAK_GENERATOR (same pattern as RA2_CELL_SET_CELLID).
- Tactical::Render 0x6A45A0 stays 64.69: same 57 calls as the original; whole-function allocation (original re-indexes Supers[i]/Houses[i], never caches Frame, keeps fullredraw on the stack).
- Draw_Voxel 0x6FF690 86.76 -> 99.44 (keep/dv_b1_9926.cpp): YR twin text (ra2-decomp Unit_Draw_Voxel), Westwood IndexClass Set_Archive/Invalidate_Archive spellings, RA2_LOCOMOTION_COM_VALUE_TYPES population-wide, twin Adjacent_Cell(FACING_N/W) and statement shapes put it inside a ~90-unit /Ob2 window. Left: 8 insns of FP scheduling at barrel.Translate(-translation). Delivery needs locomotion.hpp and cell_class.hpp header changes plus fragile probe.
- Exit_Object 0x440520 92.27: untried idea, a charged spend between 0xB62 and 0x111B to test whether the ties are budget-coupled.

## Scout1164 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1164/) - Exit_Object and Render parked
- Exit_Object 0x440520 92.27: /Ob2 budget ruled out (spends to 2000 units change no inline decision); at least three coupled count-like ties (B62, refinery, factory arm 0xD2E-0xD54), statements count as well as symbols.
- Tactical::Render 0x6A45A0 64.69: address-taking forms inert; original keeps Items ebx, i edi, line in memory in the timer loops (ours line ebx, Frame edi); re-indexing Houses[i] gives the exact loop body but worse allocation. Lead: a YR-shaped SuperClass GetRechargeTime member.

## Scout1163 (2026-11-09, 0 B; NOTES, keep/, d/r1 header round in build/class-work/Scout1163/)
- Draw_Voxel 0x6FF690 stays 99.44: one FP scheduling difference (negY fstp/fld issued after the barrel copy setup in the original, right after fchs in ours); forms that fix it break slot311 0x7005B0. Byte-neutral header round d/r1 (locomotion.hpp COM value-type overrides, cell_class.hpp Adjacent_Cell under RA2_CELL_ADJACENT_FACING) verified (fragile ok, 108/108, whole_file_exact) but held as a prerequisite for the body round.

## Scout1165 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1165/)
- Is_At 0x611310: no natural exact form; Execute 0x614BA0 needs Is_At expanded at 0x2A and called at 0x2C, which only the four-alias chain gives (natural `here = Coord(); return here == coord;` keeps Is_At exact but Execute 89.13). No twin.
- Slot 34 0x6819A0: no single-name spelling is exact with Sidebar AI in the unit; the mixed int/rect names make the two sums distinct expressions (not a count window). unknown_int_839634/839638 are further second names of unknown_rect_839630 in unknown_globals.hpp (397 includers).
Awaiting user ruling on keeping these two flagged or reverting.

## Scout1166 (2026-11-09, 0 B; NOTES, keep/, yr/ in build/class-work/Scout1166/)
- Place_Veins 0x47AD00 stays 78.39 (shape 98.66, frame identical): whole-function ebx/ebp swap (`this` ebp, `dir` ebx in the original); YR twin 0x485AF0 identical; Is_Solid_Vein charge keeps the ramp-branch Rect/Union out of line.
- Subzone_Span 0x564290 42.47 -> 43.70 (keep/subzone_span_4370.cpp + h/shared/map.hpp; needs the declaration under a unit guard): YR twin 0x5824A0 identical; begin/end subzone share one slot, original never stores the packed key into entry.Value.

## Scout1167 (2026-11-09, 0 B; NOTES, keep/, probe.py in build/class-work/Scout1167/)
- Shrapnel 0x462C50 76.03 -> 98.46 (keep/sh_v1b_9846.cpp + keep/ovG4/shared/bullet.hpp). The 88.69/76.03 gap: the population's first row now defines RA2_BULLET_VELOCITY_DIRS, so Get_Pitch bound Horizontal_Speed 0x41B830 instead of the kept copy 0x41B750; overlay calls BulletVelocityXY::Speed() (as missile header and Get_Pitch 0x41B6E0). Frame fixed from ra2-decomp's YR 0x46A310 note (`CellClass *cellptr = &Map[...]`). Left: one scheduling tie at 0x2DC, a hoisted vtable load, three x87 operand orders in loop 2.
- Evaluate_Object 0x6C5570 stays 91.81 (keep/eo1_head_9181.cpp + keep/ovE); YR twin 0x6F7CA0 same shape; ra2-decomp stalled at 91.0 too.

## Scout1173 (2026-11-09, 0 B; NOTES in build/class-work/Scout1173/)
- The shared-object x87 idea (Scout1169) did not move Draw_Voxel 0x6FF690 (99.44), Projectile_Motion 0x593870 (99.22) or Smoke AI 0x60BB70 (54.23); every shared-object form changes the frame. No other open FP-order rows outside Bounce 0x4370E0 (covered by Scout897).

## Scout1174 (2026-11-09, 0 B; NOTES, keep/, h2/ ova/ ove/ overlays in build/class-work/Scout1174/)
- AlphaShape Draw_All 0x41F5E0 34.72 -> 53.45 (keep/draw_all_da3_5345.cpp): Westwood always.h max/min templates give the original's 0x74 frame; Point2D difference for Get_Buffer_Ptr. Draw_In_Area 0x41F1C0 unchanged (templates worse there). Both carry one dead 8-byte frame object in the original.
- Extract_Compressed_Events 0x6282D0 56.53 -> 57.62 (ra2-decomp do/while shape). Find_Path_Regular 0x427370 overlay rebuilt for HEAD (h2/), 78.55. Draw_Laser 0x722CB0 scores on HEAD's real signature, 59.41.
- 0x73A680 is the ??_E of an unnamed BSTR class with no callers (needs a ruling).

## Scout1175 (2026-11-09, -968 B per USER DECISION via review session; NOTES and keep/ in build/class-work/Scout1175/)
- Is_At 0x611310 kept in its alias-free natural form (`CoordStruct here; here = Coord(); return here == coord;`), count_calibrated cleared; exact standalone and where expanded in Find_Node/Add_Order.
- Reverted to scaffolding: Planning_Execute 0x614BA0 (786 B; draft keep/head_Planning_Execute_00614ba0.cpp, 89.13 beside the natural Is_At, Is_At expanded at 0x2C where the original calls it) and Close_Loop 0x6164E0's out-of-line copy (182 B; inline definition moved into Path_Add 0x616350's file).
- Resume hypothesis: the lever is Execute's own source, not Is_At (natural Is_At is exact in three of four uses; ~40 Is_At forms tried by Scout743/1165). Is_At variants are off limits without a new mechanism. Next: measure Execute's inline budget shortfall with a lab-only probe, then find natural Execute source that supplies it.

## Scout1176 (2026-11-09, 0 B; NOTES, v/, sc.py in build/class-work/Scout1176/) - calibrated-row audit
- Caller-tuning rows: Select_Tab 0x67D990 (natural form fails Add/CA50/AI and, through the count, Action 0x6809F0: -6,070 B) and Unknown_006820F0 (natural `return Unknown_006820A0() * 2;` fails CA50 and Sidebar AI: -2,199 B). Own-code rows: Sidebar AI (87.19 without `strip`), slot 34, Get_Z_Adjust (98.78 without otype), Fire_At, AnimClass::AI. Sent to the review session for a second opinion (owner recommendation: natural F0 with CA50/AI reverted; keep Select_Tab flagged as a test-(b) exception pending evidence).

## Scout1172 (2026-11-09, 0 B; NOTES, x/, tw/, dd/, ddmin.py in build/class-work/Scout1172/)
- Get_Obstacle 0x4BBAF0 stays 97.00: the second cliff-test call order follows the number of function declarations before CellClass's definition (twin: delete any one prototype -> wrong; ours: 13,500-15,500 extra prototypes -> exact). Looks like the original unit saw <windows.h>-sized headers; our acceptance allows only tracked src/shared includes. Sent to the review session (lab proposal: units with the pinned VC98 <windows.h>).
- Place_Tiberium 0x47C3A0 stays 98.91: twin reduced to dd/p4min.cpp (2,244 lines, still right); not a declaration-count effect; next: swap TRect<int>/TPoint2D<int> templates and enum fields into the reduced twin one at a time.

## Scout1179 (2026-11-09, lab only; NOTES, tools/ in build/class-work/Scout1179/; headers private/vc98-include-20261109)
- SDK-header lab: positive control failed. With the evidenced prelude (TibSun win.h/always.h order, WIN32_LEAN_AND_MEAN or not) Get_Obstacle 0x4BBAF0 stays 97.00; the prelude shifts its window by ~11-12K prototype units (exact at +2,500-4,500 with P1) but does not reach it. Remaining gap ~ the twin's ~1,450 extra real game function declarations (complete class declarations in ra2-decomp vs our used-members-only headers). Whole-tree A/B not run. Missing from the VC98 media: Bink and WOL headers (nothing fetched).

## Scout1180 (2026-11-09; d/r1 HELD in build/class-work/Scout1180/)
- Place_Tiberium 0x47C3A0 exact (100) when its unit defines RA2_VECTOR_SIGNED_INDEX (VectorClass::operator[](int), as TibSun and ra2-decomp vector.h). Held: a per-unit switch means units see different VectorClass declarations (DECISIONS: header choices identical for every unit). Scout1183 measuring the global int signature; queued for the review session.

## Scout1182 (2026-11-09, lab only; NOTES, filler.py, lab_build.py in build/class-work/Scout1182/)
- Declaration-load sizing: with 14,464 / 14,496 filler prototypes at every unit's top, only Get_Obstacle 0x4BBAF0 (788 B) goes exact among parked 95+ rows; no row flips between K and K+32. Topic closed under the fixed rule (< 5 rows / 5 KB).
- Side finding: under any unit declaration change, WinMain 0x68E280's `$T` scope-table symbol renumbers and the strict audit refuses it (name-only, same target). Tool fix needed so header changes that reach Startup.CPP do not refuse WinMain.

## Scout1181 (2026-11-09, 0 B; NOTES, keep/, ov566/ in build/class-work/Scout1181/)
- Draw_Sync_Bars 0x626CB0 56.63 -> 75.78 (keep/dsb_r2_7578.cpp): TibSun MAX order, progress before color, real `outline_color`. Left: the green shift [0x852fcc] cached in ebx across blocks pushes Width to the stack.
- Update_Cell_Subzones 0x566340 64.37, Tunnel_AI 0x5025C0 61.13 / 0x6FAA30 58.99 unchanged (YR twins identical; inline budget). 0x566340's draft carries invented helpers that must go before landing.

## Scout1185 (2026-11-09, 0 B; drafts refreshed on HEAD in build/class-work/Scout1185/keep/, contexts in its NOTES.md)
- All 13 stale-draft rows rebased; each scores its recorded best on HEAD, none exact. Most "compile failures" were missing scoring context (anchor, symbol, prelude, overlay), not header drift.
- Index corrections: 0x6C9DF0 is 560 B (bound ret 10h at 0x6CA01D), draft Scout956; 0x4A0050 draft Scout1185/keep/4a0050_9591.cpp (+ov/4a0050); 0x635C30 Scout993/w/c0.cpp, 0x636130 Scout993/w/a3.cpp (anchor 635e00, PRE RA2_COORD_TIMES); 0x68CCE0 Scout946/w/bw0.cpp (anchor 68cb20); 0x773F00 Scout848/w/pl0.cpp (anchor 773950); 0x70C800 Scout1005/keep/h70c800/best-9919-with-threaded-add.cpp; 0x6FF690 Scout1160/keep/dv_b1_9926.cpp; 0x525F60 Scout793/w/l1.cpp + Scout1185/ov/525f60.
- 0x4A0050/0x676010 97.08 rely on Scout592's unevidenced Slope_Ratio bloat form (refused); natural 95.91.

## Scout1189 (2026-11-09, 0 B; NOTES, keep/, ovs/, ov566/ in build/class-work/Scout1189/)
- Compute_Zone_Connections 0x54FDA0 62.12 (TibSun loop shape now; cptr ebx vs ebp). Update_Cell_Subzones 0x566340 cleaned to 64.18 (invented helpers removed; Cell_Passability as a MapClass inline accessor, needs a guard). Set_Map_Dimensions 0x5484E0 94.60 on HEAD (overlays rebased); lead: ra2-decomp reached 99.7 on the YR twin after a header merge; the bit-field copy depends on CellClass's member list before the bit fields; compare their member list with ours. Damage_Low_Bridge 98.73 (operator[] forms flat).

## Scout1190 (2026-11-09, 0 B; NOTES, exp-del/ in build/class-work/Scout1190/)
- Signed-index holdouts unchanged (12 populations, 16 rows): shared inlines already carry the original operator[]/Add text; residues are inline-limit and operand-order ties the int signature moves (Presentation and Fire_At need opposite Add orders, decided per function).
- Westwood `Delete(int)` form `(*this)[i] = (*this)[i+1]` makes Remove_Member 0x610E70 exact under int; whole-tree it costs UnknownSessionState dtor 0x66EB20 and SuperClass dtor 0x69C8B0 (net -623 B as a plain flip). Owner: apply the migration-switch precedent instead (Westwood Delete as default, those two populations as holdouts) -> Scout1193.

## Scout1192 (2026-11-09, 0 B; NOTES, mkcomplete.py in build/class-work/Scout1192/)
- Complete CellClass declaration does not help: Set_Map_Dimensions 0x5484E0 stays 94.60, Get_Obstacle 97.00 (members come after the class symbol); unguarding all members moves Print_CRCs and 0x4F1190. Data members already match ra2-decomp's cell.h one for one. 0x5484E0's residue is body register allocation (cellcount store placement, bit-copy scheduling). Complete CellClass deferred to endgame cleanup. +0x144: likely /Zp8 padding (YR Fetch_Object_Size 0x487E70 would settle).

## Scout1196 (2026-11-09, 0 B; NOTES in build/class-work/Scout1196/)
- 95-99.9 pool outside today's lanes is used up. Wait_For_Players 0x65C520 stays 96.97 unnatural / 91.92 natural (YR twin 0x684370 identical). 0x682540 = UnknownBuildable30 vector deleting dtor, lands as an empty compiler-generated row once Recalc 0x6802D0 is exact.

## Scout1194 (2026-11-09, 0 B; NOTES, keep/, ovl/, ed2/ in build/class-work/Scout1194/) - do not resume without a new mechanism
- Mech 0x5919A0 88.22 (visual_cell + flat dispatch 83.71; slot-packing order, not lifetime). Walk 0x71E220 89.83 (site-2 copy is a symptom of the long &unknown_1c web; mischa85's Movement_AI is unmatched). Tactical::Render 0x6A45A0 64.69 (YR GetRechargeTime reads a YR-only field). Explosion_Damage 0x47E2C0 97.92 (HEAD TibSun Delete_All suffices; slot tie needs a layout-time reference). Set_Map_Dimensions 0x5484E0 94.60 (early cellcount store swaps edi/ebp, 85.30).

## Scout1198 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1198/)
- Draw_Laser 0x722CB0 59.41 -> 61.17 (keep/laser_l2_6117.cpp, frame matches; registers left), Draw_Sonic 0x7225B0 39.15 -> 42.65 (keep/sonic_e2_4265.cpp, frame matches). New VC6 note: Point2D cursor. AlphaShape rows unchanged (lead: `Rect r3(point, 60, 30)` with the Rect(Point2D const &, int, int) macro on, for Draw_In_Area's dead 8-byte slot). Extract_Compressed_Events 0x6282D0 57.62 (Pointer/Whom dword should own ebp). Draw_Tile not attempted.

## Scout1197 (2026-11-09; landed Fill_Rect 0x7743C0, BlitForward<uchar> 0x775980, 0x659400 = 804 B; NOTES in build/class-work/Scout1197/)
- Get_Obstacle 0x4BBAF0 exact in a lab with mischa85's header order: system prelude (comdef.h first, full windows.h) plus the full GScreen..Mouse chain before CellClass (pc/v1q.cpp, 100 with no filler). Delivering needs a build-model change (VC98 INCLUDE path, ~90 stand-ins guarded); proposal: migration switch RA2_SDK_HEADERS starting with the traj unit. Sent to the review session.
- 0x73A680 (106 B): ??_E of a 12-byte class whose dtor SysFreeStrings its first field; no references in the image; parked (no evidence).

## Scout1199 (2026-11-09, 0 B; NOTES, keep/ in build/class-work/Scout1199/)
- Draw_In_Area 41.92, Draw_All 53.45, Extract_Compressed_Events 57.62 (target exits via `if (leftover) ... else break;`, keep/extract_e1_4343_exitbreak.cpp), Draw_Laser 61.17, Draw_Tile 51.29: all region-level register-ownership ties. Second zero hand-back on these rows: stop rule applies.

## Scout1200 (2026-11-09, 0 B; NOTES, keep/, overlays in build/class-work/Scout1200/)
- 80-95 pool rescored on HEAD: no row exact. OnChannelJoin 0x75F530 regressed 94.21 -> 78.05 on HEAD (its three DynamicVectorClass<NodeNameType*>::Add sites now out of line; not the signed index). Zone_Reset 0x54EBD0 85.14 under int (needs pop-4418 off the unsigned holdout). Slot 186 0x6CD340 81.96, Draw_Pixel_Effects 0x6A7E80 86.26, Allocate_Ports 0x673090 94.42, Preview_Tile 0x52E390 81.25 unchanged; none are declaration windows.
- 0x577010 MapGeneratorClass::MapGeneratorClass (404 B) parked (owner, 2026-11-10, Scout1206): ra2-decomp text exact standalone; the TypeList member ctor inline pattern needs RA2_VECTOR_SIGNED_SIZE for the whole population-4346 unit (TibSun vector.h / YR int mangling), and that profile flips Build_Region_Border_Cell_List 0x581EE0's Adjacent_Cell add-operand order (98.67, -459 B). Resume from private/scratch/Scout1206/dv_B.
- Scout1207 (2026-11-10, 0 B): Techno pop-4416 under RA2_POINT3D_TIBSUN is byte-identical (357 functions), so it is a free migration; it moves none of its parked rows. Health bar 0x6C3F00 58.26 (inline budget/frame, Scout1062); Area_Modify 0x6C5270 96.38 (register allocation; TibSun text gives the same code); Laser 0x6C9DF0 99.46 (YR CreateLaser form 78.05); Pixel_To_Cell 0x6A6BD0 best is 93.70 (Scout1078), not 79.35. Psi detector 0x4386F0: original inlines BuildingClass 0x44DAA0/0x44DB40 (YR building.cpp:5176/5184) at all four sites plus TibSun Is_Foot(); natural draft 61.02 < 82.58. Resume notes build/class-work/Scout1207/NOTES.md.
- 0x73A680 (106 B, ??_E of a 12-byte non-polymorphic class whose dtor calls SysFreeString): mischa85 lists it as a matched TibSun function, but their match masks relocations and TibSun code/ has no such class; masked match is not evidence of identity (Scout1206, 2026-11-10). Park unchanged.
- 0x603D50 Count_Schemes (592 B; YR 0x626DA0 palette.cpp twin): best 73.68 (Scout1206 b3/Count_Schemes_00603d50.cpp, population-4187); original keeps a constant 0 in ebx. Missing from MISSES_INDEX (inventory row doubted by Scout527); twin supports the row. 0x682540 stays: YR twin ??_E DistributionObject<CellClass*> is already accepted at 0x4CEAF0, so bytes do not identify the element type.
- ATL conversion parked (owner, 2026-11-10, Scout1207 batch 4): LINK 6 selectany placement lab shows the ATL data (IIDs 0x7AF680, GUID_ATLVer30 0x7FD528, _pModule 0xB2ACC0) and ??_Estringdispid 0x73A680 belong to wonline.cpp (population-4248, 0x73A6F0, 295 rows), not Wonline_Main 0x73A0F0; AtlModuleInit/Term 0x75D160/0x765990 inside it. Conversion needs real CComObjectRootEx sinks, generated CComObject rows (0x765B20+), GUID->_GUID mangling, count-sensitive rows (0x744090, 0x73FEE0): end-phase. RTM ATL pin + tools patch held in build/class-work/Scout1207/d/r4.
- Scout1207 batch 5 (2026-11-10, 0 B): Render 0x6A45A0 64.69 (original caches super/house counts; Count() in conditions 55.2x; residue is Frame re-read vs register); Subzone_Span 0x564290 43.70 reproduced; Draw_Tile 0x52C230 real best 51.29 (Scout1152 draw_tile_w4_5129.cpp) — MISSES_INDEX 81.25 is Preview_Tile's score, correct the index. Tactical and Map units do not compile under RA2_SDK_HEADERS yet (house_screen.hpp shares house.hpp's guard; dsound/FindFirstFile stand-ins collide): end-phase conversions.
- Scout1210 (Fable, 2026-11-10, 0 B): 0x4AC650 loop order is alpha-shallow, alpha-steep, geometric-shallow, geometric-steep (earlier lanes edited the wrong loop); split xoff/neighoff increments around the buffer wraps, RGBClass accessors, Draw_Depth_Glow_Line's branch; keep/aa_h0.cpp shape 83.05 (diff score 27.72; use its lcmp.py per-loop scorer). Residue: per-loop register regime and frame. 0x52C230 Draw_Tile 51.29 reproduced; residue is 'image' (record+1) kept in ecx vs ebp. Notes build/class-work/Scout1210/NOTES.md.
- Scout1210 r2 (Fable, 2026-11-10, 0 B): 0x4AC650 best 34.37 (keep/aa_m4_3437.cpp, shape 83.83; prologue forms from Draw_Depth_Glow_Line / Draw_Trail_Line siblings); depth pointer wraps before alpha in every loop. Residue: function-wide register regime (L1/L4 and prologue reload per use, L2/L3 carry globals and CSE the fifth shift global) — treat as a counting effect next; frame 0xD8 vs 0xC4. Ruled-out list in build/class-work/Scout1210/NOTES.md.
- Scout1210 r3 (Fable, 2026-11-10, 0 B; lane stopped under the keep rule): Draw_Sonic 0x7225B0 42.65 reproduced on HEAD (keep/sonic_e2_head_4265.cpp); Draw_Ellipse 0x7746C0 best stays 22.71. Same long-web register regime as 0x4AC650 and Scout1198's Laser note (original spills function-long webs and lends ebp to short in-loop reloads; ours colours the long web): queue a counting-effect study across these rows.
- Scout1211 (Fable, 2026-11-10, 0 B): Scenario NoInit ctor 0x65B780 parked: the original needs ~36-38 root units less /Ob2 budget before the first TypeList or one more non-empty inline site; no evidenced member/site supplies it (TibSun, YR, mischa85 scenario.h checked). Render 0x6A45A0 at HEAD 63.79 (renames); four supers-loop shapes compile identically (element CSE), the original's copy needs a different expression or helper parameter web. Subzone_Span 0x564290 43.70: original register priority end>x>begin; ours stores x twice after the left scan (attack point). Notes build/class-work/Scout1211/NOTES.md.
- Scout1211 unit 2 (Fable, 2026-11-10, 0 B): Draw_Placement_Cursor 0x473F20 / Closest 0x4764B0 window explained: the cursor's root budget is size-bound and the original cursor carries ~45 more IL units; ra2-decomp's CoordStruct(MapCoords,0) spelling supplies 18-30, 18-24 still missing (candidates: TibSun Draw_Shape Surface&/ConvertClass& signature, tree-wide). 0x45F710, 0x6802D0 re-read under the model (need one nesting level / 3-4 real sites); 0x5919A0, 0x5025C0, 0x6FAA30, 0x60BB70 residues are register/slot, not inline.

# Own-bound joins of stand-ins and second populations (lane F)

Rulings (review session, adopted by the owner 2026-11-13; docs/DECISIONS.md "Own-bound joins
widened"): the join covers stand-ins and a unit's own second population. Rows held by another
real unit's population stay out. Rows that join only by taking the unit's `/GR` are approved,
on three conditions:
- every RTTI structure the unit emits is still proven at its original address
  (`join_gate.py` checks each joined unit's module map);
- the manifest keeps the note;
- STATUS counts these rows on their own line.

Each landing batch goes through `tools/original_target/join_gate.py --base REV`. The gate checks:
- the whole-file build is exact;
- RTTI is still proven per joined unit;
- module_check passes;
- the native configure, build and ctest pass, with the link closure at its baseline.

A join is undone with `refile_unit.py unjoin UNIT [ENTRY...] --base REV`. A round trip (join
then unjoin) gives back the pre-join tree byte for byte; this was proven on isotype (10 rows,
8 native fixups, 2 vtable views) and on theme. The failures below are left as they are.

## Landing batches (on main 0ea0739ee)

| Batch | Base | Units joined (tried) | Rows | Bytes | Of which under the unit's /GR | Address-named .cpp after |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| 1 | 4de9dc74b | 96 (100) | 1,051 | 80,852 | 691 / 54,227 | 3,907 -> 2,856 |
| 2 | aceec3d01 | 73 (79) | 191 | 2,999 | 183 / 2,836 | 2,856 -> 2,665 |
| **Total** | | **169** | **1,242** | **83,851** | **874 / 57,063** | |

Each batch passed `join_gate.py`:
- the whole-file build is exact;
- every joined unit still proves its RTTI (96 and 73 units);
- module_check passes;
- the native build passes, with ctest 8/8 and link closure 290.

17,905 rows before and after.

Refused before compiling:
- `005c8cd0` (netshare) and `005ead00` (ownrdraw), with `--refuse`: each has a declaration
  that conflicts with another declaration of the same name in the unit, which the native
  build refuses;
- smartdeform's rows: they carry `data_bound_by`, which would have to cover a joining row too;
- files holding a vtable view classed `dead`.

More rows join here than in the measurement. codex1's Ghidra-header removal (r1986) took
away the header-state cause from rows that were stand-ins or second populations.

Left after both batches (by `refile_unit.classify_split_rows`): 308 rows / 34,646 B
(stand-ins 196 / 18,281; own second populations 112 / 16,365). Their causes are in
modules.json. The measurement table below gives the breakdown by cause.

An earlier run of the same batches on 585e696a1 (branch `lane-f-joins`) found a bug: a batch
apply draft kept the text of rows that had left the batch. It is fixed in e56ac87ae.

## Measurement (step 1, base 4915c3ee3)

Measurement for the review session (its call 2026-11-13, step 1 of the address-free file
names item). Branch only; nothing lands until the review answers. Base `4915c3ee3`.

Tool: `refile_unit.py join-own UNIT... | all [--adopt-gr] [--dry-run]`. The container-join
machinery (`joins_bound: own`, `bound_population`, both populations recompiled and strict
audited by `apply_rename.py`) applied to split rows that bring their own code. The row's
text goes into the unit's file in address order as it is (only directives the unit already
holds are dropped); a row whose file needs header state the unit lacks, another option set,
a closed compiler-output population, `__asm`, a binding conflict, a missing own frozen bound
or an unplaceable native fixup never tries. Screens compile the unit with the rows and halve
the set when the unit's own rows differ; survivors go into one `apply_rename` batch.

`--adopt-gr` (`apply_rename` `joins_options: "unit_gr"`): a row whose option set is the
unit's minus `/GR` joins under the unit's options. Needed because the /GR landing
(`4915c3ee3`) moved 353 unit populations to `/GR` while their stand-in and second-population
rows stayed frozen without it: 901 of the 1,376 rows were refused only for that. Such rows
carry `"options": "joined under the unit's /GR (frozen without it)"` in their `joined` entry.
This is the review question.

### Result (whole-file build exact, SHA e6418111..., zero rows lost, module_check 405 pass, native ctest 7/7, link closure 290)

| Class | Rows before | Bytes before | Joined rows | Joined bytes |
| --- | ---: | ---: | ---: | ---: |
| Stand-ins | 1,075 | 62,343 | 870 | 43,780 |
| The unit's own second population | 301 | 52,780 | 185 | 35,716 |
| **Total** | 1,376 | 115,123 | **1,055** | **79,496** |

Of the joined rows, 335 rows / 26,026 B have the unit's option set unchanged and 720 rows /
53,470 B joined under the unit's `/GR`. 17,905 accepted rows before and after;
`bound_population` rows 1,540 / 97,964 B -> 2,590 / 176,785 B. No joined row's symbol changed.

76 rows were joined exact, then taken out by the native gate. 74 rows / 4,053 B (52 in convert)
hold a seed call view that `native/data/vtable_views.tsv` classes `dead`. That check reads the
file's own object, so once the view is in the unit's object it fails. The precedent is
`run --keep` for native checks that read per file; `join-own` now refuses these rows before
compiling. Two more rows were taken out because the native build (clang) refuses a conflicting
redeclaration that VC6 accepts: `005c8cd0` (netshare, `extern "C" unsigned int *
unknown_lobby_players_00a3fa80` against another stand-in's `unsigned int`) and `005ead00`
(ownrdraw, `DefWindowProcA(int, int, int, int)` against the unit's win32 header). Neither
passes "one real codebase"; the tool does not screen for this yet (the native build does).

### What does not join (321 rows, 35,627 B)

| Class | Cause | Rows | Bytes |
| --- | --- | ---: | ---: |
| own population | differs under the unit's state (bytes differ) | 22 | 7,337 |
| own population | does not compile in the unit (C2653/C2084/C2143/C2039/C2838/C2628/C2228: names the unit spells differently or defines twice) | 37 | 2,993 |
| own population | rows of the unit differ when it joins | 15 | 2,291 |
| own population | its population changes when it leaves (another row of the donor differs) | 19 | 1,823 |
| own population | differs in the batch apply | 8 | 1,100 |
| own population | another option set (`/Gr`, `/Ob1`) | 10 | 806 |
| own population | the joined unit fails the strict audit (an extra `.CRT$XCU` dynamic initialiser) | 5 | 714 |
| stand-in | does not compile: C2039 (member not in the unit's class) | 4 | 6,830 |
| stand-in | its file holds a vtable view classed `dead` (native check reads per object) | 74 | 4,053 |
| stand-in | does not compile: C2011 (the stand-in type redefines the unit's real class) | 30 | 2,830 |
| stand-in | another option set (`/Gr`, `/O1`, `/Ob1`, `/G6`) | 31 | 1,570 |
| stand-in | differs in the batch apply | 26 | 1,428 |
| stand-in | rows of the unit differ when it joins (alone or with another row) | 13 | 948 |
| stand-in | the joined unit fails the strict audit (`.CRT$XCU`) | 16 | 646 |
| stand-in | other compile errors (C2084, C2371) and the two native conflicts | 8 | 222 |
| stand-in | differs under the unit's state | 3 | 36 |

Rows needing another unit's header state were not tried (they are the separate "header
state" class). The C2011 stand-ins need their placeholder type replaced by the real class
first (a declaration cleanup, not a join).

### Is a tree-wide run mechanical?

Mostly. `join-own all` then `join-own all --adopt-gr --attempts 80` ran unattended (12 and
about 60 minutes). The batch apply converged in 2-3 attempts, the whole-file build stayed
exact, and native fixups were re-keyed automatically. Three things were found only at the
gate and were handled by hand on this branch:
- the dead-view rows (now screened by the tool);
- the two conflicting declarations, which only the native build finds, so the native build
  and ctest must stay in the landing gate;
- the screen budget: the default of 24 was too small for wonline and mapgen (80 worked).
Undoing a join has no tool command yet (scratch script); add `unjoin` before any tree-wide
landing. The whole branch is one tree-wide run, so step 1 for these two classes is the
landing itself.

## For codex1: the 30 placeholder redefinitions (declaration cleanup)

Each row is a stand-in whose file defines its own placeholder for a type its unit already
defines for real. Inside the unit file that is error C2011 (type redefinition), so the row
cannot join. The cleanup: rewrite the row on the unit's real type, keeping it exact in its
own file. The row can then join (`refile_unit.py join-own UNIT --adopt-gr`). Byte counts are
body bytes.

| Unit | Entry | File | Redefined type | Bytes |
| --- | --- | --- | --- | ---: |
| ownrdraw | 00600e50 | `src/recovered/unowned/unknown_get_window_wide_text_00600e50.cpp` | class `WideString` | 96 |
| ownrdraw | 00600f10 | `src/recovered/unowned/unknown_get_list_item_wide_text_00600f10.cpp` | class `WideString` | 95 |
| ownrdraw | 00600fd0 | `src/recovered/unowned/unknown_get_combo_item_wide_text_00600fd0.cpp` | class `WideString` | 95 |
| startup | 00691eb0 | `src/recovered/classes/TClassFactory_Tactical/TClassFactory_Tactical_CreateInstance_00691eb0.cpp` | class `Tactical` | 117 |
| startup | 006933b0 | `src/recovered/classes/TClassFactory_BombClass/TClassFactory_BombClass_CreateInstance_006933b0.cpp` | class `BombClass` | 114 |
| startup | 006936b0 | `src/recovered/classes/TClassFactory_TEventClass/TClassFactory_TEventClass_CreateInstance_006936b0.cpp` | class `TEventClass` | 114 |
| startup | 00693b30 | `src/recovered/classes/TClassFactory_TActionClass/TClassFactory_TActionClass_CreateInstance_00693b30.cpp` | class `TActionClass` | 114 |
| startup | 00693cb0 | `src/recovered/classes/TClassFactory_TriggerClass/TClassFactory_TriggerClass_CreateInstance_00693cb0.cpp` | class `TriggerClass` | 116 |
| startup | 00693e30 | `src/recovered/classes/TClassFactory_TriggerTypeClass/TClassFactory_TriggerTypeClass_CreateInstance_00693e30.cpp` | class `TriggerTypeClass` | 119 |
| startup | 006942b0 | `src/recovered/classes/TClassFactory_TagClass/TClassFactory_TagClass_CreateInstance_006942b0.cpp` | class `TagClass` | 116 |
| startup | 00694430 | `src/recovered/classes/TClassFactory_TagTypeClass/TClassFactory_TagTypeClass_CreateInstance_00694430.cpp` | class `TagTypeClass` | 119 |
| startup | 00694a30 | `src/recovered/classes/TClassFactory_UnitTypeClass/TClassFactory_UnitTypeClass_CreateInstance_00694a30.cpp` | class `UnitTypeClass` | 119 |
| startup | 00694bb0 | `src/recovered/classes/TClassFactory_BuildingTypeClass/TClassFactory_BuildingTypeClass_CreateInstance_00694bb0.cpp` | class `BuildingTypeClass` | 119 |
| startup | 00695030 | `src/recovered/classes/TClassFactory_BulletTypeClass/TClassFactory_BulletTypeClass_CreateInstance_00695030.cpp` | class `BulletTypeClass` | 119 |
| startup | 00695630 | `src/recovered/classes/TClassFactory_UnitClass/TClassFactory_UnitClass_CreateInstance_00695630.cpp` | class `UnitClass` | 121 |
| startup | 00695f30 | `src/recovered/classes/TClassFactory_HouseTypeClass/TClassFactory_HouseTypeClass_CreateInstance_00695f30.cpp` | class `HouseTypeClass` | 119 |
| startup | 006960b0 | `src/recovered/classes/TClassFactory_HouseClass/TClassFactory_HouseClass_CreateInstance_006960b0.cpp` | class `HouseClass` | 119 |
| startup | 006975b0 | `src/recovered/classes/TClassFactory_WarheadTypeClass/TClassFactory_WarheadTypeClass_CreateInstance_006975b0.cpp` | class `WarheadTypeClass` | 119 |
| startup | 00697730 | `src/recovered/classes/TClassFactory_WeaponTypeClass/TClassFactory_WeaponTypeClass_CreateInstance_00697730.cpp` | class `WeaponTypeClass` | 119 |
| subtitle | 0069bef0 | `src/recovered/unowned/unknown_subtitle_parse_color_0069bef0.cpp` | class `SubTitle` | 120 |
| subtitle | 0069bf70 | `src/recovered/unowned/unknown_subtitle_parse_text_0069bf70.cpp` | class `SubTitle` | 9 |
| tactical | 006a53f0 | `src/recovered/classes/Tactical/Tactical_unknown_6a53f0_006a53f0.cpp` | class `Tactical` | 66 |
| theme | 006e8150 | `src/recovered/classes/ThemeClass/ThemeClass_unknown_theme_length_006e8150.cpp` | struct `ThemeControl` | 36 |
| theme | 006e8180 | `src/recovered/classes/ThemeClass/ThemeClass_unknown_6e8180_006e8180.cpp` | class `ThemeClass` | 21 |
| theme | 006e8270 | `src/recovered/classes/ThemeClass/ThemeClass_Suspend_006e8270.cpp` | class `ThemeClass` | 85 |
| theme | 006e8310 | `src/recovered/classes/ThemeClass/ThemeClass_Save_006e8310.cpp` | class `ThemeClass` | 45 |
| theme | 006e84e0 | `src/recovered/classes/ThemeClass/ThemeClass_unknown_is_flagged_006e84e0.cpp` | struct `ThemeControl` | 44 |
| wdtmap | 0072a6d0 | `src/recovered/unowned/UnknownToggle_Set_Unknown_74_0072a6d0.cpp` | class `MSEngine` | 69 |
| wdtmap | 0072a720 | `src/recovered/unowned/UnknownToggle_Set_Unknown_68_0072a720.cpp` | class `UnknownShape_72a6d0` | 69 |
| wonline | 0073c0b0 | `src/recovered/unowned/unknown_can_send_chat_0073c0b0.cpp` | class `WideString` | 97 |

30 rows, 2,830 B.

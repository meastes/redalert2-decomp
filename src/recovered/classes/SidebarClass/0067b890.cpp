// 0x0067b890: function not yet identified
//
// Owner: SidebarClass, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 31 bytes (frozen inventory bound).
// Referenced from 2 sites (data, unconditional jump).
// Ghidra prototype: void FUN_0067b890(void)
// Callees with accepted source:
//   FUN_005956c0 -> src/recovered/classes/MixFileClass_CCFileClass/MixFileClass_Retrieve_005956c0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0067b890 {

struct Callee_005956c0 { undefined4 FUN_005956c0(); };
extern "C" undefined4 __cdecl thunk_FUN_0062f170(...);  // @ref _thunk_FUN_0062f170=0061c550
extern "C" undefined4 DAT_007f3dbc;
extern "C" undefined4 DAT_00ab9480;

void  FUN_0067b890(void)
{
    int iVar1;

    thunk_FUN_0062f170();
    iVar1 = (int)(4);
    do {
        DAT_00ab9480 = ((Callee_005956c0*)(&DAT_007f3dbc))->FUN_005956c0();
        iVar1 = (int)(iVar1 + -1);
    } while (iVar1 != 0);
    return;
}

}  // namespace seed_0067b890

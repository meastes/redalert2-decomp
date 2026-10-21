// 0x005d5490: function not yet identified
//
// Owner: ObjectClass, virtual slot 30 (vtable +0x78) (from RTTI/vtables).
// Body: 19 bytes (frozen inventory bound).
// Referenced from 21 sites (data).
// Ghidra prototype: bool __fastcall FUN_005d5490(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005d5490 {

bool __fastcall FUN_005d5490(int *param_1)
{
    int iVar1;

    iVar1 = (int)((**(code **)(*param_1 + 0x1b0))());
    return -0x14 < iVar1;
}

}  // namespace seed_005d5490

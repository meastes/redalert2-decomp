// 0x006f1360: function not yet identified
//
// Body: 31 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int FUN_006f1360(int param_1)
// Callees with accepted source:
//   FUN_0053d600 -> src/recovered/0053d600.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f1360 {

extern undefined4 __stdcall FUN_0053d600(int);

int __stdcall FUN_006f1360(int param_1)
{
    int iVar1;

    iVar1 = (int)(FUN_0053d600((int)(param_1)));
    if ((iVar1 == 0) && (*(int *)(param_1 + 0x14) != 0)) {
        iVar1 = (int)(7);
    }
    return iVar1;
}

}  // namespace seed_006f1360

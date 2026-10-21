// 0x00424370: function not yet identified
//
// Owner: AnimFile, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 18 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int __fastcall FUN_00424370(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00424370 {

int __fastcall FUN_00424370(int param_1)
{
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0xcc));
    if (*(char *)(param_1 + 0xa6) != '\0') {
        iVar1 = (int)(iVar1 + -1);
    }
    return iVar1;
}

}  // namespace seed_00424370

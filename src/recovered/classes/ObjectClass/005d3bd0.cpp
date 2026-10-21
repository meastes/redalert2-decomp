// 0x005d3bd0: function not yet identified
//
// Owner: ObjectClass, virtual slot 10 (vtable +0x28) (from RTTI/vtables).
// Body: 59 bytes (frozen inventory bound).
// Referenced from 15 sites (data, unconditional call).
// Ghidra prototype: void __thiscall FUN_005d3bd0(int param_1,int param_2,char param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005d3bd0 {

struct Owner_005d3bd0 { void FUN_005d3bd0(int param_2, char param_3); };

void Owner_005d3bd0::FUN_005d3bd0(int param_2, char param_3)
{
    int param_1 = (int)this;
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0x34));
    if ((iVar1 == param_2) && (iVar1 != 0)) {
        *(int *)(iVar1 + 0x2c) = *(int *)(iVar1 + 0x2c) + -1;
        *(undefined4 *)(param_1 + 0x34) = 0;
    }
    if (((param_3 != '\0') && (param_2 == *(int *)(param_1 + 0x30))) && (param_2 != 0)) {
        *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(*(int *)(param_1 + 0x30) + 0x30);
    }
    return;
}

}  // namespace seed_005d3bd0

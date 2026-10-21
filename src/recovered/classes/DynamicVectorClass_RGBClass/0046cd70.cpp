// 0x0046cd70: function not yet identified
//
// Owner: DynamicVectorClass<RGBClass>, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 35 bytes (frozen inventory bound).
// Referenced from 2 sites (data).
// Ghidra prototype: uint __thiscall FUN_0046cd70(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0046cd70 {

struct Owner_0046cd70 { uint FUN_0046cd70(int param_2); };

uint Owner_0046cd70::FUN_0046cd70(int param_2)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0xc) == '\0') {
        return 0;
    }
    return (uint)(param_2 - *(int *)(param_1 + 4)) / 3;
}

}  // namespace seed_0046cd70

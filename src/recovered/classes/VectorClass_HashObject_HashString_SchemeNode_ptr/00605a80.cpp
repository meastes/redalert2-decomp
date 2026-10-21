// 0x00605a80: function not yet identified
//
// Owner: VectorClass<HashObject<HashString, SchemeNode *>>, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: uint __thiscall FUN_00605a80(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00605a80 {

struct Owner_00605a80 { uint FUN_00605a80(int param_2); };

uint Owner_00605a80::FUN_00605a80(int param_2)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0xc) == '\0') {
        return 0;
    }
    return (uint)(param_2 - *(int *)(param_1 + 4)) / 0x104;
}

}  // namespace seed_00605a80

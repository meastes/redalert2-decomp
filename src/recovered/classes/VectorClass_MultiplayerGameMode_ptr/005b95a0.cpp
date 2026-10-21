// 0x005b95a0: function not yet identified
//
// Owner: VectorClass<MultiplayerGameMode *>, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 27 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: uint __thiscall FUN_005b95a0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005b95a0 {

struct Owner_005b95a0 { uint FUN_005b95a0(int param_2); };

uint Owner_005b95a0::FUN_005b95a0(int param_2)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0xc) == '\0') {
        return 0;
    }
    return (uint)(param_2 - *(int *)(param_1 + 4)) >> 2;
}

}  // namespace seed_005b95a0

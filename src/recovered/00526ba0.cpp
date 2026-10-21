// 0x00526ba0: function not yet identified
//
// Body: 18 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_00526ba0(int param_1,undefined2 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00526ba0 {

struct Owner_00526ba0 { void FUN_00526ba0(undefined2 param_2); };

void Owner_00526ba0::FUN_00526ba0(undefined2 param_2)
{
    int param_1 = (int)this;
    *(ushort *)(param_1 + 0x22) = CONCAT11((char)param_2,(char)((ushort)param_2 >> 8));
    return;
}

}  // namespace seed_00526ba0

// 0x005256e0: function not yet identified
//
// Owner: IPXManagerClass, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 29 bytes (frozen inventory bound).
// Referenced from 8 sites (data, unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_005256e0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005256e0 {

struct Owner_005256e0 { undefined4 FUN_005256e0(int param_2); };

undefined4 Owner_005256e0::FUN_005256e0(int param_2)
{
    int param_1 = (int)this;
    if ((param_2 >= 0) && (param_2 < *(int *)(param_1 + 0x44))) {
        return *(undefined4 *)(*(int *)(param_1 + 0x28 + param_2 * 4) + 100);
    }
    return 0xffffffff;
}

}  // namespace seed_005256e0

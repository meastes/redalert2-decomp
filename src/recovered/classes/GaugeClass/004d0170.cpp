// 0x004d0170: function not yet identified
//
// Owner: GaugeClass, virtual slot 34 (vtable +0x88) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_004d0170(int *param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004d0170 {

struct Owner_004d0170 { undefined4 FUN_004d0170(int param_2); };

undefined4 Owner_004d0170::FUN_004d0170(int param_2)
{
    int * param_1 = (int *)this;
    if (param_2 != param_1[0xc]) {
        param_1[0xc] = param_2;
        (**(code **)(*param_1 + 0x48))();
        return 1;
    }
    return 0;
}

}  // namespace seed_004d0170

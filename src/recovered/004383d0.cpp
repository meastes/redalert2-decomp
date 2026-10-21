// 0x004383d0: function not yet identified
//
// Body: 51 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 * __thiscall FUN_004383d0(undefined4 *param_1,undefined4 *param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004383d0 {

extern void  FUN_00781d3b(undefined4 param_1);

struct Owner_004383d0 { undefined4 * FUN_004383d0(undefined4 *param_2); };

undefined4 * Owner_004383d0::FUN_004383d0(undefined4 *param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    if (param_2 != param_1) {
        if (*(char *)(param_1 + 2) != '\0') {
            FUN_00781d3b((undefined4)(*param_1));
        }
        *(undefined1 *)(param_1 + 2) = 0;
        *param_1 = *param_2;
        param_1[1] = param_2[1];
    }
    return param_1;
}

}  // namespace seed_004383d0

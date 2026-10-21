// 0x006eb120: function not yet identified
//
// Owner: ToggleClass, stores the ToggleClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 62 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: undefined4 * __thiscall FUN_006eb120(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6)
// Callees with accepted source:
//   FUN_00483430 -> src/recovered/classes/ControlClass/00483430.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006eb120 {

struct Callee_00483430 { undefined4 FUN_00483430(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6, undefined4 param_7, undefined4 param_8); };
extern "C" void* PTR_FUN_007a0730;

struct Owner_006eb120 { undefined4 * FUN_006eb120(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6); };

undefined4 * Owner_006eb120::FUN_006eb120(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6)
{
    undefined4 * param_1 = (undefined4 *)this;
    ((Callee_00483430*)(param_1))->FUN_00483430((undefined4)(param_2), (undefined4)(param_3), (undefined4)(param_4), (undefined4)(param_5), (undefined4)(param_6), (undefined4)(5), (undefined4)(1));
    *param_1 = (undefined4)(&PTR_FUN_007a0730);
    *(undefined1 *)(param_1 + 0xb) = 0;
    *(undefined1 *)((int)param_1 + 0x2d) = 0;
    param_1[0xc] = 0;
    return param_1;
}

}  // namespace seed_006eb120

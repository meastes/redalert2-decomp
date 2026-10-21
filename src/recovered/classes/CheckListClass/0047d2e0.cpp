// 0x0047d2e0: function not yet identified
//
// Owner: CheckListClass, stores the CheckListClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 69 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 * __thiscall FUN_0047d2e0(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8, undefined4 param_9)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0047d2e0 {

struct Callee_00539bf0 { undefined4 FUN_00539bf0(undefined4 param_2, int param_3, int param_4, int param_5, int param_6, undefined4 param_7, undefined4 param_8, undefined4 param_9); };
extern "C" void* PTR_FUN_0079db9c;

struct Owner_0047d2e0 { undefined4 * FUN_0047d2e0(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6, undefined4 param_7, undefined4 param_8, undefined4 param_9); };

undefined4 * Owner_0047d2e0::FUN_0047d2e0(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6, undefined4 param_7, undefined4 param_8, undefined4 param_9)
{
    undefined4 * param_1 = (undefined4 *)this;
    ((Callee_00539bf0*)(param_1))->FUN_00539bf0((undefined4)(param_2), (int)(param_3), (int)(param_4), (int)(param_5), (int)(param_6), (undefined4)(param_7), (undefined4)(param_8), (undefined4)(param_9));
    *(undefined1 *)(param_1 + 0x5d) = 0;
    *param_1 = (undefined4)(&PTR_FUN_0079db9c);
    return param_1;
}

}  // namespace seed_0047d2e0

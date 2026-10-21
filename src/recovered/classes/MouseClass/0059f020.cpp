// 0x0059f020: function not yet identified
//
// Owner: MouseClass, stores the MouseClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 54 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 * __fastcall FUN_0059f020(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0059f020 {

extern undefined4 __fastcall FUN_006695e0(void);
extern "C" void* PTR_FUN_0079a94c;
extern "C" void* PTR_FUN_0079a954;

undefined4 * __fastcall FUN_0059f020(undefined4 *param_1)
{
    FUN_006695e0();
    *param_1 = (undefined4)(&PTR_FUN_0079a954);
    *(undefined1 *)(param_1 + 0x13cb) = 0;
    param_1[0x13cc] = 0;
    param_1[0x13cd] = 0;
    param_1[0x13ce] = 0;
    param_1[0x13ba] = (undefined4)(&PTR_FUN_0079a94c);
    return param_1;
}

}  // namespace seed_0059f020

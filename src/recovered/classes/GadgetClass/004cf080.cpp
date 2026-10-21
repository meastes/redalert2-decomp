// 0x004cf080: function not yet identified
//
// Owner: GadgetClass, stores the GadgetClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 82 bytes (frozen inventory bound).
// Referenced from 22 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_004cf080(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_004cf080 {

extern void __fastcall FUN_00538fa0(void);
extern "C" undefined4 DAT_00865ff0;
extern "C" undefined4 DAT_00865ff4;
extern "C" undefined4 DAT_00865ff8;
extern "C" void* PTR_FUN_007a182c;

void __fastcall FUN_004cf080(undefined4 *param_1)
{
    *param_1 = (undefined4)(&PTR_FUN_007a182c);
    if ((uint)(param_1) == (uint)(DAT_00865ff8)) {
        param_1[8] = param_1[8] & 0xfffffeff;
        DAT_00865ff8 = (unsigned int)((undefined4 *)0x0);
    }
    if ((uint)(param_1) == (uint)(DAT_00865ff0)) {
        DAT_00865ff0 = (unsigned int)((undefined4 *)0x0);
    }
    if ((uint)(param_1) == (uint)(DAT_00865ff4)) {
        DAT_00865ff4 = (unsigned int)((undefined4 *)0x0);
    }
    if ((uint)(param_1) == (uint)(DAT_00865ff8)) {
        DAT_00865ff8 = (unsigned int)((undefined4 *)0x0);
    }
    FUN_00538fa0();
    return;
}

}  // namespace seed_004cf080

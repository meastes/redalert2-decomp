// 0x006695e0: function not yet identified
//
// Owner: ScrollClass, stores the ScrollClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 73 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 * __fastcall FUN_006695e0(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006695e0 {

extern undefined4 __fastcall FUN_006a06e0(void);
extern "C" void* PTR_FUN_007a943c;
extern "C" void* PTR_FUN_007a9444;

undefined4 * __fastcall FUN_006695e0(undefined4 *param_1)
{
    FUN_006a06e0();
    param_1[0x13c6] = 0;
    *(undefined1 *)(param_1 + 0x13c7) = 0;
    param_1[0x13c8] = 0;
    param_1[0x13c9] = 0;
    *(undefined1 *)(param_1 + 0x13ca) = 0;
    *(undefined1 *)((int)param_1 + 0x4f2a) = 0;
    *(undefined1 *)((int)param_1 + 0x4f29) = 1;
    *param_1 = (undefined4)(&PTR_FUN_007a9444);
    param_1[0x13ba] = (undefined4)(&PTR_FUN_007a943c);
    return param_1;
}

}  // namespace seed_006695e0

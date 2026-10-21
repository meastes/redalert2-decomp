// 0x00638310: function not yet identified
//
// Owner: RAMFileClass, stores the RAMFileClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 74 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 * __thiscall FUN_00638310(undefined4 *param_1,int param_2,uint param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_00638310 {

extern "C" undefined4 __cdecl operator_new(...);  // @ref _operator_new=00782017
extern "C" void* PTR_FUN_007a8c34;

struct Owner_00638310 { undefined4 * FUN_00638310(int param_2, uint param_3); };

undefined4 * Owner_00638310::FUN_00638310(int param_2, uint param_3)
{
    undefined4 * param_1 = (undefined4 *)this;
    void *pvVar1;

    param_1[1] = param_2;
    param_1[2] = param_3;
    param_1[3] = param_3;
    param_1[4] = 0;
    param_1[5] = 1;
    *(undefined1 *)(param_1 + 6) = 0;
    *(undefined1 *)((int)param_1 + 0x19) = 0;
    *param_1 = (undefined4)(&PTR_FUN_007a8c34);
    if ((param_2 == 0) && (0 < (int)param_3)) {
        pvVar1 = (void *)(operator_new(param_3));
        param_1[1] = (unsigned int)(pvVar1);
        *(undefined1 *)((int)param_1 + 0x19) = 1;
    }
    return param_1;
}

}  // namespace seed_00638310

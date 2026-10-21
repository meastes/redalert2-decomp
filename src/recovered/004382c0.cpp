// 0x004382c0: function not yet identified
//
// Body: 49 bytes (frozen inventory bound).
// Referenced from 61 sites (unconditional call).
// Ghidra prototype: int * __thiscall FUN_004382c0(int *param_1,int param_2,uint param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004382c0 {

extern "C" undefined4 __cdecl operator_new(...);  // @ref _operator_new=00782017

struct Owner_004382c0 { int * FUN_004382c0(int param_2, uint param_3); };

int * Owner_004382c0::FUN_004382c0(int param_2, uint param_3)
{
    int * param_1 = (int *)this;
    void *pvVar1;

    *param_1 = param_2;
    param_1[1] = param_3;
    *(undefined1 *)(param_1 + 2) = 0;
    if ((param_2 == 0) && (0 < (int)param_3)) {
        pvVar1 = (void *)(operator_new(param_3));
        *param_1 = (int)pvVar1;
        *(undefined1 *)(param_1 + 2) = 1;
    }
    return param_1;
}

}  // namespace seed_004382c0

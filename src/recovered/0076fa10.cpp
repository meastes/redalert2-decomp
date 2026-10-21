// 0x0076fa10: function not yet identified
//
// Body: 57 bytes (frozen inventory bound).
// Referenced from 27 sites (unconditional call).
// Ghidra prototype: undefined4 * __thiscall FUN_0076fa10(undefined4 *param_1,int *param_2)
// Callees with accepted source:
//   FUN_00783605 -> src/recovered/00783605.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_0076fa10 {

extern undefined4  FUN_00783605(short *param_1);
extern void  FUN_00783689(short *param_1, short *param_2);
extern "C" undefined4 __cdecl operator_new(...);  // @ref _operator_new=00782017

struct Owner_0076fa10 { undefined4 * FUN_0076fa10(int *param_2); };

undefined4 * Owner_0076fa10::FUN_0076fa10(int *param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    int iVar1;
    void *pvVar2;

    *param_1 = 0;
    if (*param_2 != 0) {
        iVar1 = (int)(FUN_00783605((short *)(*param_2)));
        pvVar2 = (void *)(operator_new(iVar1 * 2 + 2));
        *param_1 = (unsigned int)(pvVar2);
        FUN_00783689((short *)(pvVar2), (short *)(*param_2));
    }
    return param_1;
}

}  // namespace seed_0076fa10

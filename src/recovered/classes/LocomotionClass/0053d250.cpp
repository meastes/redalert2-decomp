// 0x0053d250: function not yet identified
//
// Owner: LocomotionClass, virtual slot 1 (vtable +0x4) (from RTTI/vtables).
// Body: 30 bytes (frozen inventory bound).
// Referenced from 13 sites (data, unconditional call).
// Ghidra prototype: void FUN_0053d250(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0053d250 {

extern "C" __declspec(dllimport) undefined4 __stdcall InterlockedIncrement(int);  // @ref __imp__InterlockedIncrement@4=0079a1bc
extern "C" undefined4 DAT_00a6eb14;

void __stdcall FUN_0053d250(int param_1)
{
    DAT_00a6eb14 = DAT_00a6eb14 + 1;
    InterlockedIncrement((int)((LONG *)(param_1 + 0x14)));
    return;
}

}  // namespace seed_0053d250

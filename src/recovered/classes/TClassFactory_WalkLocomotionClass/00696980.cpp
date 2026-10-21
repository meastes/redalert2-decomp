// 0x00696980: function not yet identified
//
// Owner: TClassFactory<WalkLocomotionClass>, virtual slot 2 (vtable +0x8) (from RTTI/vtables).
// Body: 38 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: LONG FUN_00696980(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00696980 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" __declspec(dllimport) undefined4 __stdcall InterlockedDecrement(int);  // @ref __imp__InterlockedDecrement@4=0079a1c0

LONG __stdcall FUN_00696980(int param_1)
{
    LONG LVar1;

    LVar1 = (LONG)(InterlockedDecrement((int)((LONG *)(param_1 + 4))));
    if (LVar1 == 0) {
        FUN_00781d3b((undefined4)(param_1));
    }
    return LVar1;
}

}  // namespace seed_00696980

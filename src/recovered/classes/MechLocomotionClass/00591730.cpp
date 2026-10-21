// 0x00591730: function not yet identified
//
// Owner: MechLocomotionClass, stores the MechLocomotionClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 18 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_00591730(undefined4 *param_1)
// Callees with accepted source:
//   FUN_0053cff0 -> src/recovered/classes/LocomotionClass/0053cff0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00591730 {

extern void __fastcall FUN_0053cff0(void);
extern "C" void* PTR_FUN_007a60ac;
extern "C" void* PTR_FUN_007a6174;

void __fastcall FUN_00591730(undefined4 *param_1)
{
    *param_1 = (undefined4)(&PTR_FUN_007a6174);
    param_1[1] = (undefined4)(&PTR_FUN_007a60ac);
    FUN_0053cff0();
    return;
}

}  // namespace seed_00591730

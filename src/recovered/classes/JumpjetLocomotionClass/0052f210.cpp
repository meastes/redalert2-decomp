// 0x0052f210: function not yet identified
//
// Owner: JumpjetLocomotionClass, stores the JumpjetLocomotionClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 18 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0052f210(undefined4 *param_1)
// Callees with accepted source:
//   FUN_0053cff0 -> src/recovered/classes/LocomotionClass/0053cff0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0052f210 {

extern void __fastcall FUN_0053cff0(void);
extern "C" void* PTR_FUN_007a52a4;
extern "C" void* PTR_FUN_007a536c;

void __fastcall FUN_0052f210(undefined4 *param_1)
{
    *param_1 = (undefined4)(&PTR_FUN_007a536c);
    param_1[1] = (undefined4)(&PTR_FUN_007a52a4);
    FUN_0053cff0();
    return;
}

}  // namespace seed_0052f210

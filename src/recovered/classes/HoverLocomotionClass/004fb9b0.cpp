// 0x004fb9b0: function not yet identified
//
// Owner: HoverLocomotionClass, stores the HoverLocomotionClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 18 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_004fb9b0(undefined4 *param_1)
// Callees with accepted source:
//   FUN_0053cff0 -> src/recovered/classes/LocomotionClass/0053cff0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004fb9b0 {

extern void __fastcall FUN_0053cff0(void);
extern "C" void* PTR_FUN_007a31ec;
extern "C" void* PTR_FUN_007a32b4;

void __fastcall FUN_004fb9b0(undefined4 *param_1)
{
    *param_1 = (undefined4)(&PTR_FUN_007a32b4);
    param_1[1] = (undefined4)(&PTR_FUN_007a31ec);
    FUN_0053cff0();
    return;
}

}  // namespace seed_004fb9b0

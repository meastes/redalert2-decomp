// 0x004bfb00: function not yet identified
//
// Owner: FlyLocomotionClass, virtual slot 8 (vtable +0x20) (from RTTI/vtables).
// Body: 43 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_004bfb00(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_0053cff0 -> src/recovered/classes/LocomotionClass/0053cff0.cpp
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004bfb00 {

extern void __fastcall FUN_0053cff0(void);
extern void  FUN_00781d3b(undefined4 param_1);
extern "C" void* PTR_FUN_007a1004;
extern "C" void* PTR_FUN_007a10cc;

struct Owner_004bfb00 { undefined4 * FUN_004bfb00(byte param_2); };

undefined4 * Owner_004bfb00::FUN_004bfb00(byte param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    *param_1 = (undefined4)(&PTR_FUN_007a10cc);
    param_1[1] = (undefined4)(&PTR_FUN_007a1004);
    FUN_0053cff0();
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((undefined4)(param_1));
    }
    return param_1;
}

}  // namespace seed_004bfb00

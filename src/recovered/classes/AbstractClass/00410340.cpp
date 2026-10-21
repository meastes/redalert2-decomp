// 0x00410340: function not yet identified
//
// Owner: AbstractClass, virtual slot 8 (vtable +0x20) (from RTTI/vtables).
// Body: 53 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_00410340(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00410340 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" void* PTR_FUN_0079adac;
extern "C" void* PTR_FUN_0079adb4;
extern "C" void* PTR_FUN_0079adbc;
extern "C" void* PTR_FUN_0079add8;

struct Owner_00410340 { undefined4 * FUN_00410340(byte param_2); };

undefined4 * Owner_00410340::FUN_00410340(byte param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    *param_1 = (undefined4)(&PTR_FUN_0079add8);
    param_1[1] = (undefined4)(&PTR_FUN_0079adbc);
    param_1[2] = (undefined4)(&PTR_FUN_0079adb4);
    param_1[3] = (undefined4)(&PTR_FUN_0079adac);
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((undefined4)(param_1));
    }
    return param_1;
}

}  // namespace seed_00410340

// 0x00595130: function not yet identified
//
// Owner: MissionClass, virtual slot 8 (vtable +0x20) (from RTTI/vtables).
// Body: 57 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_00595130(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00595130 {

extern void __fastcall FUN_005d2530(void);
extern void  FUN_00781d3b(undefined4 param_1);
extern "C" void* PTR_FUN_007a61d4;
extern "C" void* PTR_FUN_007a61dc;
extern "C" void* PTR_FUN_007a61e4;
extern "C" void* PTR_FUN_007a6200;

struct Owner_00595130 { undefined4 * FUN_00595130(byte param_2); };

undefined4 * Owner_00595130::FUN_00595130(byte param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    *param_1 = (undefined4)(&PTR_FUN_007a6200);
    param_1[1] = (undefined4)(&PTR_FUN_007a61e4);
    param_1[2] = (undefined4)(&PTR_FUN_007a61dc);
    param_1[3] = (undefined4)(&PTR_FUN_007a61d4);
    FUN_005d2530();
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((undefined4)(param_1));
    }
    return param_1;
}

}  // namespace seed_00595130

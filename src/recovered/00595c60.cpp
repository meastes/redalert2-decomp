// 0x00595c60: function not yet identified
//
// Body: 175 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_00595c60(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00595c60 {

extern void  FUN_00781d3b(undefined4 param_1);
extern void  FUN_007825e8(LPVOID param_1);
extern "C" void* PTR_FUN_0079aafc;
extern "C" void* PTR_FUN_007a6470;

struct Owner_00595c60 { undefined4 * FUN_00595c60(byte param_2); };

undefined4 * Owner_00595c60::FUN_00595c60(byte param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    *param_1 = (undefined4)(&PTR_FUN_007a6470);
    if (param_1[3] != 0) {
        FUN_007825e8((LPVOID)(param_1[3]));
    }
    if ((param_1[9] != 0) && (*(char *)((int)param_1 + 0x12) != '\0')) {
        FUN_00781d3b((undefined4)(param_1[9]));
        *(undefined1 *)((int)param_1 + 0x12) = 0;
    }
    param_1[9] = 0;
    if (param_1[8] != 0) {
        FUN_00781d3b((undefined4)(param_1[8]));
        param_1[8] = 0;
    }
    if (((param_1 != (undefined4 *)0x0) && (param_1[1] != 0)) && (param_1[2] != 0)) {
        *(undefined4 *)(param_1[2] + 4) = param_1[1];
        *(undefined4 *)(param_1[1] + 8) = param_1[2];
        param_1[2] = 0;
        param_1[1] = 0;
    }
    *param_1 = (undefined4)(&PTR_FUN_0079aafc);
    if (((param_1 != (undefined4 *)0x0) && (param_1[1] != 0)) && (param_1[2] != 0)) {
        *(undefined4 *)(param_1[2] + 4) = param_1[1];
        *(undefined4 *)(param_1[1] + 8) = param_1[2];
        param_1[2] = 0;
        param_1[1] = 0;
    }
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((undefined4)(param_1));
    }
    return param_1;
}

}  // namespace seed_00595c60

// 0x004e2ad0: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_004e2ad0(void)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004e2ad0 {

extern undefined4 __stdcall FUN_00426c60(int *param_1, int *param_2, undefined4 *param_3);
extern "C" undefined4 DAT_0079c3d0;
extern "C" undefined4 DAT_0084c7dc;

undefined4 __stdcall FUN_004e2ad0(int unused_0)
{
    undefined4 local_4;

    FUN_00426c60((int *)(&DAT_0084c7dc), (int *)(&DAT_0079c3d0), (undefined4 *)(&local_4));
    return local_4;
}

}  // namespace seed_004e2ad0

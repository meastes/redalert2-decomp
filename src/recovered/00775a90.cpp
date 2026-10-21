// 0x00775a90: function not yet identified
//
// Owner: BlitPlain<unsigned char>, virtual slot 2 (vtable +0x8) (from RTTI/vtables).
// Body: 26 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_00775a90(undefined4 param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00775a90 {

extern undefined4  FUN_00783290(undefined4 *param_1, undefined4 *param_2, uint param_3);

void __stdcall FUN_00775a90(undefined4 param_1, undefined4 param_2, undefined4 param_3, int unused_3, int unused_4, int unused_5, int unused_6)
{
    FUN_00783290((undefined4 *)(param_1), (undefined4 *)(param_2), (uint)(param_3));
    return;
}

}  // namespace seed_00775a90

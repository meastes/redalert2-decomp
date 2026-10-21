// 0x00771070: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_00771070(undefined4 *param_1)
// Callees with accepted source:
//   FUN_00784bb8 -> src/recovered/00784bb8.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00771070 {

extern void  FUN_00784bb8(undefined4 param_1, undefined4 param_2, undefined4 param_3);

void __fastcall FUN_00771070(undefined4 *param_1)
{
    FUN_00784bb8((undefined4)(*param_1), (undefined4)(0), (undefined4)(10));
    return;
}

}  // namespace seed_00771070

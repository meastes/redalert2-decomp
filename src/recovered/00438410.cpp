// 0x00438410: function not yet identified
//
// Body: 40 bytes (frozen inventory bound).
// Referenced from 201 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_00438410(undefined4 *param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00438410 {

extern void  FUN_00781d3b(undefined4 param_1);

void __fastcall FUN_00438410(undefined4 *param_1)
{
    if (*(char *)(param_1 + 2) != '\0') {
        FUN_00781d3b((undefined4)(*param_1));
    }
    *param_1 = 0;
    param_1[1] = 0;
    *(undefined1 *)(param_1 + 2) = 0;
    return;
}

}  // namespace seed_00438410

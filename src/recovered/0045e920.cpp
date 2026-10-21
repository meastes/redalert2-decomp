// 0x0045e920: function not yet identified
//
// Body: 51 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_0045e920(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0045e920 {

extern void  FUN_00781d3b(undefined4 param_1);

void __fastcall FUN_0045e920(int param_1)
{
    if ((*(char *)(param_1 + 0x13e2) != '\0') && (*(int *)(param_1 + 0xb98) != 0)) {
        FUN_00781d3b((undefined4)(*(int *)(param_1 + 0xb98)));
        *(undefined4 *)(param_1 + 0xb98) = 0;
        *(undefined1 *)(param_1 + 0xb9c) = 0;
    }
    return;
}

}  // namespace seed_0045e920

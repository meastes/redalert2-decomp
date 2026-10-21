// 0x00426700: function not yet identified
//
// Body: 81 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_00426700(int param_1)
// Callees with accepted source:
//   FUN_004068f0 -> src/recovered/004068f0.cpp
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00426700 {

extern void  FUN_004068f0(int, int);
extern void  FUN_00781d3b(undefined4 param_1);
extern "C" char s_Freeing_loaded_image_for__s_007cf034[];

void __fastcall FUN_00426700(int param_1)
{
    if (((*(char *)(param_1 + 0x31a) != '\0') && (*(int *)(param_1 + 0xa4) != 0)) &&
          (*(char *)(param_1 + 0x31b) != '\0')) {
        FUN_004068f0((int)(s_Freeing_loaded_image_for__s_007cf034), (int)(param_1 + 100));
        FUN_00781d3b((undefined4)(*(undefined4 *)(param_1 + 0xa4)));
        *(undefined4 *)(param_1 + 0xa4) = 0;
        *(undefined1 *)(param_1 + 0xa8) = 0;
    }
    return;
}

}  // namespace seed_00426700

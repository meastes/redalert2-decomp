// 0x00408d40: function not yet identified
//
// Body: 45 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_00408d40(int param_1)
// Callees with accepted source:
//   FUN_00407380 -> src/recovered/00407380.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00408d40 {

extern void __fastcall FUN_00407380(void);

void __fastcall FUN_00408d40(int param_1)
{
    int *piVar1;

    FUN_00407380();
    piVar1 = (int *)(*(int **)(param_1 + 0x30));
    *(undefined4 *)(param_1 + 0x30) = 0;
    *piVar1 = *piVar1 + -1;
    piVar1[5] = piVar1[5] - *(int *)(param_1 + 0x1c);
    piVar1[4] = piVar1[4] & 0xfffffffd;
    return;
}

}  // namespace seed_00408d40

// 0x0046ea40: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_0046ea40(void)
// Callees with accepted source:
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0046ea40 {

extern undefined4  FUN_0078298a(undefined4 param_1);
extern "C" undefined4 DAT_0046ea60;
extern "C" undefined4 DAT_00850830;

void  FUN_0046ea40(void)
{
    int iVar1;
    undefined4 *puVar2;

    puVar2 = (undefined4 *)(&DAT_00850830);
    for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar2 = 0;
        puVar2 = (undefined4 *)(puVar2 + 1);
    }
    FUN_0078298a((undefined4)(&DAT_0046ea60));
    return;
}

}  // namespace seed_0046ea40

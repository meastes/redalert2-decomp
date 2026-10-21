// 0x00716f10: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_00716f10(void)
// Callees with accepted source:
//   FUN_00717cd0 -> src/recovered/00717cd0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00716f10 {

extern void __stdcall FUN_0040aed0(undefined4 param_1, undefined4 param_2, int param_3, code *param_4);
extern void __cdecl FUN_00717cd0(void);
extern "C" undefined4 DAT_00af3414;

void  FUN_00716f10(void)
{
    undefined *puVar1;
    int iVar2;

    puVar1 = (undefined *)(&DAT_00af3414);
    iVar2 = (int)(0x40);
    do {
        FUN_0040aed0((undefined4)(puVar1), (undefined4)(0xc), (int)(4), (code *)(FUN_00717cd0));
        puVar1 = (undefined *)(puVar1 + 0x48);
        iVar2 = (int)(iVar2 + -1);
    } while (iVar2 != 0);
    return;
}

}  // namespace seed_00716f10

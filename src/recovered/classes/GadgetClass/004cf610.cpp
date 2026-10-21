// 0x004cf610: function not yet identified
//
// Owner: GadgetClass, virtual slot 21 (vtable +0x54) (from RTTI/vtables).
// Body: 28 bytes (frozen inventory bound).
// Referenced from 20 sites (data, unconditional call).
// Ghidra prototype: void __fastcall FUN_004cf610(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004cf610 {

extern "C" undefined4 DAT_00865ff8;

void __fastcall FUN_004cf610(int param_1)
{
    if (DAT_00865ff8 == param_1) {
        *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) & 0xfffffeff;
        DAT_00865ff8 = 0;
    }
    return;
}

}  // namespace seed_004cf610

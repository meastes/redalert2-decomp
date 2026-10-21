// 0x006ebe90: function not yet identified
//
// Owner: ToolTipManager, virtual slot 4 (vtable +0x10) (from RTTI/vtables).
// Body: 24 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_006ebe90(int param_1)
// Callees with accepted source:
//   FUN_004068f0 -> src/recovered/004068f0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006ebe90 {

extern void  FUN_004068f0(int, int);
extern "C" char s_ToolTip___s_007f85b0[];

void __stdcall FUN_006ebe90(int param_1)
{
    FUN_004068f0((int)(s_ToolTip___s_007f85b0), (int)(param_1 + 0x10));
    return;
}

}  // namespace seed_006ebe90

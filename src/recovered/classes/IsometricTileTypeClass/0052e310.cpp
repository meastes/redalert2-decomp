// 0x0052e310: function not yet identified
//
// Owner: IsometricTileTypeClass, virtual slot 10 (vtable +0x28) (from RTTI/vtables).
// Body: 65 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __thiscall FUN_0052e310(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0052e310 {

extern "C" undefined4 DAT_008661e4;

struct Owner_0052e310 { void FUN_0052e310(int param_2, int unused_1); };

void Owner_0052e310::FUN_0052e310(int param_2, int unused_1)
{
    int param_1 = (int)this;
    if (*(int *)(param_1 + 0x28c) == param_2) {
        *(undefined4 *)(param_1 + 0x28c) = 0;
    }
    if (*(int *)(param_1 + 0x298) != -1) {
        if (*(int *)(DAT_008661e4 + *(int *)(param_1 + 0x298) * 4) == param_2) {
            *(undefined4 *)(param_1 + 0x298) = 0xffffffff;
        }
    }
    return;
}

}  // namespace seed_0052e310

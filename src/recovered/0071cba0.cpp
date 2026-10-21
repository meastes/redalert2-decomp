// 0x0071cba0: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: uint __fastcall FUN_0071cba0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0071cba0 {

uint __fastcall FUN_0071cba0(int param_1)
{
    if (*(ushort **)(param_1 + 0x1f8) != (ushort *)0x0) {
        return (uint)**(ushort **)(param_1 + 0x1f8);
    }
    return 0xffffffff;
}

}  // namespace seed_0071cba0

// 0x00638700: function not yet identified
//
// Body: 24 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: uint __fastcall FUN_00638700(uint *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00638700 {

uint __fastcall FUN_00638700(uint *param_1)
{
    uint uVar1;

    uVar1 = (uint)(*param_1 * 0x41c64e6d + 0x3039);
    *param_1 = uVar1;
    return uVar1 >> 10 & 0x7fff;
}

}  // namespace seed_00638700

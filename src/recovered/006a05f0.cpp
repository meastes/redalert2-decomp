// 0x006a05f0: function not yet identified
//
// Body: 8 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_006a05f0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006a05f0 {

extern "C" undefined4 DAT_00abe2c8;

undefined4 __fastcall FUN_006a05f0(int param_1)
{
    return (&DAT_00abe2c8)[param_1];
}

}  // namespace seed_006a05f0

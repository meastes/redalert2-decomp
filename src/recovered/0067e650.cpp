// 0x0067e650: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_0067e650(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0067e650 {

extern "C" undefined4 DAT_00abcd6c;

int __fastcall FUN_0067e650(int param_1)
{
    return DAT_00abcd6c * param_1 + 1;
}

}  // namespace seed_0067e650

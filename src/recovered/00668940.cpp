// 0x00668940: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: bool __fastcall FUN_00668940(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00668940 {

bool __fastcall FUN_00668940(int param_1)
{
    return *(uint *)(param_1 + 0x2c) < *(uint *)(*(int *)(param_1 + 0x24) + 0xa0);
}

}  // namespace seed_00668940

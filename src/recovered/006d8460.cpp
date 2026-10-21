// 0x006d8460: function not yet identified
//
// Body: 15 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: bool __fastcall FUN_006d8460(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006d8460 {

bool __fastcall FUN_006d8460(int param_1)
{
    return *(int *)(param_1 + 0x100) != -1;
}

}  // namespace seed_006d8460

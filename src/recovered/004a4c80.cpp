// 0x004a4c80: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: bool FUN_004a4c80(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004a4c80 {

bool __stdcall FUN_004a4c80(int param_1)
{
    return *(int *)(param_1 + 0x50) != 0;
}

}  // namespace seed_004a4c80

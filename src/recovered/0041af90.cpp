// 0x0041af90: function not yet identified
//
// Body: 23 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: bool FUN_0041af90(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0041af90 {

bool __stdcall FUN_0041af90(int param_1)
{
    return *(char *)(*(int *)(param_1 + 4) + 0xba4) != '\0';
}

}  // namespace seed_0041af90

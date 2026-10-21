// 0x00773690: function not yet identified
//
// Owner: WWMouseClass, virtual slot 2 (vtable +0x8) (from RTTI/vtables).
// Body: 11 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: bool __fastcall FUN_00773690(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00773690 {

bool __fastcall FUN_00773690(int param_1)
{
    return *(int *)(param_1 + 0xc) < 0;
}

}  // namespace seed_00773690

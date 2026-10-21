// 0x005d4f10: function not yet identified
//
// Owner: ObjectClass, virtual slot 17 (vtable +0x44) (from RTTI/vtables).
// Body: 11 bytes (frozen inventory bound).
// Referenced from 20 sites (data).
// Ghidra prototype: bool __fastcall FUN_005d4f10(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005d4f10 {

bool __fastcall FUN_005d4f10(int param_1)
{
    return *(char *)(param_1 + 0x7d) == '\0';
}

}  // namespace seed_005d4f10

// 0x004a4bf0: function not yet identified
//
// Owner: LocomotionClass, virtual slot 4 (vtable +0x10) (from RTTI/vtables).
// Body: 17 bytes (frozen inventory bound).
// Referenced from 12 sites (data).
// Ghidra prototype: bool FUN_004a4bf0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004a4bf0 {

bool __stdcall FUN_004a4bf0(int param_1)
{
    return *(char *)(param_1 + 0x11) == '\0';
}

}  // namespace seed_004a4bf0

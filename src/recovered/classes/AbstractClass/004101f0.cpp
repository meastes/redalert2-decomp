// 0x004101f0: function not yet identified
//
// Owner: AbstractClass, virtual slot 4 (vtable +0x10) (from RTTI/vtables).
// Body: 17 bytes (frozen inventory bound).
// Referenced from 74 sites (data).
// Ghidra prototype: bool FUN_004101f0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004101f0 {

bool __stdcall FUN_004101f0(int param_1)
{
    return *(char *)(param_1 + 0x20) == '\0';
}

}  // namespace seed_004101f0

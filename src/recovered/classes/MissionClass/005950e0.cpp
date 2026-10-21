// 0x005950e0: function not yet identified
//
// Owner: MissionClass, virtual slot 121 (vtable +0x1e4) (from RTTI/vtables).
// Body: 15 bytes (frozen inventory bound).
// Referenced from 8 sites (data).
// Ghidra prototype: bool __fastcall FUN_005950e0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005950e0 {

bool __fastcall FUN_005950e0(int param_1)
{
    return *(int *)(param_1 + 0x9c) != -1;
}

}  // namespace seed_005950e0

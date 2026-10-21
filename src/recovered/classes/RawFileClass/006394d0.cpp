// 0x006394d0: function not yet identified
//
// Owner: RawFileClass, virtual slot 6 (vtable +0x18) (from RTTI/vtables).
// Body: 12 bytes (frozen inventory bound).
// Referenced from 3 sites (computed call, data).
// Ghidra prototype: bool __fastcall FUN_006394d0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006394d0 {

bool __fastcall FUN_006394d0(int param_1)
{
    return *(int *)(param_1 + 0x10) != -1;
}

}  // namespace seed_006394d0

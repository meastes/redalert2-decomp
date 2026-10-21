// 0x004226a0: function not yet identified
//
// Owner: AnimClass, virtual slot 29 (vtable +0x74) (from RTTI/vtables).
// Body: 39 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_004226a0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004226a0 {

undefined4 __fastcall FUN_004226a0(int param_1)
{
    if (*(int *)(param_1 + 0xb4) != 0) {
        return 2;
    }
    if (*(int *)(param_1 + 0xb0) != 0) {
        return *(undefined4 *)(*(int *)(param_1 + 0xb0) + 800);
    }
    return 3;
}

}  // namespace seed_004226a0

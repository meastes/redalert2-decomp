// 0x0060cc70: function not yet identified
//
// Owner: ParticleSystemClass, virtual slot 17 (vtable +0x44) (from RTTI/vtables).
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_0060cc70(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0060cc70 {

undefined4 __fastcall FUN_0060cc70(int param_1)
{
    if ((*(char *)(param_1 + 0xe4) != '\0') && (*(int *)(param_1 + 0xb8) == 0)) {
        return 1;
    }
    return 0;
}

}  // namespace seed_0060cc70

// 0x0044e570: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0044e570(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0044e570 {

extern "C" undefined4 DAT_00a40774;

void __fastcall FUN_0044e570(int param_1)
{
    if ((DAT_00a40774 == 0) && (*(char *)(*(int *)(param_1 + 0x418) + 0x1358) != '\0')) {
        *(undefined4 *)(param_1 + 0x4ec) = 0;
    }
    return;
}

}  // namespace seed_0044e570

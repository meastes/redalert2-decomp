// 0x00509470: function not yet identified
//
// Body: 51 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_00509470(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00509470 {

undefined4 __fastcall FUN_00509470(int param_1)
{
    int iVar1;

    if ((*(char *)(*(int *)(param_1 + 0x5a8) + 0xc16) != '\0') &&
          ((((iVar1 = *(int *)(param_1 + 0x5ac), iVar1 == 0x1b || (iVar1 == 0x1c)) || (iVar1 == 0x1d)) ||
            (iVar1 == 0x1e)))) {
        return 1;
    }
    return 0;
}

}  // namespace seed_00509470

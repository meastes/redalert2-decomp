// 0x005a9bf0: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: uint __fastcall FUN_005a9bf0(ushort *param_1,ushort *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005a9bf0 {

uint __fastcall FUN_005a9bf0(ushort *param_1, ushort *param_2)
{
    if (*param_1 < *param_2) {
        return 0xffffffff;
    }
    return (uint)(*param_2 < *param_1);
}

}  // namespace seed_005a9bf0

// 0x00637530: function not yet identified
//
// Owner: RadSiteClass, virtual slot 3 (vtable +0xc) (from RTTI/vtables).
// Body: 56 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_00637530(undefined4 param_1,undefined4 *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00637530 {

extern "C" undefined4 DAT_007a1e10;
extern "C" undefined4 DAT_007a1e14;
extern "C" undefined4 DAT_007a1e18;
extern "C" undefined4 DAT_007a1e1c;

undefined4 __stdcall FUN_00637530(undefined4 param_1, undefined4 *param_2)
{
    if (param_2 == (undefined4 *)0x0) {
        return 0x80004003;
    }
    *param_2 = DAT_007a1e10;
    param_2[1] = DAT_007a1e14;
    param_2[2] = DAT_007a1e18;
    param_2[3] = DAT_007a1e1c;
    return 0;
}

}  // namespace seed_00637530

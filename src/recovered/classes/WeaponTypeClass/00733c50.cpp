// 0x00733c50: function not yet identified
//
// Owner: WeaponTypeClass, virtual slot 3 (vtable +0xc) (from RTTI/vtables).
// Body: 56 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_00733c50(undefined4 param_1,undefined4 *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00733c50 {

extern "C" undefined4 DAT_007a1da0;
extern "C" undefined4 DAT_007a1da4;
extern "C" undefined4 DAT_007a1da8;
extern "C" undefined4 DAT_007a1dac;

undefined4 __stdcall FUN_00733c50(undefined4 param_1, undefined4 *param_2)
{
    if (param_2 == (undefined4 *)0x0) {
        return 0x80004003;
    }
    *param_2 = DAT_007a1da0;
    param_2[1] = DAT_007a1da4;
    param_2[2] = DAT_007a1da8;
    param_2[3] = DAT_007a1dac;
    return 0;
}

}  // namespace seed_00733c50

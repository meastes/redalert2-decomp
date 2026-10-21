// 0x0067e740: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 FUN_0067e740(uint param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0067e740 {

extern "C" undefined4 DAT_00a4033c;
extern "C" undefined4 DAT_00a40348;

undefined4 __stdcall FUN_0067e740(uint param_1)
{
    if (param_1 < DAT_00a40348) {
        return *(undefined4 *)(*(int *)(DAT_00a4033c + param_1 * 4) + 0xb8);
    }
    return 0;
}

}  // namespace seed_0067e740

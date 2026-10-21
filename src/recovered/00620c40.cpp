// 0x00620c40: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: char * __fastcall FUN_00620c40(uint param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00620c40 {

extern "C" undefined4 DAT_00a35dd4;
extern "C" undefined4 DAT_00a35de0;
extern "C" char s__none__007cdecc[];

char * __fastcall FUN_00620c40(uint param_1)
{
    if (param_1 < DAT_00a35de0) {
        return (char *)(*(int *)(DAT_00a35dd4 + param_1 * 4) + 0x24);
    }
    return s__none__007cdecc;
}

}  // namespace seed_00620c40

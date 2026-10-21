// 0x004b4900: function not yet identified
//
// Body: 34 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined * __fastcall FUN_004b4900(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_004b4900 {

extern undefined4  FUN_007820f4(int, int, int, int);
extern "C" undefined4 DAT_00855960;
extern "C" char s__d__s_007d6510[];

undefined * __fastcall FUN_004b4900(undefined4 *param_1)
{
    FUN_007820f4((int)(&DAT_00855960), (int)(s__d__s_007d6510), (int)(*param_1), (int)(param_1[1] + 0x24));
    return (unsigned char *)(&DAT_00855960);
}

}  // namespace seed_004b4900

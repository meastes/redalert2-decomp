// 0x006ee400: function not yet identified
//
// Body: 8 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined * __fastcall FUN_006ee400(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_006ee400 {

extern "C" void* PTR_s_Volatile_007f85c0;

undefined * __fastcall FUN_006ee400(int param_1)
{
    return (unsigned char *)((&PTR_s_Volatile_007f85c0)[param_1]);
}

}  // namespace seed_006ee400

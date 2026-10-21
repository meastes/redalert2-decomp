// 0x004815f0: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined * __fastcall FUN_004815f0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_004815f0 {

extern "C" void* PTR_s_ADATA_007d30dc;

undefined * __fastcall FUN_004815f0(int param_1)
{
    if ((param_1 >= 0) && (param_1 < 3)) {
        return (unsigned char *)((&PTR_s_ADATA_007d30dc)[param_1]);
    }
    return (undefined *)0x0;
}

}  // namespace seed_004815f0

// 0x00594e10: function not yet identified
//
// Body: 21 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: char * __fastcall FUN_00594e10(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_00594e10 {

extern "C" void* PTR_s_Sleep_007cd774;
extern "C" char s__none__007cdecc[];

char * __fastcall FUN_00594e10(int *param_1)
{
    if (*param_1 == -1) {
        return s__none__007cdecc;
    }
    return (char *)((&PTR_s_Sleep_007cd774)[*param_1]);
}

}  // namespace seed_00594e10

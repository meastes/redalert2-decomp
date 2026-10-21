// 0x00595020: function not yet identified
//
// Body: 19 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: char * __fastcall FUN_00595020(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_00595020 {

extern "C" void* PTR_s_Sleep_007cd774;
extern "C" char s__none__007cdecc[];

char * __fastcall FUN_00595020(int param_1)
{
    if (param_1 != -1) {
        return (char *)((&PTR_s_Sleep_007cd774)[param_1]);
    }
    return s__none__007cdecc;
}

}  // namespace seed_00595020

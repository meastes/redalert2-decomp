// 0x007856a2: function not yet identified
//
// Body: 11 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void FUN_007856a2(undefined4 param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
#include "shared/win32_types.hpp"

namespace seed_007856a2 {

extern unsigned int  FUN_00785678(LPCSTR param_1);

void  FUN_007856a2(unsigned int param_1)
{
    FUN_00785678((LPCSTR)(param_1));
    return;
}

}  // namespace seed_007856a2

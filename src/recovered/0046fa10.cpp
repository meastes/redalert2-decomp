// 0x0046fa10: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void FUN_0046fa10(void)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0046fa10 {

extern "C" __declspec(dllimport) undefined4 __stdcall CreateFileA(int, int, int, int, int, int, int);  // @ref __imp__CreateFileA@28=0079a1b0
extern "C" char s_____vwin32_007d2494[];

void __stdcall FUN_0046fa10(int unused_0)
{
    CreateFileA((int)(s_____vwin32_007d2494), (int)(0), (int)(0), (int)((LPSECURITY_ATTRIBUTES)0x0), (int)(0), (int)(0x4000000), (int)((HANDLE)0x0));
    return;
}

}  // namespace seed_0046fa10

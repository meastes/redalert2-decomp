// 0x00773660: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void FUN_00773660(void)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00773660 {

extern "C" __declspec(dllimport) undefined4 __stdcall ReleaseMutex(int);  // @ref __imp__ReleaseMutex@4=0079a190
extern "C" undefined4 DAT_00b2af60;

void  FUN_00773660(void)
{
    ReleaseMutex((int)(DAT_00b2af60));
    return;
}

}  // namespace seed_00773660

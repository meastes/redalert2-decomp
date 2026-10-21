// 0x00773630: function not yet identified
//
// Body: 48 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void FUN_00773630(void)
// Callees with accepted source:
//   FUN_004068f0 -> src/recovered/004068f0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00773630 {

extern void  FUN_004068f0(int, int, int);
extern "C" __declspec(dllimport) undefined4 __stdcall WaitForSingleObject(int, int);  // @ref __imp__WaitForSingleObject@8=0079a1d0
extern "C" undefined4 DAT_00b2af60;
extern "C" char s_D__Ra2_wwmous_cpp_00801358[];
extern "C" char s_Warning__Probable_deadlock_occur_00801318[];

void  FUN_00773630(void)
{
    DWORD DVar1;

    DVar1 = (DWORD)(WaitForSingleObject((int)(DAT_00b2af60), (int)(10000)));
    if (DVar1 == 0x102) {
        FUN_004068f0((int)(s_Warning__Probable_deadlock_occur_00801318), (int)(s_D__Ra2_wwmous_cpp_00801358), (int)(0x4fd));
    }
    return;
}

}  // namespace seed_00773630

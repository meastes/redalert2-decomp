// 0x004919b0: function not yet identified
//
// Body: 88 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_004919b0(int param_1)
// Callees with accepted source:
//   FUN_004068f0 -> src/recovered/004068f0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_004919b0 {

extern void  FUN_004068f0(int);
extern void  FUN_004068f0(int, int);
extern "C" __declspec(dllimport) undefined4 __stdcall MapViewOfFileEx(int, int, int, int, int, int);  // @ref __imp__MapViewOfFileEx@24=0079a22c
extern "C" undefined4 DAT_00851b3c;
extern "C" char s_COPYPROTECTION___Received_messag_007d5274[];
extern "C" char s_The_message_says___s_007d523c[];
extern "C" char s_______MapViewOfFileEx___Failed__007d5254[];

void __fastcall FUN_004919b0(int param_1)
{
    if (*(int *)(param_1 + 4) == 0xbeef) {
        FUN_004068f0((int)(s_COPYPROTECTION___Received_messag_007d5274));
        DAT_00851b3c = MapViewOfFileEx((int)(*(HANDLE *)(param_1 + 0xc)), (int)(0xf001f), (int)(0), (int)(0), (int)(0), (int)((LPVOID)0x0));
        if ((uint)(DAT_00851b3c) == (uint)((LPVOID)0x0)) {
            FUN_004068f0((int)(s_______MapViewOfFileEx___Failed__007d5254));
            return;
        }
        FUN_004068f0((int)(s_The_message_says___s_007d523c), (int)(DAT_00851b3c));
    }
    return;
}

}  // namespace seed_004919b0

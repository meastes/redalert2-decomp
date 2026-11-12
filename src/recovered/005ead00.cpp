// 0x005ead00: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_005ead00(HWND param_1,UINT param_2,WPARAM param_3,LPARAM param_4)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005ead00 {

extern "C" __declspec(dllimport) unsigned int __stdcall DefWindowProcA(int, int, int, int);  // @ref __imp__DefWindowProcA@16=0079a388

void __stdcall FUN_005ead00(void * param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    DefWindowProcA((int)(param_1), (int)(param_2), (int)(param_3), (int)(param_4));
    return;
}

}  // namespace seed_005ead00

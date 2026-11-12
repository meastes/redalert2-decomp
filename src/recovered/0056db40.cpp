// 0x0056db40: function not yet identified
//
// Body: 33 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0056db40(short *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0056db40 {

extern "C" unsigned int DAT_0084e804;
extern "C" unsigned int DAT_00a70a24;

void __fastcall FUN_0056db40(short *param_1)
{
    *(unsigned char *)((param_1[1] * DAT_0084e804 + (int)*param_1) * 0x50 + 0x45 + DAT_00a70a24) = 0;
    return;
}

}  // namespace seed_0056db40

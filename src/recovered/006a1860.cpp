// 0x006a1860: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_006a1860(int param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006a1860 {

extern "C" unsigned int DAT_008323cc;

void __fastcall FUN_006a1860(int param_1, unsigned int param_2, unsigned int param_3)
{
    *(unsigned int *)(param_1 + 0x24) = param_2;
    *(unsigned int *)(param_1 + 0x50) = DAT_008323cc;
    *(unsigned int *)(param_1 + 0x20) = param_3;
    *(unsigned char *)(param_1 + 0x2d) = 0;
    *(unsigned int *)(param_1 + 0x30) = 0;
    return;
}

}  // namespace seed_006a1860

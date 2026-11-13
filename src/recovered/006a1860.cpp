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

void __fastcall FUN_006a1860(int object_address, unsigned int unknown_0x24, unsigned int unknown_0x20)
{
    *(unsigned int *)(object_address + 0x24) = unknown_0x24;
    *(unsigned int *)(object_address + 0x50) = DAT_008323cc;
    *(unsigned int *)(object_address + 0x20) = unknown_0x20;
    *(unsigned char *)(object_address + 0x2d) = 0;
    *(unsigned int *)(object_address + 0x30) = 0;
    return;
}

}  // namespace seed_006a1860

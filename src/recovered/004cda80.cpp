// 0x004cda80: function not yet identified
//
// Body: 31 bytes (frozen inventory bound).
// Referenced from 4 sites (data).
// Ghidra prototype: void __fastcall FUN_004cda80(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004cda80 {

void __fastcall FUN_004cda80(int param_1)
{
    *(unsigned int *)(param_1 + 0x4b4) = 0xffffffff;
    *(unsigned int *)(param_1 + 0x4b8) = 0;
    *(unsigned int *)(param_1 + 0x4bc) = 0;
    *(unsigned char *)(param_1 + 0x4c1) = 0;
    return;
}

}  // namespace seed_004cda80

// 0x0073c040: function not yet identified
//
// Body: 34 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0073c040(undefined4 param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0073c040 {

extern unsigned int  FUN_00784130(unsigned int *param_1, char param_2);

void __fastcall FUN_0073c040(unsigned int param_1)
{
    unsigned char *puVar1;

    for (puVar1 = (unsigned char *)FUN_00784130((unsigned int *)(param_1), (char)(0x20)); puVar1 != (unsigned char *)0x0;
            puVar1 = (unsigned char *)FUN_00784130((unsigned int *)(puVar1), (char)(0x20))) {
        *puVar1 = 0x5f;
    }
    return;
}

}  // namespace seed_0073c040

// 0x00663220: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_00663220(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00663220 {

extern "C" unsigned int _DAT_00ab6e88;

void __fastcall FUN_00663220(int param_1)
{
    unsigned int *puVar1;
    int iVar2;

    puVar1 = (unsigned int *)(param_1 + 0x632);
    iVar2 = (int)(0x65);
    do {
        *puVar1 = _DAT_00ab6e88;
        puVar1 = (unsigned int *)(puVar1 + 1);
        iVar2 = (int)(iVar2 + -1);
    } while (iVar2 != 0);
    return;
}

}  // namespace seed_00663220

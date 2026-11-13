// 0x006bd960: function not yet identified
//
// Body: 48 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_006bd960(int param_1,int param_2,char param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006bd960 {

struct Owner_006bd960 { void FUN_006bd960(int param_2, char param_3); };

void Owner_006bd960::FUN_006bd960(int param_2, char param_3)
{
    int param_1 = (int)this;
    unsigned int uVar1;
    int iVar2;

    if (param_3 != '\0') {
        uVar1 = (unsigned int)(*(unsigned int *)(param_2 + 4));
        for (iVar2 = *(int *)(param_1 + 0x54); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x4c8)) {
            *(unsigned int *)(iVar2 + 0xd8) = uVar1;
        }
        *(unsigned char *)(param_1 + 0x80) = 1;
    }
    return;
}

}  // namespace seed_006bd960

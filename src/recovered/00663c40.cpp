// 0x00663c40: function not yet identified
//
// Body: 34 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: bool __thiscall FUN_00663c40(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00663c40 {

extern unsigned int  FUN_00781f20(unsigned char *param_1, unsigned char *param_2);

struct Owner_00663c40 { bool FUN_00663c40(int param_2); };

bool Owner_00663c40::FUN_00663c40(int param_2)
{
    int param_1 = (int)this;
    int iVar1;

    iVar1 = (int)(FUN_00781f20((unsigned char *)(*(unsigned int *)(param_1 + 0x304)), (unsigned char *)(*(unsigned int *)(param_2 + 0x304))));
    return iVar1 == 0;
}

}  // namespace seed_00663c40

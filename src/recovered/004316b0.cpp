// 0x004316b0: function not yet identified
//
// Body: 88 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall FUN_004316b0(int param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004316b0 {

struct Callee_004314b0 { unsigned int FUN_004314b0(unsigned short *param_2, int *param_3, int *param_4, int param_5); };

struct Owner_004316b0 { unsigned int FUN_004316b0(unsigned int param_2, unsigned int param_3); };

unsigned int Owner_004316b0::FUN_004316b0(unsigned int param_2, unsigned int param_3)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0x40) != '\0') {
        *(unsigned int *)(param_1 + 0x2c) = 2;
        ((Callee_004314b0*)(param_1))->FUN_004314b0((unsigned short *)(param_2), (int *)(&param_3), (int *)(0), (int)(param_3));
        *(unsigned int *)(param_1 + 0x2c) = 1;
        return param_3;
    }
    ((Callee_004314b0*)(param_1))->FUN_004314b0((unsigned short *)(param_2), (int *)(&param_3), (int *)(0), (int)(param_3));
    return param_3;
}

}  // namespace seed_004316b0

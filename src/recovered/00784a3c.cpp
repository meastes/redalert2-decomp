// 0x00784a3c: function not yet identified
//
// Body: 11 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void FUN_00784a3c(undefined4 param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00784a3c {

extern unsigned int  FUN_00784a0b(unsigned int *param_1);

void  FUN_00784a3c(unsigned int param_1)
{
    FUN_00784a0b((unsigned int *)(param_1));
    return;
}

}  // namespace seed_00784a3c

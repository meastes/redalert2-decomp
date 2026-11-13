// 0x0078469d: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void FUN_0078469d(undefined4 param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0078469d {

extern unsigned int  FUN_0078969b(void);

void  FUN_0078469d(unsigned int param_1)
{
    int iVar1;

    iVar1 = (int)(FUN_0078969b());
    *(unsigned int *)(iVar1 + 0x14) = param_1;
    return;
}

}  // namespace seed_0078469d

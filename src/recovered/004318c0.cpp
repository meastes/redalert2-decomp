// 0x004318c0: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall FUN_004318c0(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004318c0 {

struct Owner_004318c0 { unsigned int FUN_004318c0(unsigned int param_2); };

unsigned int Owner_004318c0::FUN_004318c0(unsigned int param_2)
{
    int param_1 = (int)this;
    unsigned int uVar1;

    uVar1 = (unsigned int)(*(unsigned int *)(param_1 + 0x28));
    *(unsigned int *)(param_1 + 0x28) = param_2;
    return uVar1;
}

}  // namespace seed_004318c0

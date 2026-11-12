// 0x004314a0: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined1 __thiscall FUN_004314a0(int param_1,undefined1 param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004314a0 {

struct Owner_004314a0 { unsigned char FUN_004314a0(unsigned char param_2); };

unsigned char Owner_004314a0::FUN_004314a0(unsigned char param_2)
{
    int param_1 = (int)this;
    unsigned char uVar1;

    uVar1 = (unsigned char)(*(unsigned char *)(param_1 + 0x40));
    *(unsigned char *)(param_1 + 0x40) = param_2;
    return uVar1;
}

}  // namespace seed_004314a0

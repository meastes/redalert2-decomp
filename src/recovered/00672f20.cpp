// 0x00672f20: function not yet identified
//
// Body: 39 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall FUN_00672f20(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00672f20 {

struct Owner_00672f20 { void FUN_00672f20(int param_2); };

void Owner_00672f20::FUN_00672f20(int param_2)
{
    int param_1 = (int)this;
    unsigned short *puVar1;

    if (param_2 < 7) {
        puVar1 = (unsigned short *)(param_1 + 0x3022 + param_2 * 2);
        param_2 = (int)(7 - param_2);
        do {
            *puVar1 = puVar1[1];
            puVar1 = (unsigned short *)(puVar1 + 1);
            param_2 = (int)(param_2 + -1);
        } while (param_2 != 0);
    }
    return;
}

}  // namespace seed_00672f20

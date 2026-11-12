// 0x006633e0: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_006633e0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006633e0 {

extern "C" unsigned int DAT_00ab6e88;

struct Owner_006633e0 { void FUN_006633e0(int param_2); };

void Owner_006633e0::FUN_006633e0(int param_2)
{
    int param_1 = (int)this;
    *(unsigned int *)(param_1 + 0x632 + param_2 * 4) = DAT_00ab6e88;
    return;
}

}  // namespace seed_006633e0

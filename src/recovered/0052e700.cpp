// 0x0052e700: function not yet identified
//
// Body: 27 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: uint __thiscall FUN_0052e700(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0052e700 {

struct Owner_0052e700 { unsigned int FUN_0052e700(int param_2); };

unsigned int Owner_0052e700::FUN_0052e700(int param_2)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0xc) == '\0') {
        return 0;
    }
    return (unsigned int)(param_2 - *(int *)(param_1 + 4)) >> 2;
}

}  // namespace seed_0052e700

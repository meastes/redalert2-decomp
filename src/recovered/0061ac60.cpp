// 0x0061ac60: function not yet identified
//
// Body: 27 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: uint __thiscall FUN_0061ac60(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0061ac60 {

struct Owner_0061ac60 { unsigned int FUN_0061ac60(int param_2); };

unsigned int Owner_0061ac60::FUN_0061ac60(int param_2)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0xc) == '\0') {
        return 0;
    }
    return (unsigned int)(param_2 - *(int *)(param_1 + 4)) >> 2;
}

}  // namespace seed_0061ac60

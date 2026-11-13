// 0x00613d40: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall unknown_set_90_94_00613d40(int param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00613d40 {

struct Owner_00613d40 { void unknown_set_90_94_00613d40(unsigned int first, unsigned int second); };

void Owner_00613d40::unknown_set_90_94_00613d40(unsigned int first, unsigned int second)
{
    int self = (int)this;
    *(unsigned int *)(self + 0x90) = first;
    *(unsigned int *)(self + 0x94) = second;
    *(unsigned char *)(self + 0x98) = 1;
    return;
}

}  // namespace seed_00613d40

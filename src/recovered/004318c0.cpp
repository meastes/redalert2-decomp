// 0x004318c0: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall Set_Tab_Width_004318c0(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004318c0 {

struct Owner_004318c0 { unsigned int Set_Tab_Width_004318c0(unsigned int width); };

unsigned int Owner_004318c0::Set_Tab_Width_004318c0(unsigned int width)
{
    int self = (int)this;
    unsigned int previous;

    previous = (unsigned int)(*(unsigned int *)(self + 0x28));
    *(unsigned int *)(self + 0x28) = width;
    return previous;
}

}  // namespace seed_004318c0

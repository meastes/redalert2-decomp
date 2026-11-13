// 0x0059e260: function not yet identified
//
// Body: 43 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall unknown_set_2724_0059e260(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5 )
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0059e260 {

struct Owner_0059e260 { void unknown_set_2724_0059e260(unsigned int a, unsigned int b, unsigned int c, unsigned int d); };

void Owner_0059e260::unknown_set_2724_0059e260(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    int self = (int)this;
    *(unsigned int *)(self + 0x2724) = a;
    *(unsigned int *)(self + 0x2728) = b;
    *(unsigned int *)(self + 0x272c) = c;
    *(unsigned int *)(self + 0x2730) = d;
    return;
}

}  // namespace seed_0059e260

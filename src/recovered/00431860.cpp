// 0x00431860: function not yet identified
//
// Body: 86 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall Bold_Text_Dimensions_00431860(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5 )
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00431860 {

struct Callee_004314b0 { unsigned int Get_Text_Area_004314b0(unsigned short *, int *, int *, int); };

struct Owner_00431860 { void Bold_Text_Dimensions_00431860(unsigned int text, unsigned int width, unsigned int height, unsigned int limit); };

void Owner_00431860::Bold_Text_Dimensions_00431860(unsigned int text, unsigned int width, unsigned int height, unsigned int limit)
{
    int self = (int)this;
    if (*(char *)(self + 0x40) != '\0') {
        *(unsigned int *)(self + 0x2c) = 2;
        ((Callee_004314b0*)(self))->Get_Text_Area_004314b0((unsigned short *)(text), (int *)(width), (int *)(height), (int)(limit));
        *(unsigned int *)(self + 0x2c) = 1;
        return;
    }
    ((Callee_004314b0*)(self))->Get_Text_Area_004314b0((unsigned short *)(text), (int *)(width), (int *)(height), (int)(limit));
    return;
}

}  // namespace seed_00431860

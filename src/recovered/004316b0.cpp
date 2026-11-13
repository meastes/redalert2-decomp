// 0x004316b0: function not yet identified
//
// Body: 88 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall Bold_String_Pixel_Width_004316b0(int param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004316b0 {

struct Callee_004314b0 { unsigned int Get_Text_Area_004314b0(unsigned short *, int *, int *, int); };

struct Owner_004316b0 { unsigned int Bold_String_Pixel_Width_004316b0(unsigned int text, unsigned int width); };

unsigned int Owner_004316b0::Bold_String_Pixel_Width_004316b0(unsigned int text, unsigned int width)
{
    int self = (int)this;
    if (*(char *)(self + 0x40) != '\0') {
        *(unsigned int *)(self + 0x2c) = 2;
        ((Callee_004314b0*)(self))->Get_Text_Area_004314b0((unsigned short *)(text), (int *)(&width), (int *)(0), (int)(width));
        *(unsigned int *)(self + 0x2c) = 1;
        return width;
    }
    ((Callee_004314b0*)(self))->Get_Text_Area_004314b0((unsigned short *)(text), (int *)(&width), (int *)(0), (int)(width));
    return width;
}

}  // namespace seed_004316b0

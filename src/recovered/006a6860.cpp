// 0x006a6860: function not yet identified
//
// Body: 81 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall Isometric_To_Rectangular_006a6860(int param_1,int param_2,int *param_3,int *param_4)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006a6860 {

void __fastcall Isometric_To_Rectangular_006a6860(int x, int y, int *out_x, int *out_y)
{
    *out_x = ((y * 2 + x) * 0xf) / 0x240 + -0x10000;
    *out_y = ((y * 2 - x) * 0xf) / 0x240 + 0x10000;
    return;
}

}  // namespace seed_006a6860

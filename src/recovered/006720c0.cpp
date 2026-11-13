// 0x006720c0: function not yet identified
//
// Body: 23 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: bool __fastcall FUN_006720c0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006720c0 {

extern unsigned int  FUN_00781f20(unsigned char *param_1, unsigned char *param_2);
extern "C" char s_RandMap_Sed_007e16e8[];

bool __fastcall FUN_006720c0(int param_1)
{
    int iVar1;

    iVar1 = (int)(FUN_00781f20((unsigned char *)(param_1 + 0x58), (unsigned char *)(s_RandMap_Sed_007e16e8)));
    return iVar1 == 0;
}

}  // namespace seed_006720c0

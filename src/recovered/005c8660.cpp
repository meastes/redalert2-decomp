// 0x005c8660: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: bool __fastcall FUN_005c8660(undefined4 param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c8660 {

extern unsigned int  FUN_007837d3(unsigned short *param_1, unsigned short *param_2);
extern "C" unsigned int DAT_00a3f618;

bool __fastcall FUN_005c8660(unsigned int param_1)
{
    int iVar1;

    iVar1 = (int)(FUN_007837d3((unsigned short *)(param_1), (unsigned short *)(&DAT_00a3f618)));
    return iVar1 == 0;
}

}  // namespace seed_005c8660

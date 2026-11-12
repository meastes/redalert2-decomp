// 0x00401620: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_00401620(int *param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00401620 {

unsigned int __fastcall FUN_00401620(int *param_1, int param_2)
{
    if ((param_2 >= 0) && (param_2 < param_1[1])) {
        return *(unsigned int *)(*param_1 + 0x14 + param_2 * 0x24);
    }
    return 0;
}

}  // namespace seed_00401620

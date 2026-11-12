// 0x00763ab0: function not yet identified
//
// Body: 47 bytes (frozen inventory bound).
// Referenced from 2 sites (data).
// Ghidra prototype: undefined4 FUN_00763ab0(undefined4 param_1,int param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00763ab0 {

extern void  FUN_005c2c80(int, int, int);
extern "C" unsigned int DAT_007a7360;
extern "C" char DAT_00b2abd9;
extern "C" unsigned short u______hs_007fe1c8[];

unsigned int __stdcall FUN_00763ab0(unsigned int param_1, int param_2, unsigned int param_3)
{
    if ((DAT_00b2abd9 == '\0') && (param_2 >= 0)) {
        FUN_005c2c80((int)(DAT_007a7360), (int)(u______hs_007fe1c8), (int)(param_3));
    }
    return 0;
}

}  // namespace seed_00763ab0

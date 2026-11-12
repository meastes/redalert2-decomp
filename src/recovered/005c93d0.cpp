// 0x005c93d0: function not yet identified
//
// Body: 44 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_005c93d0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c93d0 {

extern "C" unsigned int DAT_00a72d34;
extern "C" unsigned int DAT_00a72d38;
extern "C" unsigned int DAT_00a72d3c;

unsigned int __fastcall FUN_005c93d0(int param_1)
{
    unsigned int uVar1;

    uVar1 = (unsigned int)(0xffffffff);
    if (param_1 == DAT_00a72d34) {
        return 2;
    }
    if (param_1 == DAT_00a72d38) {
        return 1;
    }
    if (param_1 == DAT_00a72d3c) {
        uVar1 = (unsigned int)(0);
    }
    return uVar1;
}

}  // namespace seed_005c93d0

// 0x005c93a0: function not yet identified
//
// Body: 45 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_005c93a0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c93a0 {

extern "C" unsigned int DAT_00a72d2c;
extern "C" unsigned int DAT_00a72d30;
extern "C" unsigned int DAT_00a72d40;
extern "C" unsigned int DAT_00a72d44;

unsigned int __fastcall FUN_005c93a0(int param_1)
{
    if ((((param_1 != 0) && (param_1 != DAT_00a72d2c)) && (param_1 != DAT_00a72d30)) &&
          ((param_1 != DAT_00a72d44 && (param_1 != DAT_00a72d40)))) {
        return 1;
    }
    return 0;
}

}  // namespace seed_005c93a0

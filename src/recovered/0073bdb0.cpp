// 0x0073bdb0: function not yet identified
//
// Body: 24 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 FUN_0073bdb0(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0073bdb0 {

extern "C" unsigned int DAT_00a3d2a4;

unsigned int  FUN_0073bdb0(void)
{
    if ((DAT_00a3d2a4 != 2) && (DAT_00a3d2a4 != 1)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_0073bdb0

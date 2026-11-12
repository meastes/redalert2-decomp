// 0x00406180: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_00406180(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406180 {

extern "C" unsigned int DAT_00830fac;
extern "C" unsigned int DAT_00830fb8;

unsigned int __fastcall FUN_00406180(int param_1)
{
    if ((DAT_00830fb8 != 0) && (*(unsigned int **)(param_1 + 0xc) == &DAT_00830fac)) {
        return *(unsigned int *)(param_1 + 8);
    }
    return 0;
}

}  // namespace seed_00406180

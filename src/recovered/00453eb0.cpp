// 0x00453eb0: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 17 sites (unconditional call).
// Ghidra prototype: int __fastcall CDTimer_Value_00453eb0(int *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00453eb0 {

extern "C" unsigned int DAT_00a40d2c;

int __fastcall CDTimer_Value_00453eb0(int *timer)
{
    int remaining;
    int elapsed;

    remaining = (int)(timer[2]);
    if (*timer != -1) {
        elapsed = (int)(DAT_00a40d2c - *timer);
        if (elapsed < remaining) {
            return remaining - elapsed;
        }
        remaining = (int)(0);
    }
    return remaining;
}

}  // namespace seed_00453eb0

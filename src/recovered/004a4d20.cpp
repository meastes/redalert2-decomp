// 0x004a4d20: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: int __fastcall FUN_004a4d20(int *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004a4d20 {

extern "C" unsigned int DAT_00a40d2c;

int __fastcall FUN_004a4d20(int *timer_words)
{
    int remaining;
    int elapsed;

    remaining = (int)(timer_words[2]);
    if (*timer_words != -1) {
        elapsed = (int)(DAT_00a40d2c - *timer_words);
        if (elapsed < remaining) {
            return remaining - elapsed;
        }
        remaining = (int)(0);
    }
    return remaining;
}

}  // namespace seed_004a4d20

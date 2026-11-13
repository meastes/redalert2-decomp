// 0x0069ed30: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_0069ed30(int *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0069ed30 {

extern "C" unsigned int DAT_00a40d2c;

void __fastcall FUN_0069ed30(int *timer_words)
{
    if (*timer_words == -1) {
        *timer_words = DAT_00a40d2c;
    }
    return;
}

}  // namespace seed_0069ed30

// 0x005c93d0: function not yet identified
//
// Body: 44 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall AI_Difficulty_005c93d0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c93d0 {

extern "C" unsigned int easy_ai_entry_00a72d34;
extern "C" unsigned int medium_ai_entry_00a72d38;
extern "C" unsigned int hard_ai_entry_00a72d3c;

unsigned int __fastcall AI_Difficulty_005c93d0(int entry)
{
    unsigned int difficulty;

    difficulty = (unsigned int)(0xffffffff);
    if (entry == easy_ai_entry_00a72d34) {
        return 2;
    }
    if (entry == medium_ai_entry_00a72d38) {
        return 1;
    }
    if (entry == hard_ai_entry_00a72d3c) {
        difficulty = (unsigned int)(0);
    }
    return difficulty;
}

}  // namespace seed_005c93d0

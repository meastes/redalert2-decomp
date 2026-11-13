// 0x005c9370: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall Is_AI_Entry_005c9370(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c9370 {

extern "C" unsigned int easy_ai_entry_00a72d34;
extern "C" unsigned int medium_ai_entry_00a72d38;
extern "C" unsigned int hard_ai_entry_00a72d3c;

unsigned int __fastcall Is_AI_Entry_005c9370(int entry)
{
    if ((entry != 0) &&
          (((entry == easy_ai_entry_00a72d34 || (entry == medium_ai_entry_00a72d38)) || (entry == hard_ai_entry_00a72d3c)))) {
        return 1;
    }
    return 0;
}

}  // namespace seed_005c9370

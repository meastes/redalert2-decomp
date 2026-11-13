// 0x005c9320: function not yet identified
//
// Body: 69 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall Is_Real_Player_Entry_005c9320(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c9320 {

extern "C" unsigned int open_entry_00a72d2c;
extern "C" unsigned int closed_entry_00a72d30;
extern "C" unsigned int easy_ai_entry_00a72d34;
extern "C" unsigned int medium_ai_entry_00a72d38;
extern "C" unsigned int hard_ai_entry_00a72d3c;
extern "C" unsigned int waiting_entry_00a72d40;
extern "C" unsigned int player_entry_00a72d44;

unsigned int __fastcall Is_Real_Player_Entry_005c9320(int entry)
{
    if (((((entry != 0) && (entry != open_entry_00a72d2c)) && (entry != closed_entry_00a72d30)) &&
            ((entry != waiting_entry_00a72d40 && (entry != player_entry_00a72d44)))) &&
          ((entry != easy_ai_entry_00a72d34 && ((entry != medium_ai_entry_00a72d38 && (entry != hard_ai_entry_00a72d3c)))))) {
        return 1;
    }
    return 0;
}

}  // namespace seed_005c9320

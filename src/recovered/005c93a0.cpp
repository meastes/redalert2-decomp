// 0x005c93a0: function not yet identified
//
// Body: 45 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall Is_Occupant_Entry_005c93a0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c93a0 {

extern "C" unsigned int open_entry_00a72d2c;
extern "C" unsigned int closed_entry_00a72d30;
extern "C" unsigned int waiting_entry_00a72d40;
extern "C" unsigned int player_entry_00a72d44;

unsigned int __fastcall Is_Occupant_Entry_005c93a0(int entry)
{
    if ((((entry != 0) && (entry != open_entry_00a72d2c)) && (entry != closed_entry_00a72d30)) &&
          ((entry != player_entry_00a72d44 && (entry != waiting_entry_00a72d40)))) {
        return 1;
    }
    return 0;
}

}  // namespace seed_005c93a0

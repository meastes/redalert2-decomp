// 0x005c96b0: function not yet identified
//
// Body: 73 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: uint __fastcall Entry_For_Kind_005c96b0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c96b0 {

extern "C" unsigned int open_entry_00a72d2c;
extern "C" unsigned int closed_entry_00a72d30;
extern "C" unsigned int easy_ai_entry_00a72d34;
extern "C" unsigned int medium_ai_entry_00a72d38;
extern "C" unsigned int hard_ai_entry_00a72d3c;
extern "C" unsigned int player_entry_00a72d44;

unsigned int __fastcall Entry_For_Kind_005c96b0(int kind)
{
    if (kind == 2) {
        return open_entry_00a72d2c;
    }
    if (kind == 3) {
        return closed_entry_00a72d30;
    }
    if (kind == 4) {
        return easy_ai_entry_00a72d34;
    }
    if (kind == 5) {
        return medium_ai_entry_00a72d38;
    }
    if (kind == 6) {
        return hard_ai_entry_00a72d3c;
    }
    return (kind != 7) - 1 & player_entry_00a72d44;
}

}  // namespace seed_005c96b0

// 0x00663490: function not yet identified
//
// Body: 79 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 unknown_player_value_00663490(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00663490 {

extern "C" unsigned int unknown_list_00a35d0c;
extern "C" unsigned int unknown_list_00a35d64;
extern "C" unsigned int DAT_00a3d290;
extern "C" unsigned int DAT_00a3d298;
extern "C" unsigned int * unknown_lobby_players_00a3fa80;

unsigned int  unknown_player_value_00663490(void)
{
    unsigned int result;
    int index;

    result = (unsigned int)(0);
    if (DAT_00a3d298 == 0) {
        if (*(int *)(DAT_00a3d290 + 0x224c) != -1) {
            return *(unsigned int *)(*(int *)(unknown_list_00a35d64 + *(int *)(DAT_00a3d290 + 0x224c) * 4) + 0x98);
        }
    }
    else {
        index = (int)(*(int *)(*unknown_lobby_players_00a3fa80 + 0x4b));
        if (index == -3) {
            index = (int)(0);
        }
        result = (unsigned int)(*(unsigned int *)(*(int *)(unknown_list_00a35d0c + index * 4) + 0xbc));
    }
    return result;
}

}  // namespace seed_00663490

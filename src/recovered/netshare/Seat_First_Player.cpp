// void __fastcall Seat_First_Player_005c8cd0(int slot) (0x005C8CD0)
// The slot index becomes the session's own slot and that slot holds the first session player
// (the host seats itself; Get_Join_Responses seats a joiner).
// @ref ?unknown_lobby_a3fa94@@3HA=00a3fa94
// @ref ?unknown_player_slots_a3fa98@@3PAPAUNodeNameType@@A=00a3fa98
// @ref ?unknown_players_a3fa7c@@3V?$DynamicVectorClass@PAUNodeNameType@@@@A=00a3fa7c
#include "shared/lobby.hpp"

void __fastcall Seat_First_Player_005c8cd0(int slot)
{
    unknown_lobby_a3fa94 = slot;
    unknown_player_slots_a3fa98[slot] = unknown_players_a3fa7c[0];
}

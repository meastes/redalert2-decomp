// 0x0074dd20: function not yet identified
//
// Body: 35 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall unknown_set_connection_status_0074dd20(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_0074dd20 {

extern "C" unsigned int wol_connection_limit_007fd324;
extern "C" int player_count_00a3fa8c;
extern "C" unsigned int wol_connection_status_00b26a2c;

void __fastcall unknown_set_connection_status_0074dd20(int index, int status)
{
    if (index < player_count_00a3fa8c) {
        if ((int)(&wol_connection_status_00b26a2c)[index] < (int)(&wol_connection_limit_007fd324)[index]) {
            (&wol_connection_status_00b26a2c)[index] = status;
        }
    }
    return;
}

}  // namespace seed_0074dd20

// 0x006d4390: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall unknown_mission_2_5_10_006d4390(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006d4390 {

unsigned int __fastcall unknown_mission_2_5_10_006d4390(int self)
{
    int mission;

    mission = (int)(*(int *)(self + 0x98));
    if (((mission != 2) && (mission != 10)) && (mission != 5)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_006d4390

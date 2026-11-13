// 0x006d43b0: function not yet identified
//
// Body: 74 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall unknown_mission_set_006d43b0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006d43b0 {

unsigned int __fastcall unknown_mission_set_006d43b0(int self)
{
    int mission;

    mission = (int)(*(int *)(self + 0x98));
    if (((((mission != 0) && (mission != 7)) && (mission != 0xd)) &&
            ((((mission != 0xe && (mission != 0x10)) &&
                ((mission != 0x12 && ((mission != 0x13 && (mission != 0x14)))))) && (mission != 0x16)))) &&
          (((mission != 0x17 && (mission != 0x1c)) && (mission != 0x18)))) {
        return 0;
    }
    return 1;
}

}  // namespace seed_006d43b0

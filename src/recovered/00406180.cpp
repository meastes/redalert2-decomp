// 0x00406180: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall Audio_Event_Handle_Type_00406180(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406180 {

extern "C" unsigned int Audio_Event_Bag_00830fac;
extern "C" unsigned int Audio_Events_Ready_00830fb8;

unsigned int __fastcall Audio_Event_Handle_Type_00406180(int handle)
{
    if ((Audio_Events_Ready_00830fb8 != 0) && (*(unsigned int **)(handle + 0xc) == &Audio_Event_Bag_00830fac)) {
        return *(unsigned int *)(handle + 8);
    }
    return 0;
}

}  // namespace seed_00406180

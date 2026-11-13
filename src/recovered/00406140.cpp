// 0x00406140: function not yet identified
//
// Body: 57 bytes (frozen inventory bound).
// Referenced from 9 sites (unconditional call).
// Ghidra prototype: int __fastcall Audio_Event_Handle_Event_00406140(int *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406140 {

extern "C" unsigned int Audio_Event_Bag_00830fac;
extern "C" unsigned int Audio_Events_Ready_00830fb8;

int __fastcall Audio_Event_Handle_Event_00406140(int *handle)
{
    int event;

    if ((Audio_Events_Ready_00830fb8 != 0) && ((unsigned int *)handle[3] == &Audio_Event_Bag_00830fac)) {
        event = (int)(*handle);
        if ((event != 0) &&
              ((handle[2] != *(int *)(event + 0x24) || (handle[1] != *(int *)(event + 0x138))))) {
            event = (int)(0);
            *handle = 0;
        }
        return event;
    }
    return 0;
}

}  // namespace seed_00406140

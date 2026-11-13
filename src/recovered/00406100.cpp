// 0x00406100: function not yet identified
//
// Body: 52 bytes (frozen inventory bound).
// Referenced from 8 sites (unconditional call).
// Ghidra prototype: void __fastcall Audio_Event_Handle_Set_00406100(int *param_1,int param_2,int param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406100 {

extern "C" unsigned int Audio_Event_Bag_00830fac;

void __fastcall Audio_Event_Handle_Set_00406100(int *handle, int event, int type)
{
    if ((unsigned int *)handle[3] == &Audio_Event_Bag_00830fac) {
        *handle = event;
        handle[2] = type;
        if (event != 0) {
            handle[1] = *(int *)(event + 0x138);
            if (type == 0) {
                handle[2] = *(int *)(event + 0x24);
            }
            *(int **)(event + 0x278) = handle;
        }
    }
    return;
}

}  // namespace seed_00406100

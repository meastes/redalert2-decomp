// 0x00405110: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall Audio_Event_Type_Range_00405110(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00405110 {

extern "C" unsigned int Audio_Events_Ready_00830fb8;

unsigned int __fastcall Audio_Event_Type_Range_00405110(int type)
{
    if (Audio_Events_Ready_00830fb8 == 0) {
        return 0;
    }
    return *(unsigned int *)(type + 0x50);
}

}  // namespace seed_00405110

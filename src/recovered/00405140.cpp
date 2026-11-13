// 0x00405140: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall Audio_Event_Type_Flags_00405140(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00405140 {

extern "C" unsigned int Audio_Events_Ready_00830fb8;

unsigned int __fastcall Audio_Event_Type_Flags_00405140(int type)
{
    if (Audio_Events_Ready_00830fb8 == 0) {
        return 0;
    }
    return *(unsigned int *)(type + 0x14);
}

}  // namespace seed_00405140

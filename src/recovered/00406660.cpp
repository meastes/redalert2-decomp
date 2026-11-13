// 0x00406660: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall Audio_Event_Type_Loops_Forever_00406660(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406660 {

unsigned int __fastcall Audio_Event_Type_Loops_Forever_00406660(int type)
{
    unsigned int result;

    result = (unsigned int)(1);
    if (((*(unsigned char *)(type + 0x10) & 1) == 0) || (*(int *)(type + 0x4c) != 0)) {
        result = (unsigned int)(0);
    }
    return result;
}

}  // namespace seed_00406660

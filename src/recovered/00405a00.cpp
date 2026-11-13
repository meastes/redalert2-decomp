// 0x00405a00: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall Audio_Event_Channel_End_00405a00(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00405a00 {

unsigned int __fastcall Audio_Event_Channel_End_00405a00(int event)
{
    *(unsigned int *)(*(int *)(event + 0xc0) + 0x1c) = 4;
    return 0;
}

}  // namespace seed_00405a00

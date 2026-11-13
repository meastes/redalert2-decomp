// 0x00406330: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall Audio_Event_Loops_Forever_00406330(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406330 {

unsigned int __fastcall Audio_Event_Loops_Forever_00406330(int event)
{
    if (((*(unsigned char *)(*(int *)(event + 0x24) + 0x10) & 1) != 0) &&
          (*(int *)(*(int *)(event + 0x24) + 0x4c) == 0)) {
        return 1;
    }
    return 0;
}

}  // namespace seed_00406330

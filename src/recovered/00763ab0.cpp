// 0x00763ab0: function not yet identified
//
// Body: 47 bytes (frozen inventory bound).
// Referenced from 2 sites (data).
// Ghidra prototype: undefined4 unknown_print_message_00763ab0(undefined4 param_1,int param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00763ab0 {

extern void  Print_Chat_Line_005c2c80(int, int, int);
extern "C" unsigned int unknown_color_007a7360;
extern "C" char g_PlayingNetGame_00b2abd9;
extern "C" unsigned short u______hs_007fe1c8[];

unsigned int __stdcall unknown_print_message_00763ab0(unsigned int sink, int code, unsigned int text)
{
    if ((g_PlayingNetGame_00b2abd9 == '\0') && (code >= 0)) {
        Print_Chat_Line_005c2c80((int)(unknown_color_007a7360), (int)(u______hs_007fe1c8), (int)(text));
    }
    return 0;
}

}  // namespace seed_00763ab0

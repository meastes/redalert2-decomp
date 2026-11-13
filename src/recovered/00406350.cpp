// 0x00406350: function not yet identified
//
// Body: 32 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: char * __fastcall Audio_Event_Name_00406350(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406350 {

extern "C" unsigned int Audio_Events_Ready_00830fb8;
extern "C" char s_no_events_007cccd4[];
extern "C" char s_unknown_007ccce0[];

char * __fastcall Audio_Event_Name_00406350(int event)
{
    if (Audio_Events_Ready_00830fb8 == 0) {
        return s_no_events_007cccd4;
    }
    if (*(int *)(event + 0x24) == 0) {
        return s_unknown_007ccce0;
    }
    return (char *)(*(int *)(event + 0x24) + 0x6c);
}

}  // namespace seed_00406350

// 0x0059da20: function not yet identified
//
// Body: 27 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 Mono_Window_Is_Active_0059da20(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0059da20 {

extern "C" char mono_requested_00a70f09;
extern "C" char mono_enabled_00a70f0a;

unsigned int  Mono_Window_Is_Active_0059da20(void)
{
    if ((mono_enabled_00a70f0a == '\0') && (mono_requested_00a70f09 == '\0')) {
        return 0;
    }
    return 1;
}

}  // namespace seed_0059da20

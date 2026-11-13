// 0x00406740: function not yet identified
//
// Body: 11 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void Audio_Disable_00406740(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406740 {

extern "C" unsigned int Audio_Enabled_007ccbd8;

void  Audio_Disable_00406740(void)
{
    Audio_Enabled_007ccbd8 = 0;
    return;
}

}  // namespace seed_00406740

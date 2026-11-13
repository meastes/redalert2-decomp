// 0x006d42f0: function not yet identified
//
// Body: 32 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 unknown_is_kind_not_5_6_8_006d42f0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006d42f0 {

unsigned int __stdcall unknown_is_kind_not_5_6_8_006d42f0(int kind)
{
    if (((kind != 5) && (kind != 6)) && (kind != 8)) {
        return 1;
    }
    return 0;
}

}  // namespace seed_006d42f0

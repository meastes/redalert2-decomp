// 0x006158f0: function not yet identified
//
// Body: 24 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall unknown_is_kind_6_7_9_006158f0(char param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006158f0 {

unsigned int __fastcall unknown_is_kind_6_7_9_006158f0(char kind)
{
    if (((kind != '\t') && (kind != '\x06')) && (kind != '\a')) {
        return 0;
    }
    return 1;
}

}  // namespace seed_006158f0

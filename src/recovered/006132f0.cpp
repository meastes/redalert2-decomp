// 0x006132f0: function not yet identified
//
// Body: 32 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall unknown_is_kind_1c_006132f0(int *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006132f0 {

unsigned int __fastcall unknown_is_kind_1c_006132f0(int *self)
{
    if ((*(int *)(*self + 0x98) != 0x1c) && (*(int *)(*self + 0xa0) != 0x1c)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_006132f0

// 0x006132f0: function not yet identified
//
// Body: 32 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_006132f0(int *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006132f0 {

unsigned int __fastcall FUN_006132f0(int *param_1)
{
    if ((*(int *)(*param_1 + 0x98) != 0x1c) && (*(int *)(*param_1 + 0xa0) != 0x1c)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_006132f0

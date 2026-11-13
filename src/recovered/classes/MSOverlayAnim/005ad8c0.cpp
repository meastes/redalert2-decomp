// 0x005ad8c0: function not yet identified
//
// Owner: MSOverlayAnim, virtual slot 7 (vtable +0x1c) (from RTTI/vtables).
// Body: 22 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_005ad8c0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005ad8c0 {

unsigned int __fastcall FUN_005ad8c0(int param_1)
{
    if ((*(char *)(param_1 + 0xc) != '\0') && (*(unsigned int *)(param_1 + 0x40) < 4)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_005ad8c0

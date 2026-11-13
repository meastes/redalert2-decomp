// 0x004cdaa0: function not yet identified
//
// Body: 15 bytes (frozen inventory bound).
// Referenced from 4 sites (data).
// Ghidra prototype: bool __fastcall FUN_004cdaa0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004cdaa0 {

bool __fastcall FUN_004cdaa0(int param_1)
{
    return *(int *)(param_1 + 0x4b4) != -1;
}

}  // namespace seed_004cdaa0

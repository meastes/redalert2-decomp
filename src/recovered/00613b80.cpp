// 0x00613b80: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_00613b80(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00613b80 {

int __fastcall FUN_00613b80(int param_1)
{
    if (*(int *)(param_1 + 0x8c) == -1) {
        return 0;
    }
    return *(int *)(param_1 + 0x14) - *(int *)(param_1 + 0x8c);
}

}  // namespace seed_00613b80

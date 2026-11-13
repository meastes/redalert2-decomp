// 0x006e25f0: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_006e25f0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006e25f0 {

void __fastcall FUN_006e25f0(int param_1)
{
    if (*(int *)(param_1 + 0x28) != 0) {
        *(unsigned int *)(*(int *)(param_1 + 0x28) + 0x20c) = 0;
        *(unsigned char *)(*(int *)(param_1 + 0x28) + 0x204) = 0;
        *(unsigned int *)(param_1 + 0x28) = 0;
    }
    return;
}

}  // namespace seed_006e25f0

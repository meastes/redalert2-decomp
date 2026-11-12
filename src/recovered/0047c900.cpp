// 0x0047c900: function not yet identified
//
// Body: 39 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_0047c900(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0047c900 {

void __fastcall FUN_0047c900(int param_1)
{
    *(unsigned int *)(param_1 + 300) = *(unsigned int *)(param_1 + 300) | 0x18;
    if (0 < *(int *)(param_1 + 0x130)) {
        *(unsigned int *)(param_1 + 0x140) = *(unsigned int *)(param_1 + 0x140) | 0x20;
    }
    return;
}

}  // namespace seed_0047c900

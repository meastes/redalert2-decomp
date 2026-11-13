// 0x0053b1e0: function not yet identified
//
// Body: 19 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_0053b1e0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0053b1e0 {

extern unsigned int __fastcall FUN_0053b770(void);

void __fastcall FUN_0053b1e0(int param_1)
{
    *(unsigned int *)(param_1 + 4) = 3;
    *(unsigned int *)(param_1 + 0xc) = 0;
    FUN_0053b770();
    return;
}

}  // namespace seed_0053b1e0

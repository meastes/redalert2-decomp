// 0x0053b190: function not yet identified
//
// Body: 19 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_0053b190(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0053b190 {

extern unsigned int __fastcall FUN_0053b770(void);

void __fastcall FUN_0053b190(int param_1)
{
    *(unsigned int *)(param_1 + 4) = 1;
    *(unsigned int *)(param_1 + 0xc) = 0;
    FUN_0053b770();
    return;
}

}  // namespace seed_0053b190

// 0x0069be30: function not yet identified
//
// Body: 12 bytes (frozen inventory bound).
// Referenced from 2 sites (computed call, data).
// Ghidra prototype: void __fastcall FUN_0069be30(undefined4 param_1,undefined4 *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0069be30 {

extern unsigned int __fastcall FUN_0069bd60(void);

void __fastcall FUN_0069be30(unsigned int param_1, unsigned int *param_2)
{
    unsigned int uVar1;

    uVar1 = (unsigned int)(FUN_0069bd60());
    *param_2 = uVar1;
    return;
}

}  // namespace seed_0069be30

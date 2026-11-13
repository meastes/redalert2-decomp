// 0x004b9430: function not yet identified
//
// Body: 8 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined1 __fastcall FUN_004b9430(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004b9430 {

unsigned char __fastcall FUN_004b9430(int param_1)
{
    unsigned char uVar1;

    uVar1 = (unsigned char)(*(unsigned char *)(param_1 + 0x59));
    *(unsigned char *)(param_1 + 0x59) = 0;
    return uVar1;
}

}  // namespace seed_004b9430

// 0x00496ce0: function not yet identified
//
// Body: 38 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_00496ce0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00496ce0 {

void __fastcall FUN_00496ce0(int param_1)
{
    if (*(char *)(param_1 + 0x18) != '\0') {
        if (*(char *)(param_1 + 0x19) != '\0') {
            *(unsigned char *)(param_1 + 0x18) = 0;
            *(unsigned char *)(param_1 + 0x19) = 1;
        }
        if ((*(char *)(param_1 + 0x18) != '\0') && (*(char *)(param_1 + 0x19) == '\0')) {
            *(unsigned char *)(param_1 + 0x18) = 0;
            *(unsigned char *)(param_1 + 0x19) = 0;
        }
    }
    return;
}

}  // namespace seed_00496ce0

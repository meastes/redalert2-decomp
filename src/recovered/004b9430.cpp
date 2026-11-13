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

unsigned char __fastcall FUN_004b9430(int object_address)
{
    unsigned char previous_value;

    previous_value = (unsigned char)(*(unsigned char *)(object_address + 0x59));
    *(unsigned char *)(object_address + 0x59) = 0;
    return previous_value;
}

}  // namespace seed_004b9430

// 0x004c2030: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_004c2030(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004c2030 {

unsigned int __fastcall FUN_004c2030(int object_address)
{
    if (0 < *(int *)(object_address + 0x6c)) {
        return **(unsigned int **)(object_address + 0x60);
    }
    return 0;
}

}  // namespace seed_004c2030

// 0x004b1830: function not yet identified
//
// Body: 19 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_004b1830(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004b1830 {

void __fastcall FUN_004b1830(int object_address)
{
    if (*(int *)(object_address + 0x20) != 0) {
        *(unsigned int *)(*(int *)(object_address + 0x20) + 0x5c4) = 0;
        *(unsigned int *)(object_address + 0x20) = 0;
    }
    return;
}

}  // namespace seed_004b1830

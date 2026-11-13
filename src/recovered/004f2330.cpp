// 0x004f2330: function not yet identified
//
// Body: 24 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall unknown_reset_ratios_004f2330(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004f2330 {

void __fastcall unknown_reset_ratios_004f2330(int house)
{
    *(unsigned int *)(house + 0x15f84) = 0x3ea8f5c3;
    *(unsigned int *)(house + 0x15f80) = 0x3ea8f5c3;
    *(unsigned int *)(house + 0x15f7c) = 0x3ea8f5c3;
    return;
}

}  // namespace seed_004f2330

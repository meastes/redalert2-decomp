// 0x0054f240: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: uint __fastcall FUN_0054f240(uint *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0054f240 {

unsigned int __fastcall FUN_0054f240(unsigned int *param_1)
{
    return *param_1 >> 0xc & 0xf | *param_1 & 0xf;
}

}  // namespace seed_0054f240

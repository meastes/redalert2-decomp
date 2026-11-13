// 0x0072a870: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: uint __fastcall unknown_clamp_0072a870(uint param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0072a870 {

unsigned int __fastcall unknown_clamp_0072a870(unsigned int value)
{
    if (0x1d < value) {
        value = (unsigned int)(0xff);
    }
    return value;
}

}  // namespace seed_0072a870

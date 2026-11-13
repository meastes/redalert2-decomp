// 0x00681940: function not yet identified
//
// Body: 53 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: uint __fastcall FUN_00681940(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00681940 {

unsigned int __fastcall FUN_00681940(int kind, int subtype, int unused_0)
{
    if (kind == 0x10) {
        return 2;
    }
    if ((kind != 0x28) && (kind != 3)) {
        if (kind == 7) {
            return (unsigned int)(subtype == 5);
        }
        return 0xffffffff;
    }
    return 3;
}

}  // namespace seed_00681940

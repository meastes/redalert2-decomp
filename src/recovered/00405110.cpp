// 0x00405110: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_00405110(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00405110 {

extern "C" unsigned int DAT_00830fb8;

unsigned int __fastcall FUN_00405110(int param_1)
{
    if (DAT_00830fb8 == 0) {
        return 0;
    }
    return *(unsigned int *)(param_1 + 0x50);
}

}  // namespace seed_00405110

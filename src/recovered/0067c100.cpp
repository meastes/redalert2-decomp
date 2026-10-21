// 0x0067c100: function not yet identified
//
// Body: 78 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0067c100(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_0067c100 {

struct Callee_004e09a0 { void FUN_004e09a0(int param_2); };
extern "C" undefined4 DAT_008324e0;
extern "C" int DAT_00a40d2c;

void __fastcall FUN_0067c100(int param_1)
{
    *(undefined1 *)(param_1 + 0x4ee2) = 1;
    *(undefined1 *)(param_1 + 0x1578 + *(int *)(param_1 + 0x4ed8) * 0xe64) = 1;
    ((Callee_004e09a0*)(&DAT_008324e0))->FUN_004e09a0((int)(0));
    if (*(int *)(param_1 + 0x4edc) <= DAT_00a40d2c) {
        *(int *)(param_1 + 0x4edc) = DAT_00a40d2c + 2;
    }
    return;
}

}  // namespace seed_0067c100

// 0x0067c2d0: function not yet identified
//
// Body: 60 bytes (frozen inventory bound).
// Referenced from 10 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_0067c2d0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0067c2d0 {

struct Callee_004e09a0 { void FUN_004e09a0(int param_2); };
extern "C" undefined4 DAT_008324e0;

struct Owner_0067c2d0 { void FUN_0067c2d0(int param_2); };

void Owner_0067c2d0::FUN_0067c2d0(int param_2)
{
    int param_1 = (int)this;
    if (param_2 == *(int *)(param_1 + 0x4ed8)) {
        *(undefined1 *)(param_1 + 0x4ee2) = 1;
        *(undefined1 *)(param_1 + 0x1578 + param_2 * 0xe64) = 1;
        ((Callee_004e09a0*)(&DAT_008324e0))->FUN_004e09a0((int)(0));
    }
    return;
}

}  // namespace seed_0067c2d0

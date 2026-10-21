// 0x0067f030: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0067f030(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0067f030 {

struct Callee_004e09a0 { void FUN_004e09a0(int param_2); };
extern "C" undefined4 DAT_008324e0;

void __fastcall FUN_0067f030(int param_1)
{
    *(undefined1 *)(param_1 + 0x38) = 1;
    ((Callee_004e09a0*)(&DAT_008324e0))->FUN_004e09a0((int)(0));
    return;
}

}  // namespace seed_0067f030

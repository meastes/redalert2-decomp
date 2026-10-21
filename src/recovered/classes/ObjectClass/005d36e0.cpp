// 0x005d36e0: function not yet identified
//
// Owner: ObjectClass, virtual slot 75 (vtable +0x12c) (from RTTI/vtables).
// Body: 24 bytes (frozen inventory bound).
// Referenced from 21 sites (data).
// Ghidra prototype: void __fastcall FUN_005d36e0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005d36e0 {

struct Callee_004e09a0 { void FUN_004e09a0(int param_2); };
extern "C" undefined4 DAT_008324e0;

void __fastcall FUN_005d36e0(int param_1)
{
    if (*(char *)(param_1 + 0x75) == '\0') {
        *(undefined1 *)(param_1 + 0x75) = 1;
        ((Callee_004e09a0*)(&DAT_008324e0))->FUN_004e09a0((int)(0));
    }
    return;
}

}  // namespace seed_005d36e0

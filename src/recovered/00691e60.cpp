// 0x00691e60: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_00691e60(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00691e60 {

extern "C" __declspec(dllimport) undefined4 __stdcall InterlockedIncrement(int);  // @ref __imp__InterlockedIncrement@4=0079a1bc

void __stdcall FUN_00691e60(int param_1)
{
    InterlockedIncrement((int)((LONG *)(param_1 + 4)));
    return;
}

}  // namespace seed_00691e60

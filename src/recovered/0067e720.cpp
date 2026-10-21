// 0x0067e720: function not yet identified
//
// Body: 18 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void FUN_0067e720(void)
// Callees with accepted source:
//   FUN_005956c0 -> src/recovered/classes/MixFileClass_CCFileClass/MixFileClass_Retrieve_005956c0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0067e720 {

struct Callee_005956c0 { undefined4 FUN_005956c0(); };
extern "C" undefined4 DAT_007f3dbc;
extern "C" undefined4 DAT_00ab9480;

void __stdcall FUN_0067e720(int unused_0)
{
    DAT_00ab9480 = ((Callee_005956c0*)(&DAT_007f3dbc))->FUN_005956c0();
    return;
}

}  // namespace seed_0067e720

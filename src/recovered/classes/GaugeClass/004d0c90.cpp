// 0x004d0c90: function not yet identified
//
// Owner: GaugeClass, virtual slot 37 (vtable +0x94) (from RTTI/vtables).
// Body: 15 bytes (frozen inventory bound).
// Referenced from 3 sites (data).
// Ghidra prototype: void __thiscall FUN_004d0c90(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004d0c90 {

struct Owner_004d0c90 { void FUN_004d0c90(int param_2); };

void Owner_004d0c90::FUN_004d0c90(int param_2)
{
    int param_1 = (int)this;
    *(bool *)(param_1 + 0x2d) = param_2 != 0;
    return;
}

}  // namespace seed_004d0c90

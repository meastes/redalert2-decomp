// 0x00728850: function not yet identified
//
// Owner: WorldDominationTour::FlagGameOption, virtual slot 3 (vtable +0xc) (from RTTI/vtables).
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __thiscall FUN_00728850(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00728850 {

struct Owner_00728850 { undefined4 FUN_00728850(int param_2); };

undefined4 Owner_00728850::FUN_00728850(int param_2)
{
    int param_1 = (int)this;
    if ((*(uint *)(param_1 + 8) & *(uint *)(*(int *)(param_2 + 4) + 0x38)) != 0) {
        return *(undefined4 *)(param_1 + 0x10);
    }
    return *(undefined4 *)(param_1 + 0xc);
}

}  // namespace seed_00728850

// 0x0041afc0: function not yet identified
//
// Owner: AircraftClass, virtual slot 117 (vtable +0x1d4) (from RTTI/vtables).
// Body: 12 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __fastcall FUN_0041afc0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0041afc0 {

extern undefined4 __fastcall FUN_00594c50(void);

void __fastcall FUN_0041afc0(int param_1)
{
    *(undefined1 *)(param_1 + 0x5ba) = 0;
    FUN_00594c50();
    return;
}

}  // namespace seed_0041afc0

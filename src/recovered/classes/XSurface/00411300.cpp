// 0x00411300: function not yet identified
//
// Owner: XSurface, virtual slot 27 (vtable +0x6c) (from RTTI/vtables).
// Body: 11 bytes (frozen inventory bound).
// Referenced from 3 sites (data).
// Ghidra prototype: bool __fastcall FUN_00411300(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00411300 {

bool __fastcall FUN_00411300(int param_1)
{
    return *(int *)(param_1 + 0xc) != 0;
}

}  // namespace seed_00411300

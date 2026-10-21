// 0x0059f510: function not yet identified
//
// Owner: MouseClass, virtual slot 7 (vtable +0x1c) (from RTTI/vtables).
// Body: 24 bytes (frozen inventory bound).
// Referenced from 2 sites (data, unconditional call).
// Ghidra prototype: void __fastcall FUN_0059f510(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0059f510 {

extern void __fastcall FUN_0067b8b0(void);

void __fastcall FUN_0059f510(int param_1)
{
    FUN_0067b8b0();
    *(undefined1 *)(param_1 + 0x4f2c) = 0;
    *(undefined4 *)(param_1 + 0x4f34) = 0;
    return;
}

}  // namespace seed_0059f510

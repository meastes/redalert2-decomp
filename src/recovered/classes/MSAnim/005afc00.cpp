// 0x005afc00: function not yet identified
//
// Owner: MSAnim, virtual slot 1 (vtable +0x4) (from RTTI/vtables).
// Body: 10 bytes (frozen inventory bound).
// Referenced from 10 sites (data).
// Ghidra prototype: void __thiscall FUN_005afc00(int param_1,undefined1 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005afc00 {

struct Owner_005afc00 { void FUN_005afc00(undefined1 param_2); };

void Owner_005afc00::FUN_005afc00(undefined1 param_2)
{
    int param_1 = (int)this;
    *(undefined1 *)(param_1 + 0xc) = param_2;
    return;
}

}  // namespace seed_005afc00

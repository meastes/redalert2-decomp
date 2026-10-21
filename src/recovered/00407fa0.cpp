// 0x00407fa0: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_00407fa0(int param_1,char *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00407fa0 {

extern "C" undefined4 __cdecl _strncpy(...);  // @ref __strncpy=007823d0

void __fastcall FUN_00407fa0(int param_1, char *param_2)
{
    _strncpy((char *)(param_1 + 0xa4),param_2,0x50);
    *(undefined1 *)(param_1 + 0xf3) = 0;
    return;
}

}  // namespace seed_00407fa0

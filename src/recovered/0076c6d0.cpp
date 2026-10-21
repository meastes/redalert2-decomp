// 0x0076c6d0: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined1 __fastcall FUN_0076c6d0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0076c6d0 {

extern undefined4  FUN_0076b0a0(void);

undefined1 __fastcall FUN_0076c6d0(int param_1)
{
    char cVar1;

    cVar1 = (char)(FUN_0076b0a0());
    if (cVar1 != '\0') {
        *(undefined4 *)(param_1 + 0x3f330) = 0;
        return 1;
    }
    return 0;
}

}  // namespace seed_0076c6d0

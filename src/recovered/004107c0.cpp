// 0x004107c0: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: bool __thiscall FUN_004107c0(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004107c0 {

extern undefined4  FUN_00781f20(byte *param_1, byte *param_2);

struct Owner_004107c0 { bool FUN_004107c0(undefined4 param_2); };

bool Owner_004107c0::FUN_004107c0(undefined4 param_2)
{
    int param_1 = (int)this;
    int iVar1;

    iVar1 = (int)(FUN_00781f20((byte *)(param_2), (byte *)(param_1 + 0x24)));
    return iVar1 == 0;
}

}  // namespace seed_004107c0

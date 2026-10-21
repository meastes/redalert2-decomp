// 0x0042fd80: function not yet identified
//
// Owner: BufferIOFileClass, virtual slot 11 (vtable +0x2c) (from RTTI/vtables).
// Body: 23 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_0042fd80(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0042fd80 {

extern undefined4 __fastcall FUN_00639180(void);

undefined4 __fastcall FUN_0042fd80(int param_1)
{
    undefined4 uVar1;

    if ((*(char *)(param_1 + 0x21) != '\0') && (*(char *)(param_1 + 0x25) != '\0')) {
        return *(undefined4 *)(param_1 + 0x44);
    }
    uVar1 = (undefined4)(FUN_00639180());
    return uVar1;
}

}  // namespace seed_0042fd80

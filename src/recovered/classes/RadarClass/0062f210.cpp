// 0x0062f210: function not yet identified
//
// Owner: RadarClass, virtual slot 50 (vtable +0xc8) (from RTTI/vtables).
// Body: 76 bytes (frozen inventory bound).
// Referenced from 2 sites (data, unconditional call).
// Ghidra prototype: void FUN_0062f210(void)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0062f210 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" undefined4 DAT_00ab6318;
extern "C" undefined4 DAT_00ab6350;
extern "C" char DAT_00ab6368;
extern "C" char DAT_00ab6369;

void  FUN_0062f210(void)
{
    if (DAT_00ab6369 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ab6350));
        DAT_00ab6369 = '\0';
    }
    DAT_00ab6350 = 0;
    if (DAT_00ab6368 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ab6318));
        DAT_00ab6368 = '\0';
    }
    DAT_00ab6318 = 0;
    return;
}

}  // namespace seed_0062f210

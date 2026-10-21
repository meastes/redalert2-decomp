// 0x0059fef0: function not yet identified
//
// Body: 41 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void FUN_0059fef0(void)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0059fef0 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" undefined4 DAT_00a70f64;
extern "C" char DAT_00a70fa4;

void  FUN_0059fef0(void)
{
    if (DAT_00a70fa4 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00a70f64));
        DAT_00a70fa4 = '\0';
    }
    DAT_00a70f64 = 0;
    return;
}

}  // namespace seed_0059fef0

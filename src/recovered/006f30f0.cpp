// 0x006f30f0: function not yet identified
//
// Body: 183 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void FUN_006f30f0(void)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f30f0 {

extern undefined4  FUN_0051a270(void);
extern void  FUN_006f4160(void);
extern void  FUN_006f42d0(void);
extern void  FUN_00781d3b(undefined4 param_1);
extern "C" char DAT_00ac119c;
extern "C" undefined4 DAT_00ac11b4;
extern "C" undefined4 DAT_00ac11b8;
extern "C" undefined4 DAT_00ac11bc;
extern "C" undefined4 DAT_00ac11c0;
extern "C" undefined4 DAT_00ac11c4;
extern "C" undefined4 DAT_00ac11c8;
extern "C" undefined4 DAT_00ac11cc;
extern "C" undefined4 DAT_00ac11d0;

void  FUN_006f30f0(void)
{
    if (DAT_00ac119c != '\0') {
        DAT_00ac119c = '\0';
        FUN_006f4160();
        FUN_006f42d0();
        FUN_00781d3b((undefined4)(DAT_00ac11b4));
        DAT_00ac11b4 = 0;
        FUN_00781d3b((undefined4)(DAT_00ac11b8));
        DAT_00ac11b8 = 0;
        FUN_00781d3b((undefined4)(DAT_00ac11bc));
        DAT_00ac11bc = 0;
        FUN_00781d3b((undefined4)(DAT_00ac11c0));
        DAT_00ac11c0 = 0;
        FUN_00781d3b((undefined4)(DAT_00ac11c4));
        DAT_00ac11c4 = 0;
        FUN_00781d3b((undefined4)(DAT_00ac11c8));
        DAT_00ac11c8 = 0;
        FUN_00781d3b((undefined4)(DAT_00ac11cc));
        DAT_00ac11cc = 0;
        FUN_00781d3b((undefined4)(DAT_00ac11d0));
        DAT_00ac11d0 = 0;
        FUN_0051a270();
    }
    return;
}

}  // namespace seed_006f30f0

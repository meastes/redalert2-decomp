// 0x006f2ed0: function not yet identified
//
// Body: 147 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void FUN_006f2ed0(void)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f2ed0 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" undefined4 DAT_00ac1040;
extern "C" undefined4 DAT_00ac1074;
extern "C" undefined4 DAT_00ac10fc;
extern "C" undefined4 DAT_00ac1120;
extern "C" char DAT_00ac1228;
extern "C" char DAT_00ac1229;
extern "C" char DAT_00ac122a;
extern "C" char DAT_00ac122b;

void  FUN_006f2ed0(void)
{
    if (DAT_00ac1228 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac1120));
        DAT_00ac1228 = '\0';
    }
    DAT_00ac1120 = 0;
    if (DAT_00ac1229 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac1040));
        DAT_00ac1229 = '\0';
    }
    DAT_00ac1040 = 0;
    if (DAT_00ac122a != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac10fc));
        DAT_00ac122a = '\0';
    }
    DAT_00ac10fc = 0;
    if (DAT_00ac122b != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac1074));
        DAT_00ac122b = '\0';
    }
    DAT_00ac1074 = 0;
    return;
}

}  // namespace seed_006f2ed0

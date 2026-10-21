// 0x006f22f0: function not yet identified
//
// Body: 147 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void FUN_006f22f0(void)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f22f0 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" undefined4 DAT_00ac10c0;
extern "C" undefined4 DAT_00ac1218;
extern "C" undefined4 DAT_00ac121c;
extern "C" undefined4 DAT_00ac1220;
extern "C" char DAT_00ac1224;
extern "C" char DAT_00ac1225;
extern "C" char DAT_00ac1226;
extern "C" char DAT_00ac1227;

void  FUN_006f22f0(void)
{
    if (DAT_00ac1224 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac1218));
        DAT_00ac1224 = '\0';
    }
    DAT_00ac1218 = 0;
    if (DAT_00ac1225 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac121c));
        DAT_00ac1225 = '\0';
    }
    DAT_00ac121c = 0;
    if (DAT_00ac1226 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac1220));
        DAT_00ac1226 = '\0';
    }
    DAT_00ac1220 = 0;
    if (DAT_00ac1227 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00ac10c0));
        DAT_00ac1227 = '\0';
    }
    DAT_00ac10c0 = 0;
    return;
}

}  // namespace seed_006f22f0

// 0x0061c580: function not yet identified
//
// Owner: PowerClass, virtual slot 50 (vtable +0xc8) (from RTTI/vtables).
// Body: 36 bytes (frozen inventory bound).
// Referenced from 2 sites (data, unconditional call).
// Ghidra prototype: void FUN_0061c580(void)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0061c580 {

extern void  FUN_0062f210(void);
extern void  FUN_00781d3b(undefined4 param_1);
extern "C" undefined4 DAT_00a7691c;
extern "C" char DAT_00a76920;

void  FUN_0061c580(void)
{
    FUN_0062f210();
    if (DAT_00a76920 != '\0') {
        FUN_00781d3b((undefined4)(DAT_00a7691c));
        DAT_00a76920 = '\0';
    }
    return;
}

}  // namespace seed_0061c580

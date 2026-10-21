// 0x006f5530: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void FUN_006f5530(void)
// Callees with accepted source:
//   FUN_006f4b00 -> src/recovered/006f4b00.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f5530 {

extern void  FUN_006f4b00(void);
extern void  FUN_006f5150(void);

void  FUN_006f5530(void)
{
    FUN_006f5150();
    FUN_006f4b00();
    return;
}

}  // namespace seed_006f5530

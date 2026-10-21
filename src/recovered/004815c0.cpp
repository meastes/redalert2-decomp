// 0x004815c0: function not yet identified
//
// Body: 39 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int FUN_004815c0(void)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004815c0 {

struct Callee_0069a430 { undefined4 FUN_0069a430(); };
extern "C" undefined4 DAT_00839980;
extern "C" undefined4 DAT_00839984;
extern "C" undefined4 DAT_00839988;

int  FUN_004815c0(void)
{
    int iVar1;
    int iVar2;

    iVar2 = (int)(DAT_00839988);
    if (DAT_00839980 != -1) {
        iVar1 = (int)(((Callee_0069a430*)(&DAT_00839984))->FUN_0069a430());
        iVar2 = (int)(iVar2 + (iVar1 - DAT_00839980));
    }
    return iVar2;
}

}  // namespace seed_004815c0

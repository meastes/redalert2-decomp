// 0x004347c0: function not yet identified
//
// Owner: BuildingLightClass, virtual slot 52 (vtable +0xd0) (from RTTI/vtables).
// Body: 31 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined1 __fastcall FUN_004347c0(undefined4 param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004347c0 {

struct Callee_0053e370 { void FUN_0053e370(int param_2); };
extern undefined4 __fastcall FUN_005d3700(void);
extern "C" undefined4 DAT_00832470;

undefined1 __fastcall FUN_004347c0(undefined4 param_1)
{
    char cVar1;

    cVar1 = (char)(FUN_005d3700());
    if (cVar1 != '\0') {
        ((Callee_0053e370*)(&DAT_00832470))->FUN_0053e370((int)(param_1));
        return 1;
    }
    return 0;
}

}  // namespace seed_004347c0

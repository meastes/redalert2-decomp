// 0x00523c30: function not yet identified
//
// Body: 74 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_00523c30(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6,undefined4 param_7)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00523c30 {

extern "C" undefined4 DAT_00a523d0;
extern "C" undefined4 DAT_00a52404;
extern "C" undefined4 _DAT_00a52370;
extern "C" undefined4 _DAT_00a52398;
extern "C" undefined4 _DAT_00a523b0;
extern "C" undefined4 _DAT_00a523c4;
extern "C" undefined4 _DAT_00a523d4;
extern "C" undefined4 _DAT_00a523e0;

void __fastcall FUN_00523c30(undefined2 param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6, undefined4 param_7)
{
    (*(ushort*)((char*)&DAT_00a523d0 + 0)) = param_1;
    _DAT_00a523b0 = param_2;
    _DAT_00a523c4 = param_3;
    _DAT_00a523e0 = param_4;
    _DAT_00a52398 = param_5;
    _DAT_00a52370 = param_6;
    _DAT_00a523d4 = param_7;
    DAT_00a52404 = 1;
    return;
}

}  // namespace seed_00523c30

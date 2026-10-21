// 0x005a2530: function not yet identified
//
// Owner: MultiplayerBattleTeam, stores the MultiplayerBattleTeam vtable (constructor or destructor) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 * __thiscall FUN_005a2530(undefined4 *param_1,undefined4 param_2,undefined4 param_3)
// Callees with accepted source:
//   FUN_005b9b20 -> src/recovered/classes/MultiplayerTeam/005b9b20.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005a2530 {

struct Callee_005b9b20 { undefined4 FUN_005b9b20(undefined4 param_2, undefined4 param_3); };
extern "C" void* PTR_FUN_007a676c;

struct Owner_005a2530 { undefined4 * FUN_005a2530(undefined4 param_2, undefined4 param_3); };

undefined4 * Owner_005a2530::FUN_005a2530(undefined4 param_2, undefined4 param_3)
{
    undefined4 * param_1 = (undefined4 *)this;
    ((Callee_005b9b20*)(param_1))->FUN_005b9b20((undefined4)(param_2), (undefined4)(param_3));
    *param_1 = (undefined4)(&PTR_FUN_007a676c);
    return param_1;
}

}  // namespace seed_005a2530

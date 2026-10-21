// 0x004246f0: function not yet identified
//
// Body: 39 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: int __thiscall FUN_004246f0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004246f0 {

struct Owner_004246f0 { int FUN_004246f0(int param_2); };

int Owner_004246f0::FUN_004246f0(int param_2)
{
    int param_1 = (int)this;
    return *(ushort *)(param_1 + (param_2 * 3 + 0x408) * 2) + 8 +
                  (uint)*(ushort *)(param_1 + 0x80e + param_2 * 6) * 2;
}

}  // namespace seed_004246f0

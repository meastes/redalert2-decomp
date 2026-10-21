// 0x0058deb0: function not yet identified
//
// Owner: VectorClass<double>, virtual slot 6 (vtable +0x18) (from RTTI/vtables).
// Body: 13 bytes (frozen inventory bound).
// Referenced from 2 sites (data).
// Ghidra prototype: float10 __thiscall FUN_0058deb0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0058deb0 {

struct Owner_0058deb0 { float10 FUN_0058deb0(int param_2); };

float10 Owner_0058deb0::FUN_0058deb0(int param_2)
{
    int param_1 = (int)this;
    return (float10)*(double *)(*(int *)(param_1 + 4) + param_2 * 8);
}

}  // namespace seed_0058deb0

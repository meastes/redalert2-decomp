// 0x007759b0: function not yet identified
//
// Owner: Blitter, stores the Blitter vtable (constructor or destructor) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_007759b0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_007759b0 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" void* PTR_FUN_0079e52c;

struct Owner_007759b0 { undefined4 * FUN_007759b0(byte param_2); };

undefined4 * Owner_007759b0::FUN_007759b0(byte param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    *param_1 = (undefined4)(&PTR_FUN_0079e52c);
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((undefined4)(param_1));
    }
    return param_1;
}

}  // namespace seed_007759b0

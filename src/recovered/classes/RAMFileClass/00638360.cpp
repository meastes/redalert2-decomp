// 0x00638360: function not yet identified
//
// Owner: RAMFileClass, stores the RAMFileClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 51 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_00638360(undefined4 *param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00638360 {

extern void  FUN_00781d3b(undefined4 param_1);
extern "C" void* PTR_FUN_007a8c34;
extern "C" void* PTR_FUN_007a8c7c;

void __fastcall FUN_00638360(undefined4 *param_1)
{
    *param_1 = (undefined4)(&PTR_FUN_007a8c34);
    *(undefined1 *)(param_1 + 6) = 0;
    if (*(char *)((int)param_1 + 0x19) != '\0') {
        FUN_00781d3b((undefined4)(param_1[1]));
        param_1[1] = 0;
        *(undefined1 *)((int)param_1 + 0x19) = 0;
    }
    *param_1 = (undefined4)(&PTR_FUN_007a8c7c);
    return;
}

}  // namespace seed_00638360

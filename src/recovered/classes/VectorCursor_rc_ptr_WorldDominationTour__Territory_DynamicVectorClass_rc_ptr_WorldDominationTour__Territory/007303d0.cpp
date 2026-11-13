// 0x007303d0: function not yet identified
//
// Owner: VectorCursor<rc_ptr<WorldDominationTour::Territory>, DynamicVectorClass<rc_ptr<WorldDominationTour::Territory>>>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_007303d0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_007303d0 {

extern void  operator_delete_00781d3b(undefined4);
extern "C" void* VectorCursor_vtable_007af390;

struct Owner_007303d0 { undefined4 * scalar_deleting_destructor_007303d0(byte flags); };

undefined4 * Owner_007303d0::scalar_deleting_destructor_007303d0(byte flags)
{
    undefined4 * self = (undefined4 *)this;
    *self = (undefined4)(&VectorCursor_vtable_007af390);
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((undefined4)(self));
    }
    return self;
}

}  // namespace seed_007303d0

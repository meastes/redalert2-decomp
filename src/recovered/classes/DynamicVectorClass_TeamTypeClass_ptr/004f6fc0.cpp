// 0x004f6fc0: function not yet identified
//
// Owner: DynamicVectorClass<TeamTypeClass *>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 73 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_004f6fc0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004f6fc0 {

extern void  operator_delete_00781d3b(unsigned int);
extern "C" void* VectorClass_TeamTypeClass_vtable_007a2ee4;

struct Owner_004f6fc0 { unsigned int * scalar_deleting_destructor_004f6fc0(unsigned char flags); };

unsigned int * Owner_004f6fc0::scalar_deleting_destructor_004f6fc0(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&VectorClass_TeamTypeClass_vtable_007a2ee4);
    if ((self[1] != 0) && (*(char *)((int)self + 0xd) != '\0')) {
        operator_delete_00781d3b((unsigned int)(self[1]));
        self[1] = 0;
    }
    *(unsigned char *)((int)self + 0xd) = 0;
    self[2] = 0;
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_004f6fc0

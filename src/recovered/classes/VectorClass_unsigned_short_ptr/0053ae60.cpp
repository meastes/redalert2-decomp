// 0x0053ae60: function not yet identified
//
// Owner: VectorClass<unsigned short *>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 73 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_0053ae60(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0053ae60 {

extern void  operator_delete_00781d3b(unsigned int);
extern "C" void* VectorClass_unsigned_short_vtable_007a5734;

struct Owner_0053ae60 { unsigned int * scalar_deleting_destructor_0053ae60(unsigned char flags); };

unsigned int * Owner_0053ae60::scalar_deleting_destructor_0053ae60(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&VectorClass_unsigned_short_vtable_007a5734);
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

}  // namespace seed_0053ae60

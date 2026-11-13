// 0x0048d250: function not yet identified
//
// Owner: RLEBlitTransXlat<unsigned short>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_0048d250(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0048d250 {

extern void  operator_delete_00781d3b(unsigned int);
extern "C" void* RLEBlitter_vtable_0079e53c;

struct Owner_0048d250 { unsigned int * scalar_deleting_destructor_0048d250(unsigned char flags); };

unsigned int * Owner_0048d250::scalar_deleting_destructor_0048d250(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&RLEBlitter_vtable_0079e53c);
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_0048d250

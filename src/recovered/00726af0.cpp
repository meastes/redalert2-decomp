// 0x00726af0: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_00726af0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00726af0 {

extern void __fastcall rc_ptr_base_dtor_00639510(void);
extern void  operator_delete_00781d3b(unsigned int);
extern "C" void* rc_ptr_vtable_007af02c;

struct Owner_00726af0 { unsigned int * scalar_deleting_destructor_00726af0(unsigned char flags); };

unsigned int * Owner_00726af0::scalar_deleting_destructor_00726af0(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&rc_ptr_vtable_007af02c);
    rc_ptr_base_dtor_00639510();
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_00726af0

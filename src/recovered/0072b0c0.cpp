// 0x0072b0c0: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_0072b0c0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0072b0c0 {

extern void __fastcall rc_ptr_base_dtor_00639510(void);
extern void  operator_delete_00781d3b(unsigned int);
extern "C" void* rc_ptr_vtable_007af1e4;

struct Owner_0072b0c0 { unsigned int * scalar_deleting_destructor_0072b0c0(unsigned char flags); };

unsigned int * Owner_0072b0c0::scalar_deleting_destructor_0072b0c0(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&rc_ptr_vtable_007af1e4);
    rc_ptr_base_dtor_00639510();
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_0072b0c0

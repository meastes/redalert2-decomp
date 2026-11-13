// 0x00726b40: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_00726b40(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00726b40 {

extern void __fastcall rc_ptr_base_dtor_00639510(void);
extern void  operator_delete_00781d3b(unsigned int);
extern "C" void* rc_ptr_vtable_007aefdc;

struct Owner_00726b40 { unsigned int * scalar_deleting_destructor_00726b40(unsigned char flags); };

unsigned int * Owner_00726b40::scalar_deleting_destructor_00726b40(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&rc_ptr_vtable_007aefdc);
    rc_ptr_base_dtor_00639510();
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_00726b40

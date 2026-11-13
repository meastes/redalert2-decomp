// 0x0072af30: function not yet identified
//
// Owner: WorldDominationTour::Map, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __thiscall scalar_deleting_destructor_0072af30(undefined4 param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0072af30 {

extern void __fastcall Map_dtor_007293f0(void);
extern void  operator_delete_00781d3b(unsigned int);

struct Owner_0072af30 { unsigned int scalar_deleting_destructor_0072af30(unsigned char flags); };

unsigned int Owner_0072af30::scalar_deleting_destructor_0072af30(unsigned char flags)
{
    unsigned int self = (unsigned int)this;
    Map_dtor_007293f0();
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_0072af30

// 0x00601430: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall scalar_deleting_destructor_00601430(undefined4 param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00601430 {

extern void __fastcall WideString_dtor_0076fa50(void);
extern void  operator_delete_00781d3b(unsigned int);

struct Owner_00601430 { unsigned int scalar_deleting_destructor_00601430(unsigned char flags); };

unsigned int Owner_00601430::scalar_deleting_destructor_00601430(unsigned char flags)
{
    unsigned int self = (unsigned int)this;
    WideString_dtor_0076fa50();
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_00601430

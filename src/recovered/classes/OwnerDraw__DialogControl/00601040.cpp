// 0x00601040: function not yet identified
//
// Owner: OwnerDraw::DialogControl, stores the OwnerDraw::DialogControl vtable (constructor or destructor) (from RTTI/vtables).
// Body: 7 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall DialogControl_dtor_00601040(undefined4 *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00601040 {

extern "C" void* DialogControl_vtable_007a7b28;

void __fastcall DialogControl_dtor_00601040(unsigned int *self)
{
    *self = (unsigned int)(&DialogControl_vtable_007a7b28);
    return;
}

}  // namespace seed_00601040

// 0x007291f0: function not yet identified
//
// Owner: MSFrameAnim, stores the MSFrameAnim vtable (constructor or destructor) (from RTTI/vtables).
// Body: 11 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall MSFrameAnim_dtor_007291f0(undefined4 *param_1)
// Callees with accepted source:
//   MSAnim_dtor_005ac690 -> src/recovered/classes/MSAnim/005ac690.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_007291f0 {

extern void __fastcall MSAnim_dtor_005ac690(void);
extern "C" void* MSFrameAnim_vtable_007af1bc;

void __fastcall MSFrameAnim_dtor_007291f0(unsigned int *self)
{
    *self = (unsigned int)(&MSFrameAnim_vtable_007af1bc);
    MSAnim_dtor_005ac690();
    return;
}

}  // namespace seed_007291f0

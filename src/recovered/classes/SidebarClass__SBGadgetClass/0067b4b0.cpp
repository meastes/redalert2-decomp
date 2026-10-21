// 0x0067b4b0: function not yet identified
//
// Owner: SidebarClass::SBGadgetClass, stores the SidebarClass::SBGadgetClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 44 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_0067b4b0(void)
// Callees with accepted source:
//   FUN_004cefe0 -> src/recovered/gadgets/ConstructGadgetState_004cefe0.cpp
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_0067b4b0 {

struct Callee_004cefe0 { void FUN_004cefe0(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, uint param_6, char param_7); };
extern void __cdecl FUN_0067b4e0(void);
extern undefined4  FUN_0078298a(undefined4 param_1);
extern "C" undefined4 DAT_00ab9718;
extern "C" void* PTR_FUN_007ab2f4;
extern "C" undefined4 _DAT_00ab9718;

void  FUN_0067b4b0(void)
{
    ((Callee_004cefe0*)(&DAT_00ab9718))->FUN_004cefe0((undefined4)(0), (undefined4)(0), (undefined4)(1), (undefined4)(1), (uint)(8), (char)(0));
    _DAT_00ab9718 = (unsigned int)(&PTR_FUN_007ab2f4);
    FUN_0078298a((undefined4)(FUN_0067b4e0));
    return;
}

}  // namespace seed_0067b4b0

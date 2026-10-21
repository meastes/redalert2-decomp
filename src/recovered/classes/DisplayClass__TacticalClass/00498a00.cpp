// 0x00498a00: function not yet identified
//
// Owner: DisplayClass::TacticalClass, stores the DisplayClass::TacticalClass vtable (constructor or destructor) (from RTTI/vtables).
// Body: 44 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_00498a00(void)
// Callees with accepted source:
//   FUN_004cefe0 -> src/recovered/gadgets/ConstructGadgetState_004cefe0.cpp
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_00498a00 {

extern void __cdecl FUN_00498a30(void);
struct Callee_004cefe0 { void FUN_004cefe0(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, uint param_6, char param_7); };
extern undefined4  FUN_0078298a(undefined4 param_1);
extern "C" undefined4 DAT_00852910;
extern "C" void* PTR_FUN_0079e894;
extern "C" undefined4 _DAT_00852910;

void  FUN_00498a00(void)
{
    ((Callee_004cefe0*)(&DAT_00852910))->FUN_004cefe0((undefined4)(0), (undefined4)(0), (undefined4)(0), (undefined4)(0), (uint)(0x7f), (char)(1));
    _DAT_00852910 = (unsigned int)(&PTR_FUN_0079e894);
    FUN_0078298a((undefined4)(FUN_00498a30));
    return;
}

}  // namespace seed_00498a00

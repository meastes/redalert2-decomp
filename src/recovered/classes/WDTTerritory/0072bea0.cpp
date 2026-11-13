// 0x0072bea0: function not yet identified
//
// Owner: WDTTerritory, stores the WDTTerritory vtable (constructor or destructor) (from RTTI/vtables).
// Body: 11 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0072bea0(undefined4 *param_1)
// Callees with accepted source:
//   FUN_00639710 -> src/recovered/classes/ReferenceCounted/00639710.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0072bea0 {

extern void __fastcall FUN_00639710(void);
extern "C" void* PTR_FUN_007af2d8;

void __fastcall FUN_0072bea0(unsigned int *param_1)
{
    *param_1 = (unsigned int)(&PTR_FUN_007af2d8);
    FUN_00639710();
    return;
}

}  // namespace seed_0072bea0

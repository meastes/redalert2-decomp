// 0x0072c9d0: function not yet identified
//
// Owner: WDTTerritory, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_0072c9d0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00639710 -> src/recovered/classes/ReferenceCounted/00639710.cpp
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0072c9d0 {

extern void __fastcall FUN_00639710(void);
extern void  FUN_00781d3b(unsigned int param_1);
extern "C" void* PTR_FUN_007af2d8;

struct Owner_0072c9d0 { unsigned int * FUN_0072c9d0(unsigned char param_2); };

unsigned int * Owner_0072c9d0::FUN_0072c9d0(unsigned char param_2)
{
    unsigned int * param_1 = (unsigned int *)this;
    *param_1 = (unsigned int)(&PTR_FUN_007af2d8);
    FUN_00639710();
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((unsigned int)(param_1));
    }
    return param_1;
}

}  // namespace seed_0072c9d0

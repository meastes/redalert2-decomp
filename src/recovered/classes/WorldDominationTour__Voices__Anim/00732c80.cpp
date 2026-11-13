// 0x00732c80: function not yet identified
//
// Owner: WorldDominationTour::Voices::Anim, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_00732c80(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_005ac690 -> src/recovered/classes/MSAnim/005ac690.cpp
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00732c80 {

extern void __fastcall FUN_005ac690(void);
extern void  FUN_00781d3b(unsigned int param_1);
extern "C" void* PTR_FUN_007af40c;

struct Owner_00732c80 { unsigned int * FUN_00732c80(unsigned char param_2); };

unsigned int * Owner_00732c80::FUN_00732c80(unsigned char param_2)
{
    unsigned int * param_1 = (unsigned int *)this;
    *param_1 = (unsigned int)(&PTR_FUN_007af40c);
    FUN_005ac690();
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((unsigned int)(param_1));
    }
    return param_1;
}

}  // namespace seed_00732c80

// 0x00726af0: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_00726af0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00726af0 {

extern void __fastcall FUN_00639510(void);
extern void  FUN_00781d3b(unsigned int param_1);
extern "C" void* PTR_FUN_007af02c;

struct Owner_00726af0 { unsigned int * FUN_00726af0(unsigned char param_2); };

unsigned int * Owner_00726af0::FUN_00726af0(unsigned char param_2)
{
    unsigned int * param_1 = (unsigned int *)this;
    *param_1 = (unsigned int)(&PTR_FUN_007af02c);
    FUN_00639510();
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((unsigned int)(param_1));
    }
    return param_1;
}

}  // namespace seed_00726af0

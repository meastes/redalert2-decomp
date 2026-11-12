// 0x0040e1d0: function not yet identified
//
// Body: 69 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_0040e1d0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0040e1d0 {

extern void  FUN_00781d3b(unsigned int param_1);
extern "C" void* PTR_FUN_0079aafc;

struct Owner_0040e1d0 { unsigned int * FUN_0040e1d0(unsigned char param_2); };

unsigned int * Owner_0040e1d0::FUN_0040e1d0(unsigned char param_2)
{
    unsigned int * param_1 = (unsigned int *)this;
    *param_1 = (unsigned int)(&PTR_FUN_0079aafc);
    if (((param_1 != (unsigned int *)0x0) && (param_1[1] != 0)) && (param_1[2] != 0)) {
        *(unsigned int *)(param_1[2] + 4) = param_1[1];
        *(unsigned int *)(param_1[1] + 8) = param_1[2];
        param_1[2] = 0;
        param_1[1] = 0;
    }
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((unsigned int)(param_1));
    }
    return param_1;
}

}  // namespace seed_0040e1d0

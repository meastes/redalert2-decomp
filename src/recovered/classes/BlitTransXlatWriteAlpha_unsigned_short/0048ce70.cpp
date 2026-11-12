// 0x0048ce70: function not yet identified
//
// Owner: BlitTransXlatWriteAlpha<unsigned short>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_0048ce70(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0048ce70 {

extern void  FUN_00781d3b(unsigned int param_1);
extern "C" void* PTR_FUN_0079e52c;

struct Owner_0048ce70 { unsigned int * FUN_0048ce70(unsigned char param_2); };

unsigned int * Owner_0048ce70::FUN_0048ce70(unsigned char param_2)
{
    unsigned int * param_1 = (unsigned int *)this;
    *param_1 = (unsigned int)(&PTR_FUN_0079e52c);
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((unsigned int)(param_1));
    }
    return param_1;
}

}  // namespace seed_0048ce70

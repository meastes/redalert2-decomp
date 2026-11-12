// 0x004f6fc0: function not yet identified
//
// Owner: DynamicVectorClass<TeamTypeClass *>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 73 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_004f6fc0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004f6fc0 {

extern void  FUN_00781d3b(unsigned int param_1);
extern "C" void* PTR_FUN_007a2ee4;

struct Owner_004f6fc0 { unsigned int * FUN_004f6fc0(unsigned char param_2); };

unsigned int * Owner_004f6fc0::FUN_004f6fc0(unsigned char param_2)
{
    unsigned int * param_1 = (unsigned int *)this;
    *param_1 = (unsigned int)(&PTR_FUN_007a2ee4);
    if ((param_1[1] != 0) && (*(char *)((int)param_1 + 0xd) != '\0')) {
        FUN_00781d3b((unsigned int)(param_1[1]));
        param_1[1] = 0;
    }
    *(unsigned char *)((int)param_1 + 0xd) = 0;
    param_1[2] = 0;
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((unsigned int)(param_1));
    }
    return param_1;
}

}  // namespace seed_004f6fc0

// 0x007693f0: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_007693f0(void)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_007693f0 {

extern void  FUN_00781d3b(unsigned int param_1);
extern "C" unsigned int DAT_00b2ad70;

void  FUN_007693f0(void)
{
    if (DAT_00b2ad70 != 0) {
        FUN_00781d3b((unsigned int)(DAT_00b2ad70));
        DAT_00b2ad70 = 0;
    }
    return;
}

}  // namespace seed_007693f0

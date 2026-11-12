// 0x007693d0: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_007693d0(void)
// Callees with accepted source:
//   FUN_007693f0 -> src/recovered/007693f0.cpp
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_007693d0 {

extern void __cdecl FUN_007693f0(void);
extern unsigned int  FUN_0078298a(unsigned int param_1);
extern "C" unsigned int DAT_00b2ad70;

void  FUN_007693d0(void)
{
    DAT_00b2ad70 = 0;
    FUN_0078298a((unsigned int)(FUN_007693f0));
    return;
}

}  // namespace seed_007693d0

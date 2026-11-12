// 0x00769390: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_00769390(void)
// Callees with accepted source:
//   FUN_007693b0 -> src/recovered/007693b0.cpp
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00769390 {

extern void __cdecl FUN_007693b0(void);
extern unsigned int  FUN_0078298a(unsigned int param_1);
extern "C" unsigned int DAT_00b2ad60;

void  FUN_00769390(void)
{
    DAT_00b2ad60 = 0;
    FUN_0078298a((unsigned int)(FUN_007693b0));
    return;
}

}  // namespace seed_00769390

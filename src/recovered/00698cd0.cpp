// 0x00698cd0: function not yet identified
//
// Body: 27 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_00698cd0(void)
// Callees with accepted source:
//   FUN_00698cf0 -> src/recovered/00698cf0.cpp
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00698cd0 {

extern void __cdecl FUN_00698cf0(void);
struct Callee_0069a430 { unsigned int FUN_0069a430(); };
extern unsigned int  FUN_0078298a(unsigned int callback_address);
extern "C" unsigned int DAT_00abd4c0;
extern "C" unsigned int DAT_00abd4c4;

void  FUN_00698cd0(void)
{
    DAT_00abd4c0 = ((Callee_0069a430*)(&DAT_00abd4c4))->FUN_0069a430();
    FUN_0078298a((unsigned int)(FUN_00698cf0));
    return;
}

}  // namespace seed_00698cd0

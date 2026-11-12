// 0x0073bfc0: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_0073bfc0(void)
// Callees with accepted source:
//   FUN_0073bff0 -> src/recovered/0073bff0.cpp
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0073bfc0 {

struct Callee_0069a430 { unsigned int FUN_0069a430(); };
extern void __cdecl FUN_0073bff0(void);
extern unsigned int  FUN_0078298a(unsigned int param_1);
extern "C" unsigned int DAT_00b292e8;
extern "C" unsigned int DAT_00b292ec;
extern "C" unsigned int DAT_00b292f0;

void  FUN_0073bfc0(void)
{
    DAT_00b292e8 = ((Callee_0069a430*)(&DAT_00b292ec))->FUN_0069a430();
    DAT_00b292f0 = 0;
    FUN_0078298a((unsigned int)(FUN_0073bff0));
    return;
}

}  // namespace seed_0073bfc0

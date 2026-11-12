// 0x0065b4b0: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_0065b4b0(void)
// Callees with accepted source:
//   FUN_0065b4e0 -> src/recovered/0065b4e0.cpp
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0065b4b0 {

extern void __cdecl FUN_0065b4e0(void);
struct Callee_0069a430 { unsigned int FUN_0069a430(); };
extern unsigned int  FUN_0078298a(unsigned int param_1);
extern "C" unsigned int DAT_00ab6eac;
extern "C" unsigned int _DAT_00ab6ea8;
extern "C" unsigned int _DAT_00ab6eb0;

void  FUN_0065b4b0(void)
{
    _DAT_00ab6ea8 = ((Callee_0069a430*)(&DAT_00ab6eac))->FUN_0069a430();
    _DAT_00ab6eb0 = 0;
    FUN_0078298a((unsigned int)(FUN_0065b4e0));
    return;
}

}  // namespace seed_0065b4b0

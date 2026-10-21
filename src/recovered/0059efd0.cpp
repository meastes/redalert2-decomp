// 0x0059efd0: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_0059efd0(void)
// Callees with accepted source:
//   FUN_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0059efd0 {

extern void __cdecl FUN_0059f000(void);
struct Callee_0069a430 { undefined4 FUN_0069a430(); };
extern undefined4  FUN_0078298a(undefined4 param_1);
extern "C" undefined4 DAT_00a70f70;
extern "C" undefined4 DAT_00a70f74;
extern "C" undefined4 DAT_00a70f78;

void  FUN_0059efd0(void)
{
    DAT_00a70f70 = ((Callee_0069a430*)(&DAT_00a70f74))->FUN_0069a430();
    DAT_00a70f78 = 0;
    FUN_0078298a((undefined4)(FUN_0059f000));
    return;
}

}  // namespace seed_0059efd0

// 0x00770330: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_00770330(int *param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00770330 {

extern void  FUN_00781d3b(unsigned int param_1);

void __fastcall FUN_00770330(int *param_1)
{
    if (*param_1 != 0) {
        FUN_00781d3b((unsigned int)(*param_1));
    }
    *param_1 = 0;
    return;
}

}  // namespace seed_00770330

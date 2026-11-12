// 0x0059edc0: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_0059edc0(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0059edc0 {

extern void  FUN_00781d3b(unsigned int param_1);

void __fastcall FUN_0059edc0(int param_1)
{
    if (*(int *)(param_1 + 0xc) != 0) {
        FUN_00781d3b((unsigned int)(*(int *)(param_1 + 0xc)));
    }
    *(unsigned int *)(param_1 + 0xc) = 0;
    return;
}

}  // namespace seed_0059edc0

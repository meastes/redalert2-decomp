// 0x006231f0: function not yet identified
//
// Body: 18 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_006231f0(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006231f0 {

extern void  FUN_00781d3b(unsigned int param_1);

void __fastcall FUN_006231f0(int param_1)
{
    if (*(int *)(param_1 + 0x334) != 0) {
        FUN_00781d3b((unsigned int)(*(int *)(param_1 + 0x334)));
    }
    return;
}

}  // namespace seed_006231f0

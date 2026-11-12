// 0x006e9d00: function not yet identified
//
// Body: 135 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_006e9d00(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006e9d00 {

extern void  FUN_00781d3b(unsigned int param_1);

void __fastcall FUN_006e9d00(int param_1)
{
    int *piVar1;
    int iVar2;

    piVar1 = (int *)(*(int **)(param_1 + 0xf4));
    if (piVar1 != (int *)0x0) {
        iVar2 = (int)(0);
        if (*piVar1 >= 0) {
            do {
                iVar2 = (int)(iVar2 + 1);
                *(unsigned int *)(piVar1[2] + -4 + iVar2 * 4) = 0;
            } while (iVar2 <= *piVar1);
        }
        *piVar1 = 0;
        iVar2 = (int)(*(int *)(param_1 + 0xf4));
        if (iVar2 != 0) {
            FUN_00781d3b((unsigned int)(*(unsigned int *)(iVar2 + 8)));
            FUN_00781d3b((unsigned int)(iVar2));
        }
        *(unsigned int *)(param_1 + 0xf4) = 0;
    }
    if (*(int *)(param_1 + 0xfc) != 0) {
        FUN_00781d3b((unsigned int)(*(int *)(param_1 + 0xfc)));
        *(unsigned int *)(param_1 + 0xfc) = 0;
    }
    if (*(int *)(param_1 + 0xf8) != 0) {
        FUN_00781d3b((unsigned int)(*(int *)(param_1 + 0xf8)));
        *(unsigned int *)(param_1 + 0xf8) = 0;
    }
    *(unsigned int *)(param_1 + 0xf0) = 0;
    return;
}

}  // namespace seed_006e9d00

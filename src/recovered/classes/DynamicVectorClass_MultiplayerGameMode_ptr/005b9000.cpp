// 0x005b9000: function not yet identified
//
// Owner: DynamicVectorClass<MultiplayerGameMode *>, virtual slot 3 (vtable +0xc) (from RTTI/vtables).
// Body: 42 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __fastcall FUN_005b9000(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005b9000 {

extern void  FUN_00781d3b(unsigned int param_1);

void __fastcall FUN_005b9000(int param_1)
{
    *(unsigned int *)(param_1 + 0x10) = 0;
    if ((*(int *)(param_1 + 4) != 0) && (*(char *)(param_1 + 0xd) != '\0')) {
        FUN_00781d3b((unsigned int)(*(int *)(param_1 + 4)));
        *(unsigned int *)(param_1 + 4) = 0;
    }
    *(unsigned char *)(param_1 + 0xd) = 0;
    *(unsigned int *)(param_1 + 8) = 0;
    return;
}

}  // namespace seed_005b9000

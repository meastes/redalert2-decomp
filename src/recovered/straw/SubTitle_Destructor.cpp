// 0x0069b0f0: function not yet identified
//
// Body: 15 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __fastcall SubTitle_Destructor_0069b0f0(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0069b0f0 {

extern void  FUN_00781d3b(unsigned int allocation_address);

void __fastcall SubTitle_Destructor_0069b0f0(int object_address)
{
    if (*(int *)(object_address + 0x14) != 0) {
        FUN_00781d3b((unsigned int)(*(int *)(object_address + 0x14)));
    }
    return;
}

}  // namespace seed_0069b0f0

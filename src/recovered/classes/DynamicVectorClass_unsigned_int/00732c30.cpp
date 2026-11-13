// 0x00732c30: function not yet identified
//
// Owner: DynamicVectorClass<unsigned int>, stores the DynamicVectorClass<unsigned int> vtable (constructor or destructor) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __fastcall FUN_00732c30(undefined4 *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00732c30 {

extern "C" void* PTR_FUN_0079c4dc;

void __fastcall FUN_00732c30(unsigned int *param_1)
{
    *(unsigned char *)(param_1 + 3) = 1;
    param_1[1] = 0;
    param_1[2] = 0;
    *(unsigned char *)((int)param_1 + 0xd) = 0;
    *param_1 = (unsigned int)(&PTR_FUN_0079c4dc);
    param_1[5] = 10;
    param_1[4] = 0;
    return;
}

}  // namespace seed_00732c30

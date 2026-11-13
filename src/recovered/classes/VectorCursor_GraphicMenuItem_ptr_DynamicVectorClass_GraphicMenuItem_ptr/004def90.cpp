// 0x004def90: function not yet identified
//
// Owner: VectorCursor<GraphicMenuItem *, DynamicVectorClass<GraphicMenuItem *>>, virtual slot 1 (vtable +0x4) (from RTTI/vtables).
// Body: 14 bytes (frozen inventory bound).
// Referenced from 8 sites (computed call, data).
// Ghidra prototype: bool __fastcall FUN_004def90(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004def90 {

bool __fastcall FUN_004def90(int param_1)
{
    return *(unsigned int *)(param_1 + 8) < *(unsigned int *)(*(int *)(param_1 + 4) + 0x10);
}

}  // namespace seed_004def90

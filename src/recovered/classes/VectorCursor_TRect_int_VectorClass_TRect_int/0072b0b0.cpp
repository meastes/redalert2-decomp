// 0x0072b0b0: function not yet identified
//
// Owner: VectorCursor<TRect<int>, VectorClass<TRect<int>>>, virtual slot 1 (vtable +0x4) (from RTTI/vtables).
// Body: 14 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: bool __fastcall unknown_in_range_0072b0b0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0072b0b0 {

bool __fastcall unknown_in_range_0072b0b0(int self)
{
    return *(unsigned int *)(self + 8) < *(unsigned int *)(*(int *)(self + 4) + 8);
}

}  // namespace seed_0072b0b0

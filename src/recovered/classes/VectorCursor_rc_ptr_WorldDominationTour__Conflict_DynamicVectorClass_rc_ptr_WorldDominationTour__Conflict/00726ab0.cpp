// 0x00726ab0: function not yet identified
//
// Owner: VectorCursor<rc_ptr<WorldDominationTour::Conflict>, DynamicVectorClass<rc_ptr<WorldDominationTour::Conflict>>>, virtual slot 1 (vtable +0x4) (from RTTI/vtables).
// Body: 14 bytes (frozen inventory bound).
// Referenced from 6 sites (computed call, data).
// Ghidra prototype: bool __fastcall unknown_in_range_00726ab0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00726ab0 {

bool __fastcall unknown_in_range_00726ab0(int self)
{
    return *(unsigned int *)(self + 8) < *(unsigned int *)(*(int *)(self + 4) + 0x10);
}

}  // namespace seed_00726ab0

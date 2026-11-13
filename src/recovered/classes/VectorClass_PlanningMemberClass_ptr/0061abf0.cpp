// 0x0061abf0: function not yet identified
//
// Owner: VectorClass<PlanningMemberClass *>, virtual slot 3 (vtable +0xc) (from RTTI/vtables).
// Body: 39 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: void __fastcall Clear_0061abf0(int param_1)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0061abf0 {

extern void  operator_delete_00781d3b(unsigned int);

void __fastcall Clear_0061abf0(int self)
{
    if ((*(int *)(self + 4) != 0) && (*(char *)(self + 0xd) != '\0')) {
        operator_delete_00781d3b((unsigned int)(*(int *)(self + 4)));
        *(unsigned int *)(self + 4) = 0;
    }
    *(unsigned char *)(self + 0xd) = 0;
    *(unsigned int *)(self + 8) = 0;
    return;
}

}  // namespace seed_0061abf0

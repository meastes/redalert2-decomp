// 0x0058de40: function not yet identified
//
// Owner: DynamicVectorClass<CellClass *>, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 27 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: uint __thiscall unknown_index_of_0058de40(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0058de40 {

struct Owner_0058de40 { unsigned int unknown_index_of_0058de40(int item); };

unsigned int Owner_0058de40::unknown_index_of_0058de40(int item)
{
    int self = (int)this;
    if (*(char *)(self + 0xc) == '\0') {
        return 0;
    }
    return (unsigned int)(item - *(int *)(self + 4)) >> 2;
}

}  // namespace seed_0058de40

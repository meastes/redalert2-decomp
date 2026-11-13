// 0x004f8450: function not yet identified
//
// Owner: DynamicVectorClass<DiscreteDistributionClass<BuildingTypeClass>::DistributionObject<BuildingTypeClass *>>, virtual slot 4 (vtable +0x10) (from RTTI/vtables).
// Body: 54 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int __thiscall ID_004f8450(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004f8450 {

struct Owner_004f8450 { int ID_004f8450(int *item); };

int Owner_004f8450::ID_004f8450(int *item)
{
    int self = (int)this;
    int index;
    int *entry;

    index = (int)(0);
    if (0 < *(int *)(self + 0x10)) {
        entry = (int *)(*(int **)(self + 4));
        do {
            if ((*entry == *item) && (entry[1] == item[1])) {
                return index;
            }
            index = (int)(index + 1);
            entry = (int *)(entry + 2);
        } while (index < *(int *)(self + 0x10));
    }
    return -1;
}

}  // namespace seed_004f8450

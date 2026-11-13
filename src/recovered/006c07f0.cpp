// 0x006c07f0: function not yet identified
//
// Owner: DynamicVectorClass<DiscreteDistributionClass<AITriggerTypeClass>::DistributionObject<AITriggerTypeClass *>>, virtual slot 4 (vtable +0x10) (from RTTI/vtables).
// Body: 54 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int __thiscall FUN_006c07f0(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006c07f0 {

struct Owner_006c07f0 { int ID_006c07f0(int *object); };

int Owner_006c07f0::ID_006c07f0(int *object)
{
    int vector_address = (int)this;
    int index;
    int *element_words;

    index = (int)(0);
    if (0 < *(int *)(vector_address + 0x10)) {
        element_words = (int *)(*(int **)(vector_address + 4));
        do {
            if ((*element_words == *object) && (element_words[1] == object[1])) {
                return index;
            }
            index = (int)(index + 1);
            element_words = (int *)(element_words + 2);
        } while (index < *(int *)(vector_address + 0x10));
    }
    return -1;
}

}  // namespace seed_006c07f0

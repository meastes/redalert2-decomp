// 0x004f6e30: function not yet identified
//
// Owner: DynamicVectorClass<bool>, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 24 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int __thiscall unknown_offset_of_004f6e30(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004f6e30 {

struct Owner_004f6e30 { int unknown_offset_of_004f6e30(int item); };

int Owner_004f6e30::unknown_offset_of_004f6e30(int item)
{
    int self = (int)this;
    if (*(char *)(self + 0xc) == '\0') {
        return 0;
    }
    return item - *(int *)(self + 4);
}

}  // namespace seed_004f6e30

// 0x004df760: function not yet identified
//
// Owner: GraphicMenuAnimItem, virtual slot 2 (vtable +0x8) (from RTTI/vtables).
// Body: 66 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __thiscall FUN_004df760(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_004df760 {

struct Owner_004df760 { unsigned int FUN_004df760(int *mouse); };

unsigned int Owner_004df760::FUN_004df760(int *mouse)
{
    int item_address = (int)this;
    if (*(char *)(item_address + 9) != '\0') {
        if ((*mouse >= *(int *)(item_address + 0x10)) &&
              (*mouse < *(int *)(item_address + 0x18) + *(int *)(item_address + 0x10))) {
            if ((mouse[1] >= *(int *)(item_address + 0x14)) &&
                  (mouse[1] < *(int *)(item_address + 0x1c) + *(int *)(item_address + 0x14))) {
                return 1;
            }
        }
    }
    return 0;
}

}  // namespace seed_004df760

// 0x004dfd10: function not yet identified
//
// Owner: GraphicMenuImageItem, virtual slot 2 (vtable +0x8) (from RTTI/vtables).
// Body: 66 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __thiscall FUN_004dfd10(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_004dfd10 {

struct Owner_004dfd10 { unsigned int FUN_004dfd10(int *mouse); };

unsigned int Owner_004dfd10::FUN_004dfd10(int *mouse)
{
    int item_address = (int)this;
    if (*(char *)(item_address + 9) != '\0') {
        if ((*mouse >= *(int *)(item_address + 0x14)) &&
              (*mouse < *(int *)(item_address + 0x1c) + *(int *)(item_address + 0x14))) {
            if ((mouse[1] >= *(int *)(item_address + 0x18)) &&
                  (mouse[1] < *(int *)(item_address + 0x20) + *(int *)(item_address + 0x18))) {
                return 1;
            }
        }
    }
    return 0;
}

}  // namespace seed_004dfd10

// 0x0058e830: function not yet identified
//
// Owner: DynamicVectorClass<TRect<int>>, virtual slot 4 (vtable +0x10) (from RTTI/vtables).
// Body: 74 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int __thiscall ID_0058e830(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0058e830 {

struct Owner_0058e830 { int ID_0058e830(int *rect); };

int Owner_0058e830::ID_0058e830(int *rect)
{
    int self = (int)this;
    int index;
    int *item;

    index = (int)(0);
    if (0 < *(int *)(self + 0x10)) {
        item = (int *)(*(int **)(self + 4));
        do {
            if ((((*item == *rect) && (item[1] == rect[1])) && (item[2] == rect[2])) &&
                  (item[3] == rect[3])) {
                return index;
            }
            index = (int)(index + 1);
            item = (int *)(item + 4);
        } while (index < *(int *)(self + 0x10));
    }
    return -1;
}

}  // namespace seed_0058e830

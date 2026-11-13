// 0x0063fb40: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: int __thiscall FUN_0063fb40(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0063fb40 {

struct Owner_0063fb40 { int FUN_0063fb40(int index); };

int Owner_0063fb40::FUN_0063fb40(int index)
{
    int object_address = (int)this;
    if (index < *(int *)(object_address + 0x10)) {
        return *(int *)(*(int *)(object_address + 4) + index * 4) + 1;
    }
    return 0;
}

}  // namespace seed_0063fb40

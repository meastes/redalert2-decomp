// 0x004eec70: function not yet identified
//
// Body: 54 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __thiscall Mark_Scouted_004eec70(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004eec70 {

struct Owner_004eec70 { void Mark_Scouted_004eec70(int id); };

void Owner_004eec70::Mark_Scouted_004eec70(int id)
{
    int self = (int)this;
    int index;

    index = (int)(0);
    if (0 < *(int *)(self + 0x551c)) {
        do {
            if (*(int *)(*(int *)(self + 0x5510) + index * 8) == id) {
                *(unsigned char *)(*(int *)(self + 0x5510) + index * 8 + 4) = 1;
            }
            index = (int)(index + 1);
        } while (index < *(int *)(self + 0x551c));
    }
    return;
}

}  // namespace seed_004eec70

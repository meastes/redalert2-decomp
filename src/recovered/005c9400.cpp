// 0x005c9400: function not yet identified
//
// Body: 62 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: int Count_AI_Slots_005c9400(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c9400 {

extern "C" unsigned int player_slots_00a3fa98;
extern "C" unsigned int easy_ai_entry_00a72d34;
extern "C" unsigned int medium_ai_entry_00a72d38;
extern "C" unsigned int hard_ai_entry_00a72d3c;

int  Count_AI_Slots_005c9400(void)
{
    int entry;
    int count;
    int *slot;

    count = (int)(0);
    slot = (int *)(&player_slots_00a3fa98);
    do {
        entry = (int)(*slot);
        if ((entry != 0) &&
              (((entry == easy_ai_entry_00a72d34 || (entry == medium_ai_entry_00a72d38)) || (entry == hard_ai_entry_00a72d3c)))) {
            count = (int)(count + 1);
        }
        slot = (int *)(slot + 1);
    } while ((int)slot < 0xa3fab8);
    return count;
}

}  // namespace seed_005c9400

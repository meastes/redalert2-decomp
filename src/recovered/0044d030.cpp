// 0x0044d030: function not yet identified
//
// Body: 63 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall unknown_mark_anims_0044d030(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0044d030 {

struct Owner_0044d030 { void unknown_mark_anims_0044d030(int slot); };

void Owner_0044d030::unknown_mark_anims_0044d030(int slot)
{
    int self = (int)this;
    int *anim;
    int item;

    if (slot == -2) {
        anim = (int *)(self + 0x454);
        item = (int)(0x12);
        do {
            if (*anim != 0) {
                *(unsigned char *)(*anim + 0x17d) = 1;
            }
            anim = (int *)(anim + 1);
            item = (int)(item + -1);
        } while (item != 0);
        return;
    }
    item = (int)(*(int *)(self + 0x454 + slot * 4));
    if (item != 0) {
        *(unsigned char *)(item + 0x17d) = 1;
    }
    return;
}

}  // namespace seed_0044d030

// 0x00539f30: function not yet identified
//
// Owner: ListClass, virtual slot 25 (vtable +0x64) (from RTTI/vtables).
// Body: 136 bytes (frozen inventory bound).
// Referenced from 3 sites (data).
// Ghidra prototype: void __thiscall Set_Position_00539f30(int param_1,int param_2,int param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_00539f30 {

struct Owner_00539f30 { void Set_Position_00539f30(int x, int y); };

void Owner_00539f30::Set_Position_00539f30(int x, int y)
{
    int self = (int)this;
    int width;
    int up_width;
    int down_width;
    int down_offset;
    int scroll_width;

    width = (int)(*(int *)(self + 0x14));
    up_width = (int)(*(int *)(self + 0x6c));
    down_width = (int)(*(int *)(self + 0xcc));
    *(int *)(self + 100) = (width - up_width) + x;
    *(int *)(self + 0x68) = y;
    *(int *)(self + 0xc4) = (width - down_width) + x;
    down_offset = (int)(*(int *)(self + 0x18) - *(int *)(self + 0xd0));
    *(int *)(self + 200) = y + down_offset;
    scroll_width = (int)(up_width);
    if (up_width <= down_width) {
        scroll_width = (int)(down_width);
    }
    *(int *)(self + 0x124) = (width - scroll_width) + x;
    *(int *)(self + 0x128) = y + *(int *)(self + 0x70);
    *(int *)(self + 0x130) = down_offset - *(int *)(self + 0x70);
    if (up_width > down_width) {
        *(int *)(self + 300) = up_width;
        return;
    }
    *(int *)(self + 300) = down_width;
    return;
}

}  // namespace seed_00539f30

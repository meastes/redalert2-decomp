// 0x0061a8e0: function not yet identified
//
// Body: 58 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall unknown_rect_contains_0061a8e0(int *param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_0061a8e0 {

struct Owner_0061a8e0 { unsigned int unknown_rect_contains_0061a8e0(int *point); };

unsigned int Owner_0061a8e0::unknown_rect_contains_0061a8e0(int *point)
{
    int * rect = (int *)this;
    if ((*point >= *rect) && (*point < rect[2] + *rect)) {
        if ((point[1] >= rect[1]) && (point[1] < rect[3] + rect[1])) {
            return 1;
        }
    }
    return 0;
}

}  // namespace seed_0061a8e0

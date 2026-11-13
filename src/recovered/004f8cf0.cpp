// 0x004f8cf0: function not yet identified
//
// Body: 34 bytes (frozen inventory bound).
// Referenced from 2 sites (data).
// Ghidra prototype: int unknown_compare_004f8cf0(int *param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_004f8cf0 {

int  unknown_compare_004f8cf0(int *a, int *b)
{
    if (*a == *b) {
        return 0;
    }
    return ((*a >= *b) - 1 & 0xfffffffe) + 1;
}

}  // namespace seed_004f8cf0

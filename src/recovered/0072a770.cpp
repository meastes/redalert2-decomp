// 0x0072a770: function not yet identified
//
// Body: 59 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall Is_Inside_0072a770(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_0072a770 {

struct Owner_0072a770 { unsigned int Is_Inside_0072a770(int *point); };

unsigned int Owner_0072a770::Is_Inside_0072a770(int *point)
{
    int self = (int)this;
    if ((*point >= *(int *)(self + 0x54)) &&
          (*point < *(int *)(self + 0x5c) + *(int *)(self + 0x54))) {
        if ((point[1] >= *(int *)(self + 0x58)) &&
              (point[1] < *(int *)(self + 0x60) + *(int *)(self + 0x58))) {
            return 1;
        }
    }
    return 0;
}

}  // namespace seed_0072a770

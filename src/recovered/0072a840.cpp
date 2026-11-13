// 0x0072a840: function not yet identified
//
// Body: 46 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall unknown_equals_0072a840(int *param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0072a840 {

struct Owner_0072a840 { unsigned int unknown_equals_0072a840(int *other); };

unsigned int Owner_0072a840::unknown_equals_0072a840(int *other)
{
    int * self = (int *)this;
    if (((*self == *other) && (self[1] == other[1])) && (self[2] == other[2])) {
        return 1;
    }
    return 0;
}

}  // namespace seed_0072a840

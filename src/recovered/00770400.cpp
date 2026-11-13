// 0x00770400: function not yet identified
//
// Body: 39 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined2 __thiscall FUN_00770400(int *param_1,uint param_2)
// Callees with accepted source:
//   FUN_00783605 -> src/recovered/00783605.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00770400 {

extern unsigned int  FUN_00783605(short *param_1);

struct Owner_00770400 { unsigned short FUN_00770400(unsigned int param_2); };

unsigned short Owner_00770400::FUN_00770400(unsigned int param_2)
{
    int * param_1 = (int *)this;
    unsigned int uVar1;

    uVar1 = (unsigned int)(FUN_00783605((short *)(*param_1)));
    if (param_2 < uVar1) {
        return *(unsigned short *)(*param_1 + param_2 * 2);
    }
    return 0;
}

}  // namespace seed_00770400

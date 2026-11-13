// 0x00770440: function not yet identified
//
// Body: 39 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined2 __thiscall FUN_00770440(int *param_1,uint param_2)
// Callees with accepted source:
//   FUN_00783605 -> src/recovered/00783605.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00770440 {

extern unsigned int  FUN_00783605(short *param_1);

struct Owner_00770440 { unsigned short FUN_00770440(unsigned int param_2); };

unsigned short Owner_00770440::FUN_00770440(unsigned int param_2)
{
    int * param_1 = (int *)this;
    unsigned int uVar1;

    uVar1 = (unsigned int)(FUN_00783605((short *)(*param_1)));
    if (param_2 < uVar1) {
        return *(unsigned short *)(*param_1 + param_2 * 2);
    }
    return 0;
}

}  // namespace seed_00770440

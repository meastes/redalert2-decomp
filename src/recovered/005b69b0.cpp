// 0x005b69b0: function not yet identified
//
// Body: 43 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 * __thiscall MSSfx_Constructor_005b69b0(undefined4 *param_1,undefined4 param_2)
// Callees with accepted source:
//   FUN_00406f30 -> src/recovered/00406f30.cpp
//   FUN_0078d816 -> src/recovered/0078d816.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005b69b0 {

extern unsigned int  FUN_00406f30(void);
extern unsigned int  FUN_0078d816(char *param_1);

struct Owner_005b69b0 { unsigned int * MSSfx_Constructor_005b69b0(unsigned int param_2, int unused_1); };

unsigned int * Owner_005b69b0::MSSfx_Constructor_005b69b0(unsigned int param_2, int unused_1)
{
    unsigned int * param_1 = (unsigned int *)this;
    int iVar1;
    unsigned int uVar2;

    *param_1 = 0;
    param_1[1] = 0;
    *(unsigned char *)(param_1 + 2) = 0;
    iVar1 = (int)(FUN_00406f30());
    if (iVar1 != 0) {
        uVar2 = (unsigned int)(FUN_0078d816((char *)(param_2)));
        *param_1 = uVar2;
    }
    return param_1;
}

}  // namespace seed_005b69b0

// 0x00601430: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_00601430(undefined4 param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00601430 {

extern void __fastcall FUN_0076fa50(void);
extern void  FUN_00781d3b(unsigned int param_1);

struct Owner_00601430 { unsigned int FUN_00601430(unsigned char param_2); };

unsigned int Owner_00601430::FUN_00601430(unsigned char param_2)
{
    unsigned int param_1 = (unsigned int)this;
    FUN_0076fa50();
    if ((param_2 & 1) != 0) {
        FUN_00781d3b((unsigned int)(param_1));
    }
    return param_1;
}

}  // namespace seed_00601430

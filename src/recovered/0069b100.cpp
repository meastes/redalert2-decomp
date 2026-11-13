// 0x0069b100: function not yet identified
//
// Body: 31 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall SubTitle_Set_RGB_Color_0069b100(int param_1,undefined1 param_2,undefined1 param_3,uint param_4)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
#include "shared/ghidra_types.hpp"

namespace seed_0069b100 {

struct Owner_0069b100 { void SubTitle_Set_RGB_Color_0069b100(undefined1 high_byte, undefined1 middle_byte, uint low_value); };

void Owner_0069b100::SubTitle_Set_RGB_Color_0069b100(undefined1 high_byte, undefined1 middle_byte, uint low_value)
{
    int object_address = (int)this;
    *(uint *)(object_address + 8) = (uint)CONCAT11(high_byte,middle_byte) << 8 | low_value & 0xff;
    return;
}

}  // namespace seed_0069b100

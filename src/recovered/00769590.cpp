// 0x00769590: function not yet identified
//
// Body: 6 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined * WDT_Previous_State_00769590(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00769590 {

extern "C" unsigned int WDT_Previous_State_00b2ad80;

unsigned char *  WDT_Previous_State_00769590(void)
{
    return (unsigned char *)(&WDT_Previous_State_00b2ad80);
}

}  // namespace seed_00769590

// 0x005b55f0: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_005b55f0(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005b55f0 {

struct Owner_005b55f0 { void Set_Edit_Color_005b55f0(unsigned int color); };

void Owner_005b55f0::Set_Edit_Color_005b55f0(unsigned int color)
{
    int message_list_address = (int)this;
    if (*(char *)(message_list_address + 0x19) != '\0') {
        *(unsigned int *)(*(int *)(message_list_address + 0x24) + 0x34) = color;
    }
    return;
}

}  // namespace seed_005b55f0

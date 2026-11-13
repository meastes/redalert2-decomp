// 0x0059e370: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall Set_Default_Attribute_0059e370(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0059e370 {

extern "C" char mono_enabled_00a70f0a;

struct Owner_0059e370 { void Set_Default_Attribute_0059e370(unsigned int attrib); };

void Owner_0059e370::Set_Default_Attribute_0059e370(unsigned int attrib)
{
    int self = (int)this;
    if (mono_enabled_00a70f0a != '\0') {
        *(unsigned int *)(self + 10000) = attrib;
    }
    return;
}

}  // namespace seed_0059e370

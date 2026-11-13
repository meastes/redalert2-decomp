// 0x0059e8e0: function not yet identified
//
// Body: 114 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall Text_Print_0059e8e0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5 )
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0059e8e0 {

struct Callee_0059e6d0 { void Print_0059e6d0(char *); };
extern unsigned int  sprintf_007820f4(int, int, int);
extern "C" unsigned int text_print_format_007e2af0;
extern "C" char mono_enabled_00a70f0a;

struct Owner_0059e8e0 { void Text_Print_0059e8e0(unsigned int text, unsigned int x, unsigned int y, unsigned int attrib); };

void Owner_0059e8e0::Text_Print_0059e8e0(unsigned int text, unsigned int x, unsigned int y, unsigned int attrib)
{
    int self = (int)this;
    unsigned char buffer [1024];

    if (mono_enabled_00a70f0a != '\0') {
        *(unsigned int *)(self + 0x271c) = x;
        *(unsigned int *)(self + 0x2720) = y;
        if (mono_enabled_00a70f0a != '\0') {
            *(unsigned int *)(self + 10000) = attrib;
        }
        sprintf_007820f4((int)(buffer), (int)(&text_print_format_007e2af0), (int)(text));
        ((Callee_0059e6d0*)(self))->Print_0059e6d0((char *)(buffer));
    }
    return;
}

}  // namespace seed_0059e8e0

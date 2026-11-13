// 0x0073c040: function not yet identified
//
// Body: 34 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall unknown_spaces_to_underscores_0073c040(undefined4 param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0073c040 {

extern unsigned int  strchr_00784130(unsigned int *, char);

void __fastcall unknown_spaces_to_underscores_0073c040(unsigned int text)
{
    unsigned char *space;

    for (space = (unsigned char *)strchr_00784130((unsigned int *)(text), (char)(0x20)); space != (unsigned char *)0x0;
            space = (unsigned char *)strchr_00784130((unsigned int *)(space), (char)(0x20))) {
        *space = 0x5f;
    }
    return;
}

}  // namespace seed_0073c040

// 0x006b3200: function not yet identified
//
// Body: 41 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: char * __thiscall FUN_006b3200(char *param_1,char *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006b3200 {

extern "C" unsigned int __cdecl _strncpy(...);  // @ref __strncpy=007823d0

struct Owner_006b3200 { char * FUN_006b3200(char *source_text); };

char * Owner_006b3200::FUN_006b3200(char *source_text)
{
    char * destination = (char *)this;
    if (source_text == (char *)0x0) {
        *destination = '\0';
        return destination;
    }
    _strncpy(destination,source_text,0x1f);
    destination[0x1f] = '\0';
    return destination;
}

}  // namespace seed_006b3200

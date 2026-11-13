// 0x0070a240: function not yet identified
//
// Body: 27 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_0070a240(int param_1)
// Callees with accepted source:
//   FUN_006d8e80 -> src/recovered/006d8e80.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0070a240 {

extern unsigned int __fastcall FUN_006d8e80(void);

unsigned int __fastcall FUN_0070a240(int object_address)
{
    char result_byte;

    if (*(int *)(object_address + 0x5c0) == -1) {
        result_byte = (char)(FUN_006d8e80());
        if (result_byte == '\0') {
            return 0;
        }
    }
    return 1;
}

}  // namespace seed_0070a240

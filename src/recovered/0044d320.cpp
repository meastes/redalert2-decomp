// 0x0044d320: function not yet identified
//
// Body: 89 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_0044d320(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0044d320 {

void __fastcall FUN_0044d320(int self)
{
    int anim;
    int offset;
    int *slot;

    *(unsigned char *)(self + 0x530) = 0;
    offset = (int)(0);
    slot = (int *)(self + 0x454);
    do {
        if ((*(char *)(*(int *)(self + 0x418) + 0xd14 + offset) != '\0') &&
              (anim = *slot, anim != 0)) {
            *(unsigned char *)(anim + 0x102) = 1;
            *(unsigned char *)(anim + 0x103) = 0;
            *(unsigned int *)(anim + 0x104) = *(unsigned int *)(anim + 0x98);
            *(unsigned char *)(anim + 0x101) = 1;
        }
        offset = (int)(offset + 0x44);
        slot = (int *)(slot + 1);
    } while (offset < 0x4c8);
    return;
}

}  // namespace seed_0044d320

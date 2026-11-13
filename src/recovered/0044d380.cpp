// 0x0044d380: function not yet identified
//
// Body: 76 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_0044d380(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0044d380 {

void __fastcall FUN_0044d380(int self)
{
    int anim;
    int offset;
    int *slot;

    *(unsigned char *)(self + 0x530) = 1;
    offset = (int)(0);
    slot = (int *)(self + 0x454);
    do {
        if ((*(char *)(*(int *)(self + 0x418) + 0xd14 + offset) != '\0') &&
              (anim = *slot, anim != 0)) {
            *(unsigned char *)(anim + 0x102) = 0;
            *(unsigned char *)(anim + 0x103) = 1;
            *(unsigned char *)(anim + 0x101) = 0;
        }
        offset = (int)(offset + 0x44);
        slot = (int *)(slot + 1);
    } while (offset < 0x4c8);
    return;
}

}  // namespace seed_0044d380

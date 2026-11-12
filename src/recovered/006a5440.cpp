// 0x006a5440: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_006a5440(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006a5440 {

void __fastcall FUN_006a5440(int param_1)
{
    *(unsigned int *)(param_1 + 0xa4) = 0xffffffff;
    *(unsigned short *)(param_1 + 0x24) = 0;
    return;
}

}  // namespace seed_006a5440

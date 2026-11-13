// 0x006a5440: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall Clear_Caption_Text_006a5440(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006a5440 {

void __fastcall Clear_Caption_Text_006a5440(int self)
{
    *(unsigned int *)(self + 0xa4) = 0xffffffff;
    *(unsigned short *)(self + 0x24) = 0;
    return;
}

}  // namespace seed_006a5440

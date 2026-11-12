// 0x00405a00: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_00405a00(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00405a00 {

unsigned int __fastcall FUN_00405a00(int param_1)
{
    *(unsigned int *)(*(int *)(param_1 + 0xc0) + 0x1c) = 4;
    return 0;
}

}  // namespace seed_00405a00

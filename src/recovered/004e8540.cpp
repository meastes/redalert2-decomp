// 0x004e8540: function not yet identified
//
// Body: 24 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_004e8540(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004e8540 {

extern "C" unsigned int DAT_00a35cdc;

unsigned int __fastcall FUN_004e8540(int param_1)
{
    if (*(int *)(param_1 + 0x553c) != -1) {
        return *(unsigned int *)(DAT_00a35cdc + *(int *)(param_1 + 0x553c) * 4);
    }
    return 0;
}

}  // namespace seed_004e8540

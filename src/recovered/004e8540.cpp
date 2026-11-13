// 0x004e8540: function not yet identified
//
// Body: 24 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall unknown_lookup_553c_004e8540(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004e8540 {

extern "C" unsigned int unknown_list_00a35cdc;

unsigned int __fastcall unknown_lookup_553c_004e8540(int house)
{
    if (*(int *)(house + 0x553c) != -1) {
        return *(unsigned int *)(unknown_list_00a35cdc + *(int *)(house + 0x553c) * 4);
    }
    return 0;
}

}  // namespace seed_004e8540

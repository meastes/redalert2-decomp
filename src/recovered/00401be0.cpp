// 0x00401be0: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_00401be0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00401be0 {

void __fastcall FUN_00401be0(int bank_address)
{
    unsigned int *entry_words;

    for (entry_words = *(unsigned int **)(bank_address + 0xc); entry_words != (unsigned int *)(bank_address + 0xc);
            entry_words = (unsigned int *)*entry_words) {
        entry_words[6] = 0;
    }
    return;
}

}  // namespace seed_00401be0

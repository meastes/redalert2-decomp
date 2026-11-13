// 0x00613b70: function not yet identified
//
// Body: 15 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall unknown_get_8c_or_14_00613b70(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00613b70 {

int __fastcall unknown_get_8c_or_14_00613b70(int self)
{
    int value;

    value = (int)(*(int *)(self + 0x8c));
    if (value == -1) {
        value = (int)(*(int *)(self + 0x14));
    }
    return value;
}

}  // namespace seed_00613b70

// 0x00406fc0: function not yet identified
//
// Body: 18 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: bool __fastcall FUN_00406fc0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_00406fc0 {

int __fastcall FUN_00406fc0(int object_address)
{
    return *(int *)(object_address + 4) != *(int *)(object_address + 8);
}

}  // namespace seed_00406fc0

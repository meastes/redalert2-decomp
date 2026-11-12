// 0x006ac7c0: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 FUN_006ac7c0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006ac7c0 {

extern "C" unsigned int DAT_00abe5f8;

unsigned int __stdcall FUN_006ac7c0(int param_1)
{
    return (&DAT_00abe5f8)[param_1 * 3];
}

}  // namespace seed_006ac7c0

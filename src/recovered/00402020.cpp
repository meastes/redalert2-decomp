// 0x00402020: function not yet identified
//
// Body: 4 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_00402020(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00402020 {

unsigned int __fastcall FUN_00402020(int object_address)
{
    return *(unsigned int *)(object_address + 0x14);
}

}  // namespace seed_00402020

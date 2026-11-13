// 0x00402430: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: uint __fastcall FUN_00402430(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00402430 {

unsigned int __fastcall FUN_00402430(int channel_address)
{
    return *(unsigned int *)(channel_address + 0xa4) & 8;
}

}  // namespace seed_00402430

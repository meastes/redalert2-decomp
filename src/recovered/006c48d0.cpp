// 0x006c48d0: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int Get_Sight_Bonus_006c48d0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006c48d0 {

extern "C" unsigned int DAT_00839848;

int __stdcall Get_Sight_Bonus_006c48d0(int type)
{
    return (*(int *)(type + 8) / *(int *)(DAT_00839848 + 0x1324)) * 10;
}

}  // namespace seed_006c48d0

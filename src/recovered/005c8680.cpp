// 0x005c8680: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: bool __fastcall FUN_005c8680(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c8680 {

extern unsigned int  Compare_Wide_007837d3(unsigned short *, unsigned short *);
extern "C" unsigned int host_name_00a3f618;
extern "C" unsigned int unknown_lobby_players_00a3fa80;

bool __fastcall FUN_005c8680(int index)
{
    int result;

    result = (int)(Compare_Wide_007837d3((unsigned short *)(*(unsigned int *)(unknown_lobby_players_00a3fa80 + index * 4)), (unsigned short *)(&host_name_00a3f618)));
    return result == 0;
}

}  // namespace seed_005c8680

// 0x00616d00: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall unknown_count_increment_00616d00(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00616d00 {

extern "C" unsigned int unknown_planning_counts_00a76684;

void __fastcall unknown_count_increment_00616d00(int index)
{
    if ((index >= 0) && (index < 8)) {
        (&unknown_planning_counts_00a76684)[index] = (&unknown_planning_counts_00a76684)[index] + 1;
    }
    return;
}

}  // namespace seed_00616d00

// 0x0056dac0: function not yet identified
//
// Body: 42 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: bool __fastcall unknown_generation_cell_clear_0056dac0(short *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0056dac0 {

extern "C" unsigned int MapCellStride_0084e804;
extern "C" unsigned int map_generation_cells_00a70a24;

bool __fastcall unknown_generation_cell_clear_0056dac0(short *position)
{
    return *(char *)((position[1] * MapCellStride_0084e804 + (int)*position) * 0x50 + 0x45 + map_generation_cells_00a70a24) == '\0'
    ;
}

}  // namespace seed_0056dac0

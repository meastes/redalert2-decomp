// 0x0056dba0: function not yet identified
//
// Body: 31 bytes (frozen inventory bound).
// Referenced from 14 sites (unconditional call).
// Ghidra prototype: int __fastcall Get_Generation_Cell_0056dba0(short *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0056dba0 {

extern "C" unsigned int MapCellStride_0084e804;
extern "C" unsigned int map_generation_cells_00a70a24;

int __fastcall Get_Generation_Cell_0056dba0(short *position)
{
    return (position[1] * MapCellStride_0084e804 + (int)*position) * 0x50 + map_generation_cells_00a70a24;
}

}  // namespace seed_0056dba0

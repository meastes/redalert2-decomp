// CellStruct FootClass::unknown_4cb8f0(int radius, int arg2) (0x004CB8F0)
// A cell to dock at: the unit's own cell when its land type is 5;
// otherwise, ring by ring out to the radius, the best-scoring cell
// (0x0047A230) that passes 0x004CB6D0 on the first ring with one (the zero
// cell when none does).
#include "shared/foot.hpp"
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0047A230@UnknownCellClass@@QAEHXZ=0047a230

CellStruct FootClass::unknown_4cb8f0(int radius, int arg2)
{
    CellStruct found = unknown_geometry_k;
    CellStruct center = Coord_Cell(Center_Coord());
    if (((UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(center))->unknown_ec == 5) {
        return center;
    }
    int best = -1;
    for (int ring = 1; ring < radius; ring++) {
        for (int index = -ring; index <= ring; index++) {
            CellStruct cell = center + CellStruct(index, -ring);
            if (unknown_4cb6d0(cell)) {
                int score = ((UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(cell))->Unknown_0047A230();
                if (score > best) {
                    best = score;
                    found = cell;
                }
            }
            cell = center + CellStruct(index, ring);
            if (unknown_4cb6d0(cell)) {
                int score = ((UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(cell))->Unknown_0047A230();
                if (score > best) {
                    best = score;
                    found = cell;
                }
            }
            cell = center + CellStruct(-ring, index);
            if (unknown_4cb6d0(cell)) {
                int score = ((UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(cell))->Unknown_0047A230();
                if (score > best) {
                    best = score;
                    found = cell;
                }
            }
            cell = center + CellStruct(ring, index);
            if (unknown_4cb6d0(cell)) {
                int score = ((UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(cell))->Unknown_0047A230();
                if (score > best) {
                    best = score;
                    found = cell;
                }
            }
        }
        if (best != -1) {
            break;
        }
    }
    return found;
}

// The map accessors used by the map-object units (Overlay.cpp, Smudge.cpp,
// SmudgeType.cpp, Terrain.cpp, ...). Including shared/map.hpp would pull in
// the screen layers and their header statics, so the units reach cells
// through the 0x008324E0 accessor declared in shared/object.hpp, as
// techno.hpp's Map_Cell does.
#ifndef RA2_SHARED_MAP_CELL_VIEW_HPP
#define RA2_SHARED_MAP_CELL_VIEW_HPP

#include "shared/object.hpp"
#include "shared/cell.hpp"

// The cell at a cell position (MapClass::operator[] 0x00548070).
inline CellClass &Map_Cell(CellStruct const &cell)
{
    return *(CellClass *)unknown_map_8324e0.Unknown_00548070(cell);
}

// The isometric tile types; only the flag that allows smudges is known.
class IsometricTileTypeClass {
public:
    char unknown_000[0x2B0];
    bool unknown_2b0;                       // +0x2B0 (smudges allowed; hypothesis)
};
extern DynamicVectorClass<IsometricTileTypeClass *> unknown_IsometricTileTypeClass_list_00a40cd0;

// A game flag the destructors test before ObjectClass slot 52 (0x00A40958;
// also declared by shared/bullet.hpp and shared/ms_message_box.hpp).
extern bool unknown_flag_a40958;

#endif

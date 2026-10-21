// MapClass: the cell map layer of the screen chain (Map.cpp, from 0x00547930;
// RTTI vtable 0x007A593C, 30 slots), derived from GScreenClass.
//
// Partial layout from the constructors 0x00547960 / 0x00547A60 and the cell
// accessors: the cells are a VectorClass<CellClass *> at +0x134 (vtable
// 0x007A59B8; Vector +0x138, VectorMax +0x13C) indexed Y * 512 + X; +0xE8 /
// +0xF8 are the map's two rectangles (TS MapSize / MapLocalSize naming is a
// hypothesis; only +0xF0, +0xF8 and +0xFC are read by the recovered code).
// Unrecovered members are kept as unknown_ padding.
#ifndef RA2_SHARED_MAP_HPP
#define RA2_SHARED_MAP_HPP

#include "shared/gscreen.hpp"

// Stand-in for CellClass (constructor 0x00470F10, destructor 0x00470E80):
// only the members the map accessors touch.
class CellClass {
public:
    char unknown_00[0x24];
    CellStruct MapCoords;           // +0x24 the cell's own coordinates
    char unknown_28[0x12C - 0x28];
    unsigned int unknown_12c;       // +0x12C flags; bit 3 answers IGameMap::Is_Visible
};

// The cell returned for coordinates outside the map (0x00A6F9F8; its
// MapCoords are set to the requested cell). Defined (with its dynamic
// initializer 0x00547930 and atexit destructor 0x00547950) in Map.cpp.
extern CellClass unknown_dummy_cell_a6f9f8;

class MapClass : public GScreenClass {
public:
    virtual long __stdcall Is_Visible(CellStruct cell);                         // slot 3 0x00547FA0

    // Cell at coord (leptons, 256 per cell), or the dummy cell when off map.
    CellClass &operator[](CoordStruct const &coord);                            // 0x00548000
    // Cell at cell, or the dummy cell when outside the 512 x 512 index range.
    CellClass &operator[](CellStruct const &cell);                              // 0x00548070
    // Whether the cell slot is filled (no range check).
    bool Has_Cell(CellStruct const &cell);                                      // 0x005480B0

    // Isometric coordinate transforms between map and rectangle space
    // (names unknown; the out-of-line copies 0x00547D40, 0x00547DB0,
    // 0x00547E50, 0x00547E90 and 0x00547EE0 have no direct callers).
    Point2D Unknown_00547D40(Point2D const &point);
    Point2D Unknown_00547D70(Point2D const &point);    // 0x00547D40 after adding +0xF8/+0xFC
    Point2D Unknown_00547DB0(Point2D const &point);    // inverse of 0x00547D40
    Point2D Unknown_00547DF0(Point2D const &point);    // 0x00547DB0, then less +0xF8/+0xFC
    CellStruct Unknown_00547E50(CellStruct const &cell);
    CellStruct Unknown_00547E90(CellStruct const &cell);
    CellStruct Unknown_00547EE0(CellStruct const &cell);
    CellStruct Unknown_00547F30(CellStruct const &cell);

    char unknown_10[0xE8 - 0x10];
    Rect MapSize;                   // +0xE8 (Width +0xF0)
    Rect MapLocalSize;              // +0xF8 (X +0xF8, Y +0xFC)
    char unknown_108[0x134 - 0x108];
    void *unknown_vector_vptr_134;  // +0x134 VectorClass<CellClass *> (vtable 0x007A59B8)
    CellClass **Cells;              // +0x138 Vector
    int CellsMax;                   // +0x13C VectorMax
};

#endif

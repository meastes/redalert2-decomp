// Map coordinates: CoordStruct (leptons, x/y/z) and CellStruct (cell x/y).
// Layouts from AbstractClass/ObjectClass (Center_Coord returns a
// CoordStruct) and the per-unit zero constants of
// shared/unknown_geometry.hpp. Names follow Westwood's TS/RA2 vocabulary.
#ifndef RA2_SHARED_COORD_HPP
#define RA2_SHARED_COORD_HPP

struct CoordStruct {
    CoordStruct() {}
    CoordStruct(int x, int y, int z) : X(x), Y(y), Z(z) {}
    // Member-wise sum (AnimClass::Center_Coord, 0x00420D90).
    CoordStruct operator+(CoordStruct const &coord) const
    {
        return CoordStruct(X + coord.X, Y + coord.Y, Z + coord.Z);
    }
    int X;
    int Y;
    int Z;
};

struct CellStruct {
    CellStruct() {}
    CellStruct(short x, short y) : X(x), Y(y) {}
    short X;
    short Y;
};

#endif

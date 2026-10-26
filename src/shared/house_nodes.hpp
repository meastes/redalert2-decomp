// AngerStruct and ScoutStruct: the elements of HouseClass's AngerNodes and ScoutNodes
// (sizes from the constructor; names are hypotheses). Kept out of shared/house.hpp so the
// VectorClass template members that copy them can be compiled without the whole House layout.
#ifndef RA2_SHARED_HOUSE_NODES_HPP
#define RA2_SHARED_HOUSE_NODES_HPP

class HouseClass;

struct AngerStruct {
    AngerStruct() : House(0), Value(0) {}
    AngerStruct(AngerStruct const &other) : House(other.House), Value(other.Value) {}   // user copy constructor (member-wise; VectorClass<AngerStruct>::Fetch 0x004F6CB0)
    AngerStruct(HouseClass *house, int value) : House(house), Value(value) {}
    HouseClass *House;
    int Value;
};
struct ScoutStruct {
    ScoutStruct() : House(0), IsPreferred(false) {}
    ScoutStruct(ScoutStruct const &other) : House(other.House), IsPreferred(other.IsPreferred) {}   // user copy constructor (VectorClass<ScoutStruct>::Fetch 0x004F6D20)
    ScoutStruct(HouseClass *house, bool preferred) : House(house), IsPreferred(preferred) {}
    HouseClass *House;
    bool IsPreferred;
};
inline bool operator==(AngerStruct const &a, AngerStruct const &b) { return a.House == b.House && a.Value == b.Value; }
inline bool operator!=(AngerStruct const &a, AngerStruct const &b) { return !(a == b); }
inline bool operator==(ScoutStruct const &a, ScoutStruct const &b) { return a.House == b.House && a.IsPreferred == b.IsPreferred; }
inline bool operator!=(ScoutStruct const &a, ScoutStruct const &b) { return !(a == b); }
#endif

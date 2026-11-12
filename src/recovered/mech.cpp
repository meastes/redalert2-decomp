// mech.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/mech.json carries the addresses and the rows that
// stay in their own files.


#include "shared/unknown_geometry.hpp"
#include "shared/unknown_static_rect.hpp"
#include "shared/mech_locomotion.hpp"
#include "shared/cell.hpp"
#include "shared/foot.hpp"


// Header-static dynamic initializers of the unit at 0x005914E0:  the
// shared/unknown_geometry.hpp constants and unknown_static_rect.hpp
// (0x005914E0-0x005916C6); the other
// drafts of this plan are emitted by these includes.


// Dynamic initializer (0x00591510, _$E) of b from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591530, _$E) of c from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591550, _$E) of angle45 from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591570, _$E) of angle60 from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591590, _$E) of angle90 from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x005915B0, _$E) of g from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x005915F0, _$E) of h from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591620, _$E) of i from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591650, _$E) of j from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591680, _$E) of k from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x00591690, _$E) of l from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// Dynamic initializer (0x005916B0, _$E) of static_rect from the header(s) included
// by HeaderStatics_diagonal_init_005914e0.cpp; no source of its own.


// MechLocomotionClass::MechLocomotionClass() (0x005916D0)
// No destination or head-to coordinate, not moving.

MechLocomotionClass::MechLocomotionClass() :
    unknown_18(unknown_geometry_l),
    unknown_24(unknown_geometry_l),
    unknown_30(false)
{
}


// MechLocomotionClass::~MechLocomotionClass() (0x00591730)

MechLocomotionClass::~MechLocomotionClass()
{
}


// bool __stdcall MechLocomotionClass::Is_Moving() (0x00591750, ILocomotion 4)

bool __stdcall MechLocomotionClass::Is_Moving()
{
    return unknown_30;
}


// CoordStruct __stdcall MechLocomotionClass::Destination() (0x00591760, ILocomotion 5)
// The destination while moving, otherwise none.

CoordStruct __stdcall MechLocomotionClass::Destination()
{
    if (Is_Moving()) {
        return CoordStruct(unknown_18.X, unknown_18.Y, unknown_18.Z);
    }
    return CoordStruct(unknown_geometry_l.X, unknown_geometry_l.Y, unknown_geometry_l.Z);
}


// CoordStruct __stdcall MechLocomotionClass::Head_To_Coord() (0x005917C0, ILocomotion 6)
// The head-to coordinate when set, otherwise where the linked object is.

CoordStruct __stdcall MechLocomotionClass::Head_To_Coord()
{
    if (unknown_24 != unknown_geometry_l) {
        return CoordStruct(unknown_24.X, unknown_24.Y, unknown_24.Z);
    }
    CoordStruct coord = LinkedTo->Coord;
    return coord;
}


// bool __stdcall MechLocomotionClass::Process() (0x00591840, ILocomotion 16)
// One step (0x005919A0), then whether still moving.

bool __stdcall MechLocomotionClass::Process()
{
    Movement_AI(true);
    return Is_Moving();
}


// void __stdcall MechLocomotionClass::Move_To(CoordStruct to) (0x00591860, ILocomotion 17)
// Unless the linked object is busy (slots 201, 202, 111, 112), heads for
// the coordinate (raised on flagged cells) and starts moving.

void __stdcall MechLocomotionClass::Move_To(CoordStruct to)
{
    if (!LinkedTo->unknown_slot201() && !LinkedTo->unknown_slot202()
        && !LinkedTo->unknown_slot111() && !LinkedTo->unknown_slot112()) {
        // The original copies the argument member by member first.
        to = CoordStruct(to.X, to.Y, to.Z);
        unknown_18 = to;
        if (Loco_Cell(to)->Flags & 0x100) {
            unknown_18.Z += Unknown_006A29B0(60);
        }
        unknown_30 = true;
    }
}


// void __stdcall MechLocomotionClass::Stop_Moving() (0x00591900, ILocomotion 18)
// Drops the destination; stops unless a head-to coordinate remains.

void __stdcall MechLocomotionClass::Stop_Moving()
{
    unknown_18 = unknown_geometry_l;
    if (unknown_24 == unknown_geometry_l) {
        unknown_30 = false;
    }
}


// void __stdcall MechLocomotionClass::Do_Turn(UnknownFacingDir dir) (0x00591950, ILocomotion 19)
// Turns the linked object's body facing.

void __stdcall MechLocomotionClass::Do_Turn(UnknownFacingDir dir)
{
    LinkedTo->unknown_2e0.Set_Desired(UnknownFacingDir(dir));
}


// void __stdcall MechLocomotionClass::Force_Immediate_Destination(CoordStruct coord) (0x00591980, ILocomotion 30)

void __stdcall MechLocomotionClass::Force_Immediate_Destination(CoordStruct coord)
{
    unknown_24 = CoordStruct(coord.X, coord.Y, coord.Z);
}


// bool MechLocomotionClass::Mark_Head_To(CoordStruct const &coord) (0x00592F70)
// Heads for a coordinate on the ground (raised by the bridge height on a
// bridge cell well below the object): clears the old head-to mark, takes
// the coordinate when its cell can be entered, and marks the head-to cell
// (or, when none and +0x7D is set, the object's own cell). True when a
// head-to coordinate was taken.

bool MechLocomotionClass::Mark_Head_To(CoordStruct const &coord)
{
    CoordStruct to = coord;
    if (to != unknown_geometry_l) {
        to.Z = Map.Get_Height_GL(to);
        if (Loco_Cell(coord)->Flags & 0x100) {
            if (Object_Coord(LinkedTo).Z > to.Z + unknown_geometry_g * 2 + unknown_geometry_g) {
                to.Z += unknown_geometry_j;
            }
        }
    }
    if (unknown_24 != unknown_geometry_l) {
        LinkedTo->Clear_Occupy_Bit(unknown_24);
    }
    if (Map[to].Goodie_Check(LinkedTo) && !LinkedTo->unknown_76) {
        unknown_24 = to;
    } else {
        unknown_24 = unknown_geometry_l;
        if (!LinkedTo->unknown_7d) {
            return false;
        }
    }
    if (unknown_24 != unknown_geometry_l) {
        LinkedTo->Set_Occupy_Bit(unknown_24);
        return true;
    }
    LinkedTo->Set_Occupy_Bit(Object_Coord(LinkedTo));
    return false;
}


// HRESULT __stdcall MechLocomotionClass::GetClassID(GUID *clsid) (0x00593120)

HRESULT __stdcall MechLocomotionClass::GetClassID(GUID *clsid)
{
    if (clsid == 0) {
        return E_POINTER;
    }
    *clsid = CLSID_MechLocomotionClass;
    return S_OK;
}


// HRESULT __stdcall MechLocomotionClass::Load(IStream *stream) (0x00593160)
// LocomotionClass::Load, then rebuilt in place.

HRESULT __stdcall MechLocomotionClass::Load(IStream *stream)
{
    HRESULT result = LocomotionClass::Load(stream);
    if (SUCCEEDED(result)) {
        new (this) MechLocomotionClass(NoInitClass());
    }
    return result;
}


// int __stdcall MechLocomotionClass::Layer() (0x00593190, ILocomotion 29)
// Layer 2 (hypothesis: ground).

int __stdcall MechLocomotionClass::Layer()
{
    return 2;
}


// bool __stdcall MechLocomotionClass::Is_Moving_Now() (0x005931A0, ILocomotion 32)
// Turning, or moving toward a head-to coordinate with some speed.

bool __stdcall MechLocomotionClass::Is_Moving_Now()
{
    if (LinkedTo->unknown_2e0.Is_Rotating()) {
        return true;
    }
    if (Is_Moving() && unknown_24 != unknown_geometry_l && LinkedTo->unknown_slot303() > 0) {
        return true;
    }
    return false;
}


// void __stdcall MechLocomotionClass::Mark_All_Occupation_Bits(int mark) (ILocomotion 39)
// Lifting the mark (0) clears the occupation of the head-to coordinate (object slot 59).

void __stdcall MechLocomotionClass::Mark_All_Occupation_Bits(int mark)
{
    if (mark == 0) {
        UnknownCoord434820 coord = Head_To_Coord();
        LinkedTo->Clear_Occupy_Bit(coord);
    }
}


// bool __stdcall MechLocomotionClass::Is_Moving_Here(CoordStruct to) (0x00593260, ILocomotion 40)
// The head-to coordinate is in the cell of the coordinate and within the
// height tolerance of it.

bool __stdcall MechLocomotionClass::Is_Moving_Here(CoordStruct to)
{
    CoordStruct head = Head_To_Coord();
    if (Coord_Cell(head) == Coord_Cell(to) && abs(head.Z - to.Z) <= unknown_geometry_g) {
        return true;
    }
    return false;
}


// int MechLocomotionClass::Size() (0x00593300): inline in shared/mech_locomotion.hpp, emitted with the vtable; no source of its own.


// void *MechLocomotionClass::`scalar deleting destructor'(unsigned int flags) (0x00593310)
// Compiler-generated with the vtable (the destructor inlined). No source of its own.

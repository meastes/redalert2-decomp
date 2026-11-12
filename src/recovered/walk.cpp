// walk.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/walk.json carries the addresses and the rows that
// stay in their own files.


#define RA2_COORD_AS_CELL  // the unit expands CoordStruct::As_Cell and the Cell comparisons (shared/coord.hpp)
#include "shared/shape_file.hpp"
#include "shared/unknown_geometry.hpp"
#include "shared/walk_locomotion.hpp"
#include "shared/cell.hpp"
#include "shared/com_ptr.hpp"
#include "shared/foot.hpp"


// Header-static dynamic initializers of the unit at 0x0071DC10: the shape_file.hpp empty rect and the
// shared/unknown_geometry.hpp constants (0x0071DC10-0x0071DDF1); the other
// drafts of this plan are emitted by these includes.


// Dynamic initializer (0x0071DC30, _$E) of diagonal from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DC60, _$E) of b from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DC80, _$E) of c from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DCA0, _$E) of angle45 from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DCC0, _$E) of angle60 from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DCE0, _$E) of angle90 from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DD00, _$E) of g from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DD40, _$E) of h from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DD70, _$E) of i from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DDA0, _$E) of j from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DDD0, _$E) of k from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// Dynamic initializer (0x0071DDE0, _$E) of l from the header(s) included
// by HeaderStatics_empty_rect_init_0071dc10.cpp; no source of its own.


// WalkLocomotionClass::WalkLocomotionClass() (0x0071DE00)

WalkLocomotionClass::WalkLocomotionClass() :
    unknown_1c(unknown_geometry_l),
    unknown_28(unknown_geometry_l),
    unknown_34(false),
    unknown_35(false),
    unknown_36(false)
{
}


// WalkLocomotionClass::~WalkLocomotionClass() (0x0071DE70)
// Releases the carried locomotor.

WalkLocomotionClass::~WalkLocomotionClass()
{
}


// bool __stdcall WalkLocomotionClass::Is_Moving() (0x0071DEA0, ILocomotion 4)

bool __stdcall WalkLocomotionClass::Is_Moving()
{
    return unknown_34;
}


// bool __stdcall WalkLocomotionClass::Is_Moving_Now() (0x0071DEB0, ILocomotion 32)
// Moving, with speed, toward a head-to coordinate.

bool __stdcall WalkLocomotionClass::Is_Moving_Now()
{
    if (Is_Moving() && LinkedTo->unknown_468 > 0.0 && unknown_28 != unknown_geometry_l) {
        return true;
    }
    return false;
}


// CoordStruct __stdcall WalkLocomotionClass::Destination() (0x0071DF10, ILocomotion 5)

CoordStruct __stdcall WalkLocomotionClass::Destination()
{
    if (Is_Moving()) {
        return CoordStruct(unknown_1c.X, unknown_1c.Y, unknown_1c.Z);
    }
    return CoordStruct(unknown_geometry_l.X, unknown_geometry_l.Y, unknown_geometry_l.Z);
}


// CoordStruct __stdcall WalkLocomotionClass::Head_To_Coord() (0x0071DF70, ILocomotion 6)

CoordStruct __stdcall WalkLocomotionClass::Head_To_Coord()
{
    if (unknown_28 != unknown_geometry_l) {
        return CoordStruct(unknown_28.X, unknown_28.Y, unknown_28.Z);
    }
    CoordStruct coord = LinkedTo->Coord;
    return coord;
}


// bool __stdcall WalkLocomotionClass::Process() (0x0071DFF0, ILocomotion 16)
// One step (0x0071E220) under the processing flag, then whether moving.

bool __stdcall WalkLocomotionClass::Process()
{
    unknown_35 = true;
    unknown_71e220(true);
    unknown_35 = false;
    return Is_Moving();
}


// void __stdcall WalkLocomotionClass::Move_To(CoordStruct to) (0x0071E020, ILocomotion 17)
// Unless the linked object is busy (slots 201, 111, 112), heads for the
// coordinate (raised on flagged cells); a null coordinate without a
// head-to coordinate ends the walk (slot 308).

void __stdcall WalkLocomotionClass::Move_To(CoordStruct to)
{
    if (!LinkedTo->unknown_slot201() && !LinkedTo->unknown_slot111() && !LinkedTo->unknown_slot112()) {
        unknown_1c = CoordStruct(to.X, to.Y, to.Z);
        if (to != unknown_geometry_l) {
            to = CoordStruct(to.X, to.Y, to.Z);
            if (Loco_Cell(to)->Flags & 0x100) {
                unknown_1c.Z += Unknown_006A29B0(60);
            }
            unknown_34 = true;
        } else if (unknown_28 == unknown_geometry_l) {
            bool moving = unknown_34;
            unknown_34 = false;
            if (moving) {
                LinkedTo->unknown_slot308();
            }
        }
    }
}


// void __stdcall WalkLocomotionClass::Stop_Moving() (0x0071E110, ILocomotion 18)
// Drops the destination; without a head-to coordinate the walk ends and
// the linked object is told (slot 308).

void __stdcall WalkLocomotionClass::Stop_Moving()
{
    unknown_1c = unknown_geometry_l;
    if (unknown_28 == unknown_geometry_l) {
        unknown_34 = false;
        unknown_36 = false;
        LinkedTo->unknown_slot308();
    }
}


// void __stdcall WalkLocomotionClass::Do_Turn(UnknownFacingDir dir) (0x0071E170, ILocomotion 19)
// Faces the direction at once.

void __stdcall WalkLocomotionClass::Do_Turn(UnknownFacingDir dir)
{
    LinkedTo->unknown_2e0.Set(UnknownFacingDir(dir));
}


// void __stdcall WalkLocomotionClass::Force_Immediate_Destination(CoordStruct coord) (0x0071E1A0, ILocomotion 30)
// Sets the head-to coordinate; with neither it nor a destination the walk
// ends (slot 308 when it was moving).

void __stdcall WalkLocomotionClass::Force_Immediate_Destination(CoordStruct coord)
{
    bool moving = unknown_34;
    unknown_28 = CoordStruct(coord.X, coord.Y, coord.Z);
    if (unknown_28 == unknown_geometry_l && unknown_1c == unknown_geometry_l) {
        unknown_34 = false;
        if (moving) {
            LinkedTo->unknown_slot308();
        }
    }
}


// bool WalkLocomotionClass::Mark_Head_To(CoordStruct const &coord) (0x0071F590; TibSun walk.cpp Mark_Head_To)
// Releases the old head-to mark, claims the free spot nearest coord (any spot when the
// navigation target is the unit, aircraft or building at coord; the bridge spot when
// the object is well above the ground of an under-bridge cell) and marks it, or the
// object's own spot. True when a head-to coordinate was taken.

bool WalkLocomotionClass::Mark_Head_To(CoordStruct const &coord)
{
    if (unknown_28 != unknown_geometry_l) {
        LinkedTo->Clear_Occupy_Bit(unknown_28);
    } else {
        LinkedTo->Clear_Occupy_Bit(Object_Coord(LinkedTo));
    }

    CoordStruct crd = coord;
    bool any_spot = false;

    if (coord != unknown_geometry_l) {
        if (LinkedTo->Get_Mission() == 8 || LinkedTo->Get_Mission() == 9 || LinkedTo->Get_Mission() == 7
            || LinkedTo->Get_Mission() == 11 || LinkedTo->Get_Mission() == 25) {
            ObjectClass *unit = (ObjectClass *)LinkedTo->unknown_494;
            if (unit != 0 && unit->Kind_Of() == 1 && unit->unknown_slot104() == coord.As_Cell()) {
                any_spot = true;
            }
            ObjectClass *aircraft = (ObjectClass *)LinkedTo->unknown_494;
            if (aircraft != 0 && aircraft->Kind_Of() == 2 && aircraft->unknown_slot104() == coord.As_Cell()) {
                any_spot = true;
            }
            ObjectClass *building = (ObjectClass *)LinkedTo->unknown_494;
            if (building != 0 && building->Kind_Of() == 6 && Map[coord].Cell_Building() == building) {
                any_spot = true;
            }
        }

        bool isbridge = Map[crd].IsUnderBridge && Object_Coord(LinkedTo).Z > unknown_geometry_g * 3 + Map.Get_Height_GL(crd);
        unknown_28 = Map[crd].Closest_Free_Spot(crd, any_spot, isbridge);

        if (!Map[unknown_28].Goodie_Check(LinkedTo) && !LinkedTo->unknown_76) {
            unknown_28 = unknown_geometry_l;
            if (!LinkedTo->unknown_7d) {
                return false;
            }
        }
    } else {
        unknown_28 = coord;
    }

    if (unknown_28 != unknown_geometry_l) {
        LinkedTo->Set_Occupy_Bit(unknown_28);
        return true;
    }

    LinkedTo->Set_Occupy_Bit(Object_Coord(LinkedTo));
    return false;
}


// HRESULT __stdcall WalkLocomotionClass::GetClassID(GUID *clsid) (0x0071F900)

HRESULT __stdcall WalkLocomotionClass::GetClassID(GUID *clsid)
{
    if (clsid == 0) {
        return E_POINTER;
    }
    *clsid = CLSID_WalkLocomotionClass;
    return S_OK;
}


// HRESULT __stdcall WalkLocomotionClass::Load(IStream *stream) (0x0071F940)
// LocomotionClass::Load, rebuilt in place; then a flag and, when set, the
// carried locomotor (OleLoadFromStream).

HRESULT __stdcall WalkLocomotionClass::Load(IStream *stream)
{
    HRESULT result = LocomotionClass::Load(stream);
    if (SUCCEEDED(result)) {
        new (this) WalkLocomotionClass(NoInitClass());
        bool piggybacking;
        stream->Read(&piggybacking, sizeof(piggybacking), 0);
        if (piggybacking) {
            result = OleLoadFromStream(stream, IID_ILocomotion, (void **)&Piggybacker);
        }
    }
    return result;
}


// HRESULT __stdcall WalkLocomotionClass::Save(IStream *stream, BOOL clear_dirty) (0x0071F9C0)
// LocomotionClass::Save, then whether a locomotor is carried and, if so,
// that locomotor (OleSaveToStream through its IPersistStream).

HRESULT __stdcall WalkLocomotionClass::Save(IStream *stream, BOOL clear_dirty)
{
    HRESULT result = LocomotionClass::Save(stream, clear_dirty);
    if (FAILED(result)) {
        return result;
    }
    bool piggybacking;
    if (Piggybacker != 0) {
        piggybacking = true;
        stream->Write(&piggybacking, sizeof(piggybacking), 0);
        UnknownComPtr<IPersistStream, &unknown_uuid_IPersistStream_7d5f38> persist(static_cast<ILocomotion *>(Piggybacker));
        return OleSaveToStream(persist, stream);
    }
    piggybacking = false;
    stream->Write(&piggybacking, sizeof(piggybacking), 0);
    return result;
}


// int __stdcall WalkLocomotionClass::Layer() (0x0071FAA0, ILocomotion 29)

int __stdcall WalkLocomotionClass::Layer()
{
    return 2;
}


// HRESULT __stdcall WalkLocomotionClass::QueryInterface(GUID const &iid, void **object) (0x0071FAB0)
// The base interfaces, then IPiggyback.

HRESULT __stdcall WalkLocomotionClass::QueryInterface(GUID const &iid, void **object)
{
    HRESULT result = LocomotionClass::QueryInterface(iid, object);
    if (result == E_NOINTERFACE) {
        if (iid == IID_IPiggyback) {
            *object = static_cast<IPiggyback *>(this);
        }
        if (*object == 0) {
            return E_NOINTERFACE;
        }
        AddRef();
        result = S_OK;
    }
    return result;
}


// HRESULT __stdcall WalkLocomotionClass::Begin_Piggyback(ILocomotion *pointer) (0x0071FB10, IPiggyback 3)
// Carries the locomotor unless one is already carried.

HRESULT __stdcall WalkLocomotionClass::Begin_Piggyback(ILocomotion *pointer)
{
    if (pointer == 0) {
        return E_POINTER;
    }
    if (Piggybacker == 0) {
        Piggybacker = pointer;
        return S_OK;
    }
    return E_FAIL;
}


// HRESULT __stdcall WalkLocomotionClass::End_Piggyback(ILocomotion **pointer) (0x0071FB60, IPiggyback 4)
// Hands the carried locomotor (and its reference) back.

HRESULT __stdcall WalkLocomotionClass::End_Piggyback(ILocomotion **pointer)
{
    if (pointer == 0) {
        return E_POINTER;
    }
    if (Piggybacker != 0) {
        *pointer = Piggybacker.Pointer;
        Piggybacker.Pointer = 0;
        return S_OK;
    }
    return S_FALSE;
}


// bool __stdcall WalkLocomotionClass::Is_Ok_To_End() (0x0071FBA0, IPiggyback 5)
// Once stopped (and not processing) while carrying a locomotor.

bool __stdcall WalkLocomotionClass::Is_Ok_To_End()
{
    if (!Is_Moving() && Piggybacker != 0 && !unknown_35) {
        return true;
    }
    return false;
}


// HRESULT __stdcall WalkLocomotionClass::Piggyback_CLSID(GUID *classid) (0x0071FBD0, IPiggyback 6)
// The class ID of the carried locomotor, or this locomotor's own when none is
// carried; each is queried for IPersist (TibSun Drive.cpp Piggyback_CLSID).

HRESULT __stdcall WalkLocomotionClass::Piggyback_CLSID(GUID *classid)
{
    if (classid == 0) {
        return E_POINTER;
    }
    if (Piggybacker) {
        UnknownComPtr<IPersist, &unknown_uuid_IPersist_7cf208> persist(Piggybacker);
        if (persist == 0) {
            return E_FAIL;
        }
        return persist->GetClassID(classid);
    }
    UnknownHeldComPtr<IPersist, &unknown_uuid_IPersist_7cf208> persist(static_cast<IPersistStream *>(this));
    if (persist == 0) {
        return E_FAIL;
    }
    return persist->GetClassID(classid);
}


// void __stdcall WalkLocomotionClass::Mark_All_Occupation_Bits(int mark) (ILocomotion 39)
// Lifting the mark (0) clears the occupation of the head-to coordinate (object slot 59).

void __stdcall WalkLocomotionClass::Mark_All_Occupation_Bits(int mark)
{
    if (mark == 0) {
        UnknownCoord434820 coord = Head_To_Coord();
        LinkedTo->Clear_Occupy_Bit(coord);
    }
}


// bool __stdcall WalkLocomotionClass::Is_Moving_Here(CoordStruct to) (0x0071FD30, ILocomotion 40)
// The head-to coordinate is in the cell of the coordinate and within the
// height tolerance of it.

bool __stdcall WalkLocomotionClass::Is_Moving_Here(CoordStruct to)
{
    CoordStruct head = Head_To_Coord();
    if (Coord_Cell(head) == Coord_Cell(to) && abs(head.Z - to.Z) <= unknown_geometry_g) {
        return true;
    }
    return false;
}


// bool __stdcall WalkLocomotionClass::Is_Really_Moving_Now() (0x0071FDD0, ILocomotion 42)

bool __stdcall WalkLocomotionClass::Is_Really_Moving_Now()
{
    return unknown_36;
}


// unsigned long __stdcall WalkLocomotionClass::AddRef() (0x0071FDE0)

unsigned long __stdcall WalkLocomotionClass::AddRef()
{
    return LocomotionClass::AddRef();
}


// unsigned long __stdcall WalkLocomotionClass::Release() (0x0071FDF0)

unsigned long __stdcall WalkLocomotionClass::Release()
{
    return LocomotionClass::Release();
}


// bool __stdcall WalkLocomotionClass::Is_Piggybacking() (0x0071FE00, IPiggyback 7)

bool __stdcall WalkLocomotionClass::Is_Piggybacking()
{
    return Piggybacker != 0;
}


// void __stdcall WalkLocomotionClass::Stop_Movement_Animation() (0x0071FE20, ILocomotion 43)

void __stdcall WalkLocomotionClass::Stop_Movement_Animation()
{
    unknown_36 = false;
}


// int WalkLocomotionClass::Size() (0x0071FE30): inline in shared/walk_locomotion.hpp, emitted with the vtable; no source of its own.


// void *WalkLocomotionClass::`scalar deleting destructor'(unsigned int flags) (0x0071FE40)
// Compiler-generated with the vtable (the destructor inlined). No source of its own.


// WalkLocomotionClass::QueryInterface adjustor thunk for ILocomotion (0x0071FE90)
// Compiler generated (this adjusted, then QueryInterface). No source of its own.


// WalkLocomotionClass::AddRef adjustor thunk for ILocomotion (0x0071FEA0)
// Compiler generated (this adjusted, then AddRef). No source of its own.


// WalkLocomotionClass::Release adjustor thunk for ILocomotion (0x0071FEB0)
// Compiler generated (this adjusted, then Release). No source of its own.


// WalkLocomotionClass::QueryInterface adjustor thunk for IPiggyback (0x0071FEC0)
// Compiler generated (this adjusted, then QueryInterface). No source of its own.


// WalkLocomotionClass::AddRef adjustor thunk for IPiggyback (0x0071FED0)
// Compiler generated (this adjusted, then AddRef). No source of its own.


// WalkLocomotionClass::Release adjustor thunk for IPiggyback (0x0071FEE0)
// Compiler generated (this adjusted, then Release). No source of its own.

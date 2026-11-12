// empulse.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/empulse.json carries the addresses and the rows that
// stay in their own files.


// Header-static dynamic initializers of the unit at 0x004B4970 and its
// list globals (EMPulseClass); the other drafts of this plan are emitted by this file.
// A list whose atexit thunk tests and sets a guard bit is a static data
// member (VC6 guards their destruction); its owner class is a hypothesis.
#include "shared/unknown_geometry.hpp"
#include "shared/unknown_static_rect.hpp"
#ifndef VECTOR_IMPLEMENT_ALL
#define VECTOR_IMPLEMENT_ALL
#endif
#include "shared/vector_class.hpp"

// Complete evidenced class layout for this sweep.
#include "shared/unknown_globals.hpp"
#include "shared/abstract.hpp"
#include "shared/empulse_class.hpp"

DynamicVectorClass<EMPulseClass *> EMPulseClass::Array;


// Dynamic initializer (0x004B49A0, _$E5) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B49C0, _$E8) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B49E0, _$E11) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4A00, _$E14) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4A20, _$E17) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4A40, _$E20) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4A80, _$E23) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4AB0, _$E26) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4AE0, _$E29) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4B10, _$E32) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4B20, _$E35) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4B40, _$E38) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// Dynamic initializer (0x004B4B60, _$E45) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


// atexit destructor (0x004B4BA0, _$E42) emitted by HeaderStatics_diagonal_init_004b4970.cpp; no source of its own.


#define VECTOR_IMPLEMENT_VECTOR_ACCESSORS
#define VECTOR_IMPLEMENT_DYNAMIC_ACCESSORS
#define VECTOR_IMPLEMENT_DYNAMIC_ADD
#define VECTOR_IMPLEMENT_DYNAMIC_DELETE_OBJECT
#define VECTOR_IMPLEMENT_DYNAMIC_DELETE_INDEX

EMPulseClass::~EMPulseClass()
{
    if (unknown_flag_a40958) Clear_Cells_004B5210();
    Unknown_006ECB90(this, true);
    Array.Delete(this);
}
EMPulseClass::EMPulseClass(Cell position, int radius, int duration, TechnoClass *source)
    : Position(position), Radius(radius), CreatedFrame(Frame), Duration(duration)
{
    Create_ID();
    Array.Add(this);
    Apply_004B4E30(source);
}
EMPulseClass::EMPulseClass(NoInitClass const &noinit) : AbstractClass(noinit)
{
}
void EMPulseClass::Compute_CRC(WWCRCEngine &crc) const
{
    AbstractClass::Compute_CRC(crc);
    crc(Position.X);
    crc(Position.Y);
    crc((long)Radius);
    crc((long)CreatedFrame);
    crc((long)Duration);
}
HRESULT __stdcall EMPulseClass::Load(IStream *stream)
{
    HRESULT result = AbstractClass::Load(stream);
    if (result >= 0) {
        NoInitClass noinit;
        new(this) EMPulseClass(noinit);
        result = 0;
    }
    return result;
}
void EMPulseClass::Delete_All_004B4DC0()
{
    while (Array.Count()) delete Array[0];
}
void EMPulseClass::Expire_004B4DF0()
{
    for (int index=Array.Count()-1; index>=0; --index) {
        EMPulseClass *pulse=Array[index];
        if (Frame >= pulse->Duration + pulse->CreatedFrame) delete pulse;
    }
}


// Emitted by EMPulseClass_Construct_004b4c00.cpp, which defines the lifetime family in one translation unit.


// Emitted by EMPulseClass_Construct_004b4c00.cpp, which defines the lifetime family in one translation unit.


// Emitted by EMPulseClass_Construct_004b4c00.cpp, which defines the lifetime family in one translation unit.


// Emitted by EMPulseClass_Construct_004b4c00.cpp, which defines the lifetime family in one translation unit.


#include "shared/map.hpp"
#include "shared/map_view.hpp"
#include "shared/cell.hpp"
#include "shared/building.hpp"
#include "shared/building_type.hpp"
#include "shared/unit.hpp"
#include "shared/unit_type.hpp"
#include "shared/aircraft.hpp"
#include "shared/anim.hpp"
#include "shared/rules.hpp"
#include "shared/random.hpp"
#include "shared/unknown_vector3.hpp"
// Existing full map and shared object interfaces; no reserved headers edited.
// The source pointer is forwarded to Foot slot224 and then the existing
// TechnoClass::unknown_6d3040(TechnoClass *) (004CD4B0 evidence).

inline CoordStruct EMPulse_Cell_Center(Cell const &cell)
{
    return CoordStruct(cell.X*256+128,cell.Y*256+128,0);
}
inline UnknownVector3 EMPulse_Offset(CoordStruct const &position, CoordStruct const &center)
{
    return UnknownVector3(position.X-center.X,position.Y-center.Y,position.Z-center.Z);
}

void EMPulseClass::Apply_004B4E30(TechnoClass *source)
{
    Cell cell;
    if (CreatedFrame + Duration > Frame) {
        int radiusSquared = Radius * Radius;
        for (int index=0; index<Aircraft.Count(); ++index) {
            AircraftClass *aircraft=Aircraft[index];
            if (aircraft->unknown_74 && !aircraft->unknown_76 && !aircraft->In_Air() && aircraft->Strength>0) {
                UnknownVector3 delta;
                delta=EMPulse_Offset(aircraft->Center_Coord(),EMPulse_Cell_Center(Position));
                if (delta.Length() < Radius*256) aircraft->unknown_slot224((int)source);
            }
        }
        for (int y=-Radius; y<=Radius; ++y) {
            for (int x=-Radius; x<=Radius; ++x) {
                cell=Cell((short)(Position.X+x),(short)(Position.Y+y));
                if (cell.X>=0 && cell.X<512 && cell.Y>=0 && cell.Y<512 && Map.Has_Cell(cell)) {
                    int dx=cell.X-Position.X;
                    int dy=cell.Y-Position.Y;
                    if (dy*dy+dx*dx <= radiusSquared) {
                        CellClass *mapCell=&Map[cell];
                        BuildingClass *building=(BuildingClass *)mapCell->Cell_Building();
                        if (building) {
                            Cell building_cell=Coord_Cell(building->Center_Coord());
                            if (building_cell==cell && !building->Type->InvisibleInGame) {
                                building->unknown_44d6c0();
                                building->unknown_3fc=Duration;
                                if (building->Type->Radar) building->House->unknown_5669=true;
                            }
                        } else {
                            bool active=false;
                            ObjectClass *object=mapCell->Cell_Techno(Point2D(0,0),false,0);
                            if (object && (object->Kind_Of()==1 || object->Kind_Of()==2)) active=object->AbstractFlags.IsFoot;
                            if (active) {
                                FootClass *foot=(FootClass *)object;
                                if (foot->Locomotor && ((foot->Kind_Of()!=1 || !((UnitClass *)foot)->Type->LargeVisceroid)
                                    || !((UnitClass *)foot)->Type->SmallVisceroid)) {
                                    foot->Locomotor.Checked()->Power_Off();
                                    if (foot->Locomotor.Checked()->Is_Moving()) foot->Locomotor.Checked()->Stop_Moving();
                                    foot->unknown_3fc=Duration;
                                    AnimClass *effect=(AnimClass *)operator new(sizeof(AnimClass));
                                    if (effect) {
                                        int delay=unknown_id_source_a3d290->Random()(0,25);
                                        effect=new(effect) AnimClass(Rules->unknown_1438,foot->Center_Coord(),delay,1,0x600,0);
                                    }
                                    if (effect) effect->Attach_To(foot);
                                }
                            }

                        }
                    }
                }
            }
        }
    }
}


// Use existing canonical map declarations; no map-header proposal.

void EMPulseClass::Clear_Cells_004B5210()
{
    int y = -Radius;
    int radiusSquared = Radius * Radius;
    for (; y <= Radius; ++y) {
        for (int x = -Radius; x <= Radius; ++x) {
            Cell cell;
            cell = Cell((short)(Position.X + x), (short)(Position.Y + y));
            if (cell.X >= 0 && cell.X < 512 && cell.Y >= 0 && cell.Y < 512 && Map.Has_Cell(cell)) {
                int dx = cell.X - Position.X;
                int dy = cell.Y - Position.Y;
                if (dy * dy + dx * dx <= radiusSquared) {
                    CellClass *mapCell = &Map[cell];
                    mapCell->unknown_140 &= 0xfff7ffffU;
                }
            }
        }
    }
}


// Emitted by EMPulseClass_Construct_004b4c00.cpp, which defines the lifetime family in one translation unit.


// HRESULT EMPulseClass::GetClassID(GUID *clsid) (0x004B5340, slot 3)

HRESULT __stdcall EMPulseClass::GetClassID(GUID *clsid)
{
    if (!clsid) {
        return E_POINTER;
    }
    *clsid = CLSID_EMPulseClass;
    return S_OK;
}


// Emitted by EMPulseClass_Construct_004b4c00.cpp, which defines the lifetime family in one translation unit.


// Emitted by EMPulseClass_Construct_004b4c00.cpp, which defines the lifetime family in one translation unit.

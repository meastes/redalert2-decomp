// TechnoTypeClass *HouseClass::unknown_func_4e74c0(int kind, bool naval) (0x004E74C0)
// The type kept per object kind at +0x553C..+0x5548 (an index into the
// type list of that kind; -1 for none).
#include "shared/techno.hpp"

class AircraftTypeClass;
class UnitTypeClass;
class InfantryTypeClass;
class BuildingTypeClass;
extern DynamicVectorClass<AircraftTypeClass *> unknown_AircraftTypeClass_list_00a3d278;   // 0x00A3D278
extern DynamicVectorClass<UnitTypeClass *> unknown_UnitTypeClass_list_00a35d48;           // 0x00A35D48
extern DynamicVectorClass<InfantryTypeClass *> unknown_InfantryTypeClass_list_00a40350;   // 0x00A40350
extern DynamicVectorClass<BuildingTypeClass *> unknown_BuildingTypeClass_list_00a35cd8;   // 0x00A35CD8

TechnoTypeClass *HouseClass::unknown_func_4e74c0(int kind, bool naval)
{
    switch (kind) {
    case 2:
    case 3:
        if (unknown_5548 != -1) {
            return (TechnoTypeClass *)unknown_AircraftTypeClass_list_00a3d278[unknown_5548];
        }
        break;
    case 1:
    case 40:
        if (unknown_5540 != -1) {
            return (TechnoTypeClass *)unknown_UnitTypeClass_list_00a35d48[unknown_5540];
        }
        break;
    case 15:
    case 16:
        if (unknown_5544 != -1) {
            return (TechnoTypeClass *)unknown_InfantryTypeClass_list_00a40350[unknown_5544];
        }
        break;
    case 6:
    case 7:
        if (unknown_553c != -1) {
            return (TechnoTypeClass *)unknown_BuildingTypeClass_list_00a35cd8[unknown_553c];
        }
        break;
    }
    return 0;
}

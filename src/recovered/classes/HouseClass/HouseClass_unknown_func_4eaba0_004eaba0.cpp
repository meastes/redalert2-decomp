// void HouseClass::unknown_func_4eaba0(TechnoClass *techno) (0x004EABA0)
// Lowers the counter of 0x004EAB10 for the kind a building's type names
// at +0xC44.
#include "shared/techno.hpp"
#include "shared/house_views.hpp"

// The counter per object kind at +0x52B8..+0x52C8 (0 for other kinds;
// 0x004EAB10). Its callers expand it inline; the out-of-line original copy
// is unreferenced.
inline int *HouseClass::unknown_func_4eab10(int kind, bool naval)
{
    switch (kind) {
    case 1:
    case 40:
        if (naval) {
            return &unknown_52c8;
        }
        return &unknown_52c0;
    case 2:
    case 3:
        return &unknown_52b8;
    case 15:
    case 16:
        return &unknown_52bc;
    case 6:
    case 7:
        return &unknown_52c4;
    }
    return 0;
}

void HouseClass::unknown_func_4eaba0(TechnoClass *techno)
{
    if (techno->Kind_Of() == 6) {
        TechnoTypeClass *type = techno->unknown_slot32();
        int *value = unknown_func_4eab10(((UnknownBuildingTypeView *)((UnknownBuildingView *)techno)->Type)->unknown_c44,
                                         type != 0 && type->Naval);
        if (value != 0) {
            (*value)--;
        }
    }
}

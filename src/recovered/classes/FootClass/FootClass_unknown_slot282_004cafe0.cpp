// bool FootClass::unknown_slot282() (0x004CAFE0)
#include "shared/foot.hpp"
// @ref ?Unknown_006BA990@TeamClass@@QAE_NXZ=006ba990
// @ref ?Unknown_0055A7F0@UnknownMap8324E0@@QAE_NABUCoordStruct@@@Z=0055a7f0
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0

bool FootClass::unknown_slot282()
{
    if (!unknown_32d) {
        return false;
    }
    if (Team != 0 && !Team->Unknown_006BA990()) {
        return false;
    }
    if (unknown_slot32()->IsTrain && unknown_494 != 0) {
        if (unknown_map_8324e0.Unknown_0055A7F0(unknown_494->Center_Coord())) {
            return false;
        }
    }
    return true;
}

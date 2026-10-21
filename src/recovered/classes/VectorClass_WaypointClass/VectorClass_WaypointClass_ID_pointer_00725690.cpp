// VectorClass<WaypointClass>::ID_pointer (0x00725690; VectorClass<WaypointClass> vtable 0x007aefac slot 5).
// Layout and behaviour: shared/vector_class.hpp.
// WaypointClass is a size-only stand-in (12 bytes, from the ID(T const *) divisor);
// its real fields are not recovered.
#define VECTOR_IMPLEMENT_VECTOR_ID_POINTER
#include "shared/vector_class.hpp"

struct WaypointClass {
    int unknown[3];
};

template class VectorClass<WaypointClass>;

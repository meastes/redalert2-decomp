// VectorClass<WaypointClass>::Fetch (0x00725340; VectorClass<WaypointClass> vtable 0x007aefac slot 6).
// Layout and behaviour: shared/vector_class.hpp.
// WaypointClass is a size-only stand-in (12 bytes, from the ID(T const *) divisor);
// its real fields are not recovered.
#define VECTOR_IMPLEMENT_VECTOR_FETCH
#include "shared/vector_class.hpp"

struct WaypointClass {
    int unknown[3];
};

template class VectorClass<WaypointClass>;

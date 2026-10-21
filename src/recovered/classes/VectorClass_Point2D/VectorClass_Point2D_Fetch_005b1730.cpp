// VectorClass<Point2D>::Fetch (0x005B1730; VectorClass<Point2D> vtable 0x007a6fc8 slot 6).
// Layout and behaviour: shared/vector_class.hpp.
// Point2D is a size-only stand-in (8 bytes, from the ID(T const *) divisor);
// its real fields are not recovered.
#define VECTOR_IMPLEMENT_VECTOR_FETCH
#include "shared/vector_class.hpp"

struct Point2D {
    int unknown[2];
};

template class VectorClass<Point2D>;

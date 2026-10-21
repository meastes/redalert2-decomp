// DynamicVectorClass<Point2D>::ID_pointer (0x005B1710; DynamicVectorClass<Point2D> vtable 0x007a6fa8 slot 5).
// Layout and behaviour: shared/vector_class.hpp.
// Point2D is a size-only stand-in (8 bytes, from the ID(T const *) divisor);
// its real fields are not recovered.
#define VECTOR_IMPLEMENT_DYNAMIC_ID_POINTER
#include "shared/vector_class.hpp"

struct Point2D {
    int unknown[2];
};

template class DynamicVectorClass<Point2D>;

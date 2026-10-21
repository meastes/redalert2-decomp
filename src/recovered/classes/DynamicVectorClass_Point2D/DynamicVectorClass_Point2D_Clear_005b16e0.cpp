// DynamicVectorClass<Point2D>::Clear (0x005B16E0; DynamicVectorClass<Point2D> vtable 0x007a6fa8 slot 3).
// Layout and behaviour: shared/vector_class.hpp.
// The element type is left incomplete: Clear does not depend on it.
#define VECTOR_IMPLEMENT_DYNAMIC_CLEAR
#include "shared/vector_class.hpp"

struct Point2D;

template class DynamicVectorClass<Point2D>;

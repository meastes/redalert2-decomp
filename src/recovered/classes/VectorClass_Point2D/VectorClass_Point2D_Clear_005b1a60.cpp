// VectorClass<Point2D>::Clear (0x005B1A60; VectorClass<Point2D> vtable 0x007a6fc8 slot 3).
// Layout and behaviour: shared/vector_class.hpp.
// The element type is left incomplete: Clear does not depend on it.
#define VECTOR_IMPLEMENT_VECTOR_CLEAR
#include "shared/vector_class.hpp"

struct Point2D;

template class VectorClass<Point2D>;

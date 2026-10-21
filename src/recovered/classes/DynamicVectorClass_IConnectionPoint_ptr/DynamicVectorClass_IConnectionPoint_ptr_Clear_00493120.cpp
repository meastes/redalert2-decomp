// DynamicVectorClass<IConnectionPoint *>::Clear (0x00493120; DynamicVectorClass<IConnectionPoint *> vtable 0x0079e6a0 slot 3).
// Layout and behaviour: shared/vector_class.hpp.
#define VECTOR_IMPLEMENT_DYNAMIC_CLEAR
#include "shared/vector_class.hpp"

class IConnectionPoint;

template class DynamicVectorClass<IConnectionPoint *>;

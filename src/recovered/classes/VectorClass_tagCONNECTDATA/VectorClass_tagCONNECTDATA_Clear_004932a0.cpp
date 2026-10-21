// VectorClass<tagCONNECTDATA>::Clear (0x004932A0; VectorClass<tagCONNECTDATA> vtable 0x0079e5dc slot 3).
// Layout and behaviour: shared/vector_class.hpp.
// The element type is left incomplete: Clear does not depend on it.
#define VECTOR_IMPLEMENT_VECTOR_CLEAR
#include "shared/vector_class.hpp"

struct tagCONNECTDATA;

template class VectorClass<tagCONNECTDATA>;

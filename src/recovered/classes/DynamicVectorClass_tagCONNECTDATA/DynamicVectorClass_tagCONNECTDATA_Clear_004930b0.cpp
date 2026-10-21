// DynamicVectorClass<tagCONNECTDATA>::Clear (0x004930B0; DynamicVectorClass<tagCONNECTDATA> vtable 0x0079e61c slot 3).
// Layout and behaviour: shared/vector_class.hpp.
// The element type is left incomplete: Clear does not depend on it.
#define VECTOR_IMPLEMENT_DYNAMIC_CLEAR
#include "shared/vector_class.hpp"

struct tagCONNECTDATA;

template class DynamicVectorClass<tagCONNECTDATA>;

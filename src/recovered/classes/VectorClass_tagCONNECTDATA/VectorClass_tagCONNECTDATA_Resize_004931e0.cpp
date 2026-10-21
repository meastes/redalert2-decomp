// VectorClass<tagCONNECTDATA>::Resize (0x004931E0; VectorClass<tagCONNECTDATA> vtable 0x0079e5dc slot 2).
// Layout and behaviour: shared/vector_class.hpp.
// tagCONNECTDATA is a size-only stand-in (8 bytes, from the ID(T const *) divisor);
// its real fields are not recovered.
#define VECTOR_IMPLEMENT_VECTOR_RESIZE
#include "shared/vector_class.hpp"

struct tagCONNECTDATA {
    int unknown[2];
};

template class VectorClass<tagCONNECTDATA>;

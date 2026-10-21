// DynamicVectorClass<tagCONNECTDATA>::ID_pointer (0x004930E0; DynamicVectorClass<tagCONNECTDATA> vtable 0x0079e61c slot 5).
// Layout and behaviour: shared/vector_class.hpp.
// tagCONNECTDATA is a size-only stand-in (8 bytes, from the ID(T const *) divisor);
// its real fields are not recovered.
#define VECTOR_IMPLEMENT_DYNAMIC_ID_POINTER
#include "shared/vector_class.hpp"

struct tagCONNECTDATA {
    int unknown[2];
};

template class DynamicVectorClass<tagCONNECTDATA>;

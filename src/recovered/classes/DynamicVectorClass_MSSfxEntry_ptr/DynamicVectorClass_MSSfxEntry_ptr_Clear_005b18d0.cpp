// DynamicVectorClass<MSSfxEntry *>::Clear (0x005B18D0; DynamicVectorClass<MSSfxEntry *> vtable 0x007a6ea8 slot 3).
// Layout and behaviour: shared/vector_class.hpp.
#define VECTOR_IMPLEMENT_DYNAMIC_CLEAR
#include "shared/vector_class.hpp"

class MSSfxEntry;

template class DynamicVectorClass<MSSfxEntry *>;

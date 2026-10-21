// DynamicVectorClass<HashObject<RadarTrackingStruct, TechnoClass *>>::ID_pointer (0x00634BF0; DynamicVectorClass<HashObject<RadarTrackingStruct, TechnoClass *>> vtable 0x007a8804 slot 5).
// Layout and behaviour: shared/vector_class.hpp.
// HashObject<RadarTrackingStruct, TechnoClass *> is a size-only stand-in (16 bytes, from the ID(T const *) divisor);
// its real fields are not recovered.
#define VECTOR_IMPLEMENT_DYNAMIC_ID_POINTER
#include "shared/vector_class.hpp"

class RadarTrackingStruct;

class TechnoClass;

template <class A0, class A1>
struct HashObject {
    int unknown[4];
};

template class DynamicVectorClass<HashObject<RadarTrackingStruct, TechnoClass *> >;

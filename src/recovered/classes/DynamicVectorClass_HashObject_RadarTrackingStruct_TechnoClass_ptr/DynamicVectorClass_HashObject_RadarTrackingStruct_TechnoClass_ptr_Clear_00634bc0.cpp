// DynamicVectorClass<HashObject<RadarTrackingStruct, TechnoClass *>>::Clear (0x00634BC0; DynamicVectorClass<HashObject<RadarTrackingStruct, TechnoClass *>> vtable 0x007a8804 slot 3).
// Layout and behaviour: shared/vector_class.hpp.
// The element type is left incomplete: Clear does not depend on it.
#define VECTOR_IMPLEMENT_DYNAMIC_CLEAR
#include "shared/vector_class.hpp"

class RadarTrackingStruct;

class TechnoClass;

template <class A0, class A1>
struct HashObject;

template class DynamicVectorClass<HashObject<RadarTrackingStruct, TechnoClass *> >;

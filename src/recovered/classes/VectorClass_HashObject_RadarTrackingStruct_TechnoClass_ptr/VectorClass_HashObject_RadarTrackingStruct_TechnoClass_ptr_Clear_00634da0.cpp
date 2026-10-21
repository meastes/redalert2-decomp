// VectorClass<HashObject<RadarTrackingStruct, TechnoClass *>>::Clear (0x00634DA0; VectorClass<HashObject<RadarTrackingStruct, TechnoClass *>> vtable 0x007a8824 slot 3).
// Layout and behaviour: shared/vector_class.hpp.
// The element type is left incomplete: Clear does not depend on it.
#define VECTOR_IMPLEMENT_VECTOR_CLEAR
#include "shared/vector_class.hpp"

class RadarTrackingStruct;

class TechnoClass;

template <class A0, class A1>
struct HashObject;

template class VectorClass<HashObject<RadarTrackingStruct, TechnoClass *> >;

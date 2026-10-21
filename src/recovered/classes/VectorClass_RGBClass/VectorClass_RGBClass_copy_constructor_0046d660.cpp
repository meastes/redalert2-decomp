// VectorClass<RGBClass>::VectorClass(VectorClass const &) (0x0046D660; CCINI
// unit, vtable 0x0079DA54).
// Layout and behaviour: shared/vector_class.hpp, shared/rgb_class.hpp.
// @ref ??4?$VectorClass@VRGBClass@@@@QAEAAV0@ABV0@@Z=0046dd20
// @ref ??8?$VectorClass@VRGBClass@@@@UBE_NABV0@@Z=0046d720
// @ref ??_7?$VectorClass@VRGBClass@@@@6B@=0079da54
// @ref ??_E?$VectorClass@VRGBClass@@@@UAEPAXI@Z=0046db10
// @ref ??_G?$VectorClass@VRGBClass@@@@UAEPAXI@Z=0046db10
// @ref ?Clear@?$VectorClass@VRGBClass@@@@UAEXXZ=0046d880
// @ref ?Fetch@?$VectorClass@VRGBClass@@@@UBE?AVRGBClass@@H@Z=0046cda0
// @ref ?ID@?$VectorClass@VRGBClass@@@@UAEHABVRGBClass@@@Z=0046d8b0
// @ref ?ID@?$VectorClass@VRGBClass@@@@UAEHPBVRGBClass@@@Z=0046d900
// @ref ?Resize@?$VectorClass@VRGBClass@@@@UAE_NHPBVRGBClass@@@Z=0046d780
#define VECTOR_IMPLEMENT_VECTOR_COPY_CONSTRUCTOR
#define VECTOR_IMPLEMENT_VECTOR_ASSIGN
#include "shared/vector_class.hpp"
#include "shared/rgb_class.hpp"

template class VectorClass<RGBClass>;

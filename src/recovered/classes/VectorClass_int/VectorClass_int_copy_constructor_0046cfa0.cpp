// VectorClass<int>::VectorClass(VectorClass<int> const &) (0x0046CFA0; CCINI
// unit, vtable 0x0079D9D4).
// Layout and behaviour: shared/vector_class.hpp.
// @ref ??4?$VectorClass@H@@QAEAAV0@ABV0@@Z=0046db60
// @ref ??8?$VectorClass@H@@UBE_NABV0@@Z=0046d070
// @ref ??_7?$VectorClass@H@@6B@=0079d9d4
// @ref ??_E?$VectorClass@H@@UAEPAXI@Z=0046da70
// @ref ??_G?$VectorClass@H@@UAEPAXI@Z=0046da70
// @ref ?Clear@?$VectorClass@H@@UAEXXZ=0046d160
// @ref ?Fetch@?$VectorClass@H@@UBEHH@Z=0046ccd0
// @ref ?ID@?$VectorClass@H@@UAEHABH@Z=0046d190
// @ref ?ID@?$VectorClass@H@@UAEHPBH@Z=0046d1d0
// @ref ?Resize@?$VectorClass@H@@UAE_NHPBH@Z=0046d0b0
#define VECTOR_IMPLEMENT_VECTOR_COPY_CONSTRUCTOR
#define VECTOR_IMPLEMENT_VECTOR_ASSIGN
#include "shared/vector_class.hpp"

template class VectorClass<int>;

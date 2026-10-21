// TypeList<ParticleSystemTypeClass *> scalar deleting destructor (0x006DF840; vtable 0x007AD144 slot 0).
// Layout and behaviour: shared/type_list.hpp. ~TypeList is implicit; the
// expanded ~VectorClass stores the VectorClass vtable 0x0079D0AC. The
// constructor below only makes the unit emit the vtable and with it this
// destructor; it is the copy at 0x006DF7C0.
// @ref ??0?$TypeList@PAVParticleSystemTypeClass@@@@QAE@XZ=006df7c0
// @ref ??2@YAPAXI@Z=00782017
// @ref ??3@YAXPAX@Z=00781d3b
// @ref ??8?$VectorClass@PAVParticleSystemTypeClass@@@@UBE_NABV0@@Z=00453ed0
// @ref ??_7?$TypeList@PAVParticleSystemTypeClass@@@@6B@=007ad144
// @ref ??_7?$VectorClass@PAVParticleSystemTypeClass@@@@6B@=0079d0ac
// @ref ??_E?$TypeList@PAVParticleSystemTypeClass@@@@UAEPAXI@Z=006df840
// @ref ??_E?$VectorClass@PAVParticleSystemTypeClass@@@@UAEPAXI@Z=00454710
// @ref ??_G?$TypeList@PAVParticleSystemTypeClass@@@@UAEPAXI@Z=006df840
// @ref ??_G?$VectorClass@PAVParticleSystemTypeClass@@@@UAEPAXI@Z=00454710
// @ref ?Clear@?$DynamicVectorClass@PAVParticleSystemTypeClass@@@@UAEXXZ=00453cc0
// @ref ?Clear@?$VectorClass@PAVParticleSystemTypeClass@@@@UAEXXZ=00453fc0
// @ref ?Fetch@?$VectorClass@PAVParticleSystemTypeClass@@@@UBEPAVParticleSystemTypeClass@@H@Z=00453d10
// @ref ?ID@?$DynamicVectorClass@PAVParticleSystemTypeClass@@@@UAEHABQAVParticleSystemTypeClass@@@Z=00454100
// @ref ?ID@?$DynamicVectorClass@PAVParticleSystemTypeClass@@@@UAEHPBQAVParticleSystemTypeClass@@@Z=00453cf0
// @ref ?ID@?$VectorClass@PAVParticleSystemTypeClass@@@@UAEHABQAVParticleSystemTypeClass@@@Z=00453ff0
// @ref ?ID@?$VectorClass@PAVParticleSystemTypeClass@@@@UAEHPBQAVParticleSystemTypeClass@@@Z=00454030
// @ref ?Resize@?$DynamicVectorClass@PAVParticleSystemTypeClass@@@@UAE_NHPBQAVParticleSystemTypeClass@@@Z=00454050
// @ref ?Resize@?$VectorClass@PAVParticleSystemTypeClass@@@@UAE_NHPBQAVParticleSystemTypeClass@@@Z=00453f10
#define VECTOR_IMPLEMENT_DYNAMIC_CONSTRUCTOR
#include "shared/type_list.hpp"

class ParticleSystemTypeClass;

// An empty list growing by 10.
template <>
TypeList<ParticleSystemTypeClass *>::TypeList()
{
}

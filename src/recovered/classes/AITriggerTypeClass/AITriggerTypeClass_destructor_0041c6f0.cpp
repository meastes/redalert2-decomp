// ??1AITriggerTypeClass@@UAE@XZ (0x0041C6F0)
// Unlists the type.
#include "shared/ai_trigger_type.hpp"
// @ref ??1AbstractTypeClass@@UAE@XZ=00410740
// @ref ?unknown_AITriggerTypeClass_list_00a3d260@@3V?$DynamicVectorClass@PAVAITriggerTypeClass@@@@A=00a3d260

AITriggerTypeClass::~AITriggerTypeClass()
{
    unknown_AITriggerTypeClass_list_00a3d260.Delete(this);
}

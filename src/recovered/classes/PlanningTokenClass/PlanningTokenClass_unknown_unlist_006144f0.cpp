// void PlanningTokenClass::Unknown_006144F0() -- 0x006144F0
// Purpose: removes this token from the static list
// PlanningTokenClass::unknown_list_00a76738 (0x00A76738), unless the flag
// at 0x00A767A5 is set (DynamicVectorClass::Delete expanded).
// Assumptions: no direct callers (expanded where used); the flag's meaning
// (the planning lists are being torn down) and the names are hypotheses.
// The list is defined with the unit's header statics.
#define VECTOR_IMPLEMENT_ALL
#include "shared/vector_class.hpp"
// @ref ?unknown_list_00a76738@PlanningTokenClass@@2V?$DynamicVectorClass@PAVPlanningTokenClass@@@@A=00a76738
// @ref ?unknown_flag_a767a5@@3_NA=00a767a5

extern bool unknown_flag_a767a5;

class PlanningTokenClass {
public:
    void Unknown_006144F0();

    static DynamicVectorClass<PlanningTokenClass *> unknown_list_00a76738;   // 0x00A76738
};

void PlanningTokenClass::Unknown_006144F0()
{
    PlanningTokenClass *token = this;
    if (!unknown_flag_a767a5) {
        unknown_list_00a76738.Delete(token);
    }
}

// void __fastcall PlanningNodeClass_unknown_queue(PlanningNodeClass *node) -- 0x00614650
// Purpose: marks a node (+0x1C) and appends it once to the static list
// PlanningNodeClass::unknown_list_00a76758 (0x00A76758); nothing for no
// node or one already marked. (The same steps end 0x00611E20.)
// Assumptions: the flag's meaning (queued for processing) and the names are
// hypotheses; the list is defined with the unit's header statics.
#define VECTOR_IMPLEMENT_ALL
#include "shared/vector_class.hpp"
// @ref ?unknown_list_00a76758@PlanningNodeClass@@2V?$DynamicVectorClass@PAVPlanningNodeClass@@@@A=00a76758

class PlanningNodeClass {
public:
    static DynamicVectorClass<PlanningNodeClass *> unknown_list_00a76758;   // 0x00A76758

    char unknown_00[0x1C];
    bool IsQueued;                  // +0x1C
};

void __fastcall PlanningNodeClass_unknown_queue(PlanningNodeClass *node)
{
    if (node != 0 && !node->IsQueued) {
        node->IsQueued = true;
        PlanningNodeClass::unknown_list_00a76758.Add(node);
    }
}

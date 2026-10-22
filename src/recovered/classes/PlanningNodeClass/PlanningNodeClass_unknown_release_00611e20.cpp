// void PlanningNodeClass::Unknown_00611E20(UnknownPlanningEntry_611e20 *entry) -- 0x00611E20
// Purpose: releases an entry: clears its use flag (+0x0C; the last release
// resets the current index +0xB0 to -1), and when it refers to a block
// (+0x08 into the block list at +0x20) clears that block's +0x74 and the
// node's +0xB4, dropping the block's reference count (+0x70); the last
// reference queues the node (the inline form of 0x00614650). The entry's
// block index ends at -1.
// Assumptions: the node layout follows 0x00611EE0 (entries at +0x00,
// blocks at +0x20, use count +0xA8); entry, block and field names are
// hypotheses.
#define VECTOR_IMPLEMENT_ALL
#include "shared/vector_class.hpp"
// @ref ?unknown_list_00a76758@PlanningNodeClass@@2V?$DynamicVectorClass@PAVPlanningNodeClass@@@@A=00a76758

struct UnknownPlanningEntry_611e20 {
    int unknown_00;
    int unknown_04;
    int Index;                  // +0x08 block index, -1 for none
    bool IsUsed;                // +0x0C
};
struct UnknownPlanningBlock_611e20 {
    char unknown_00[0x70];
    int References;             // +0x70
    int unknown_74;             // +0x74
};

class PlanningNodeClass {
public:
    void Unknown_00611E20(UnknownPlanningEntry_611e20 *entry);

    static DynamicVectorClass<PlanningNodeClass *> unknown_list_00a76758;   // 0x00A76758

    DynamicVectorClass<UnknownPlanningEntry_611e20 *> Entries;      // +0x00
    int unknown_18;
    bool IsQueued;              // +0x1C
    DynamicVectorClass<UnknownPlanningBlock_611e20 *> Blocks;       // +0x20
    char unknown_38[0xA8 - 0x38];
    int UseCount;               // +0xA8
    int unknown_ac;
    int Current;                // +0xB0
    int unknown_b4;             // +0xB4
};

// 0x00614650, expanded here.
static inline void Queue(PlanningNodeClass *node)
{
    if (node != 0 && !node->IsQueued) {
        node->IsQueued = true;
        PlanningNodeClass::unknown_list_00a76758.Add(node);
    }
}

void PlanningNodeClass::Unknown_00611E20(UnknownPlanningEntry_611e20 *entry)
{
    if (entry->IsUsed) {
        entry->IsUsed = false;
        if (--UseCount == 0) {
            Current = -1;
        }
    }
    if (entry->Index != -1) {
        UnknownPlanningBlock_611e20 *block = Blocks[entry->Index];
        block->unknown_74 = -1;
        unknown_b4 = -1;
        if (--block->References == 0) {
            Queue(this);
        }
    }
    entry->Index = -1;
}

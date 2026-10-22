// void UnknownTokenList_00611730::unknown_reset_all() -- 0x00611730
// Purpose: runs 0x00611EE0, then 0x00611BD0 for every element of its own
// list (it is a vector: elements at +0x04, count at +0x10), then
// 0x00611770, and clears the flag at +0x1C.
// Assumptions: the class (a DynamicVectorClass-derived container in the
// Planning code area) and the three helpers are unidentified.
// @ref ?unknown_611ee0@UnknownTokenList_00611730@@QAEXXZ=00611ee0
// @ref ?unknown_611bd0@UnknownTokenList_00611730@@QAEXPAX@Z=00611bd0
// @ref ?unknown_611770@UnknownTokenList_00611730@@QAEXXZ=00611770

struct UnknownTokenList_00611730 {
    void *vtable_00;
    void **Vector;                          // +0x04
    int VectorMax;                          // +0x08
    bool IsValid;                           // +0x0C
    bool IsAllocated;                       // +0x0D
    int ActiveCount;                        // +0x10
    int GrowthStep;                         // +0x14
    int unknown_18;
    bool unknown_1c;                        // +0x1C

    void unknown_reset_all();
    void unknown_611ee0();                  // 0x00611EE0
    void unknown_611bd0(void *item);        // 0x00611BD0
    void unknown_611770();                  // 0x00611770
};

void UnknownTokenList_00611730::unknown_reset_all()
{
    unknown_611ee0();
    int count = ActiveCount;
    for (int index = 0; index < count; index++) {
        unknown_611bd0(Vector[index]);
    }
    unknown_611770();
    unknown_1c = false;
}

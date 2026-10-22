// void ToolTipManager::Unknown_006EBEC0() -- 0x006EBEC0
// Purpose: while a tip is active, passes its record to slot 2 (which
// clears it).
// Assumptions: ToolTipManager (RTTI vtable 0x007AD934, six slots) is
// declared only as far as used here: +0x04 the active tip (non-zero while
// a tip shows), +0x18 the shown tip's record (four words, then its text at
// +0x28, 256 characters; the slot 4 debug print 0x006EBE90 reads the text
// at record +0x10). Slot and field names are hypotheses.

struct UnknownToolTipRecord_6ebe60 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
    int unknown_0c;
    unsigned short Text[256];       // +0x10
};

class ToolTipManager {
public:
    virtual ~ToolTipManager();                                          // slot 0 (0x006EBEF0)
    virtual bool unknown_slot1(int arg);                                // 0x006EBD80
    virtual void unknown_slot2(UnknownToolTipRecord_6ebe60 *record);    // 0x006EBD90
    virtual void unknown_slot3(bool update);                            // 0x006EBE60
    virtual void unknown_slot4(UnknownToolTipRecord_6ebe60 *record);    // 0x006EBE90
    virtual int unknown_slot5(int arg);                                 // 0x006EBEB0

    bool Unknown_006EBDB0();
    void Unknown_006EBEC0();

    void *unknown_04;                           // +0x04
    char unknown_08[0x18 - 0x08];
    UnknownToolTipRecord_6ebe60 Record;         // +0x18
};

void ToolTipManager::Unknown_006EBEC0()
{
    if (unknown_04 != 0) {
        unknown_slot2(&Record);
    }
}

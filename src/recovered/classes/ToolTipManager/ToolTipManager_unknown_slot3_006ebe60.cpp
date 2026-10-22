// void ToolTipManager::unknown_slot3(bool update) -- 0x006EBE60 (slot 3)
// Purpose: when update is true first refreshes the tip (0x006EBDB0); then,
// while a tip is active, passes its record to slot 4.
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

    bool Unknown_006EBDB0();                    // 0x006EBDB0
// @ref ?Unknown_006EBDB0@ToolTipManager@@QAE_NXZ=006ebdb0
    void Unknown_006EBEC0();

    void *unknown_04;                           // +0x04
    char unknown_08[0x18 - 0x08];
    UnknownToolTipRecord_6ebe60 Record;         // +0x18
};

void ToolTipManager::unknown_slot3(bool update)
{
    if (update == true) {
        Unknown_006EBDB0();
    }
    if (unknown_04 != 0) {
        unknown_slot4(&Record);
    }
}

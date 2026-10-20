#pragma once

// Observed base gadget and message-node layouts; original C++ names remain unknown.
// Only admission/focus bodies are currently recovered in this shared model.
// Initialization declarations record independently observed ABI/connections; their
// bodies remain unrecovered. This header does not claim complete class recovery.
// The message initializer directly calls 0x004cefe0 with this same base receiver.
// Explicit dispatch words retain the original tables; no C++ virtual methods added.
class GadgetState_004cefe0 {
protected:
    unsigned char* dispatch_table;
    void* next;
    void* previous;
    int x;
    int y;
    int width;
    int height;
    unsigned char dirty;
    unsigned char sticky;
    unsigned char unknown_0x1e;
    unsigned char unknown_0x1f;
    unsigned int gadget_flags;
public:
    GadgetState_004cefe0* InitializeGadgetState_004cefe0(
        int initial_x, int initial_y, int initial_width, int initial_height,
        unsigned int flags, unsigned char sticky_byte);
    int AdmitDirtyOrForcedDraw_004cf240(unsigned int force);
};
typedef char GadgetState_004cefe0_size_check[(sizeof(GadgetState_004cefe0) == 0x24) ? 1 : -1];

class MessageNode_006f15c0 : private GadgetState_004cefe0 {
    unsigned int expires;
    unsigned int identifier;
    unsigned int flags;
    int slot;
    int color;
    int maximum_width;
    unsigned int scroll;
    unsigned char field_0x40;
    unsigned char field_0x41;
    unsigned char unknown_0x42[2];
    unsigned int reveal_count;
    unsigned int last_tick;
public:
    MessageNode_006f15c0* InitializeMessageNode_006f15c0(
        int initial_slot, int x, int y, int color_selector, unsigned int style_flags);
    bool IsFocusedMessageNode_004cf630() const;
};
typedef char MessageNode_006f15c0_size_check[(sizeof(MessageNode_006f15c0) == 0x4c) ? 1 : -1];

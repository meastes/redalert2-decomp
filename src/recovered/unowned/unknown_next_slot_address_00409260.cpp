// void *__fastcall unknown_next_slot_address(UnknownDoubleBuffer_00409260 const *) -- 0x00409260
// Purpose: of two 0x40-byte records starting at +0x18 of the block that
// +0x00 points to, returns the one after the current index (+0x14), wrapping
// from 1 back to 0. No direct callers.
struct UnknownDoubleBuffer_00409260 {
    char *block;                    // +0x00
    int unknown_04[4];
    int current;                    // +0x14
};

void *__fastcall unknown_next_slot_address_00409260(UnknownDoubleBuffer_00409260 const *buffer)
{
    int next = buffer->current + 1;
    if (next == 2) {
        next = 0;
    }
    return buffer->block + next * 0x40 + 0x18;
}

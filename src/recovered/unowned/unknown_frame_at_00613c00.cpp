// void *UnknownFrameList_613c00::Frame_At(int index) -- 0x00613C00
// Purpose: the element at index of the pointer list at +0x04 (elements
// +0x08, count +0x14); an index past the end wraps into the loop that
// starts at +0x94 with length +0x90 (no wrap when the loop start is
// negative: null). Null when the list is empty or the index is out of range.
// Assumptions: owner and element types are unidentified (callers
// 0x00611AD0-0x00619310); the loop reading is a hypothesis.

class UnknownFrameList_613c00 {
public:
    void *Frame_At(int index);

    int unknown_00;
    void *unknown_04;           // +0x04 list vtable
    void **Frames;              // +0x08
    int unknown_0c;
    int unknown_10;
    int Count;                  // +0x14
    char unknown_18[0x90 - 0x18];
    int LoopLength;             // +0x90
    int LoopStart;              // +0x94
};

void *UnknownFrameList_613c00::Frame_At(int index)
{
    int count = Count;
    if (count != 0) {
        if (index >= count) {
            int start = LoopStart;
            if (start <= 0 && start != 0) {
                return 0;
            }
            index = (index - start) % LoopLength + start;
        }
        if (index >= 0 && index < count) {
            return Frames[index];
        }
    }
    return 0;
}

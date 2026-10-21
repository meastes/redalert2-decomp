// WWKeyboardClass: the keyboard input queue (hypothesis; the object behind
// the pointer at 0x00832468).
//
// 0x005329F0 discards everything queued in the 256-entry ring buffer whose
// head and tail are at +0x314 and +0x318 (hence Clear).
#ifndef RA2_SHARED_KEYBOARD_HPP
#define RA2_SHARED_KEYBOARD_HPP

class WWKeyboardClass {
public:
    void Clear();                       // 0x005329F0
};

extern WWKeyboardClass *WWKeyboard;    // 0x00832468

#endif

// WWKeyboardClass: the keyboard and mouse-button input queue (Westwood's
// keyboard.cpp; the object behind the pointer at 0x00832468).
//
// Name and method vocabulary from Westwood's published WWKeyboardClass
// (Check, Get, Put, Put_Key_Message, Put_Mouse_Message, To_ASCII, Down,
// Clear, Message_Handler, Buff_Get, Fetch/Peek/Put_Element, Is_Buffer_Full/
// Empty, Fill_Buffer_From_System); verified against behaviour only.
//
// Layout from the constructor 0x00532130: a 256-entry ring of 16-bit key
// codes (Buffer, Head, Tail; indices wrap with signed % 256). A mouse-button
// key (low byte VK_LBUTTON/VK_RBUTTON/VK_MBUTTON) is followed in the ring by
// its x and y; key 0x0A by a character. RA2 adds the fields at +0x08..+0x10
// to the earlier Westwood layout.
#ifndef RA2_SHARED_KEYBOARD_HPP
#define RA2_SHARED_KEYBOARD_HPP

typedef unsigned short KeyNumType;

class WWKeyboardClass {
public:
    WWKeyboardClass();                                  // 0x00532130

    KeyNumType Check();                                 // 0x005322D0 next key without removing it (0: none)
    KeyNumType Get();                                   // 0x00532320 waits for and removes the next key
    bool Put(KeyNumType key);                           // 0x00532490
    void Clear();                                       // 0x005329F0

    int MouseQX;                    // +0x000 position queued with the last mouse key
    int MouseQY;                    // +0x004
    unsigned short unknown_08;      // +0x008 character queued after a 0x0A key
    int unknown_0C;                 // +0x00C copy of MouseQX
    int unknown_10;                 // +0x010 copy of MouseQY
    unsigned char KeyState[256];    // +0x014 key state array passed to ToAscii

private:
    KeyNumType Buff_Get();                              // 0x00532160
    static int __fastcall Is_Mouse_Key(KeyNumType key); // 0x00532290
    static int __fastcall Is_Char_Key(char key);        // 0x005322C0 (name hypothesis)
    KeyNumType Fetch_Element();                         // 0x005328E0
    KeyNumType Peek_Element();                          // 0x00532920
    bool Put_Element(KeyNumType key);                   // 0x00532940
    bool Is_Buffer_Full();                              // 0x00532980
    bool Is_Buffer_Empty();                             // 0x005329A0
    void Fill_Buffer_From_System();                     // 0x005329C0

    unsigned short Buffer[256];     // +0x114
    int Head;                       // +0x314 next key to read
    int Tail;                       // +0x318 next free slot
};

extern WWKeyboardClass *WWKeyboard;    // 0x00832468

// Pumps the window messages that fill the queue (hypothesis; it reads the
// main window handle 0x00B263D8).
void Unknown_005B5EE0();               // 0x005B5EE0

#endif

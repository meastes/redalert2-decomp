// LinkClass and GadgetClass: Westwood's doubly linked gadget list (RTTI
// vtables 0x007A18B4 LinkClass, 10 slots; 0x007A182C GadgetClass, 33 slots).
//
// Only the call interface the screen layer uses is declared here; slot
// names follow the TS/RA1 GadgetClass vocabulary where the calls in
// GScreen.cpp (0x004E09D0-0x004E0C50) match it, unknown_slotNN otherwise.
// The bodies are not recovered: nothing here is defined.
#ifndef RA2_SHARED_GADGET_HPP
#define RA2_SHARED_GADGET_HPP

class LinkClass {
public:
    virtual ~LinkClass();                                   // slot 0  (+0x00)
    virtual LinkClass *Get_Next() const;                    // slot 1  (+0x04)
    virtual LinkClass *Get_Prev() const;                    // slot 2  (+0x08)
    virtual LinkClass &Add(LinkClass &object);              // slot 3  (+0x0C)
    virtual LinkClass &Add_Tail(LinkClass &object);         // slot 4  (+0x10) GScreenClass::Add_A_Button
    virtual LinkClass &Add_Head(LinkClass &object);         // slot 5  (+0x14)
    virtual LinkClass &Head_Of_List();                      // slot 6  (+0x18) GScreenClass::Is_Button_List
    virtual LinkClass &Tail_Of_List();                      // slot 7  (+0x1C)
    virtual void Zap();                                     // slot 8  (+0x20)
    virtual LinkClass *Remove();                            // slot 9  (+0x24) GScreenClass::Remove_A_Button

    LinkClass *Next;    // +0x04
    LinkClass *Prev;    // +0x08
};

class GadgetClass : public LinkClass {
public:
    virtual int Input();                                    // slot 10 (+0x28) key code of the processed input
    virtual void Draw_All(bool forced = true);              // slot 11 (+0x2C)
    virtual void unknown_slot12();                          // slot 12 (+0x30)
    virtual void unknown_slot13();                          // slot 13 (+0x34)
    virtual void unknown_slot14();                          // slot 14 (+0x38)
    virtual void unknown_slot15();                          // slot 15 (+0x3C)
    virtual void unknown_slot16();                          // slot 16 (+0x40)
    virtual void unknown_slot17();                          // slot 17 (+0x44)
    virtual void unknown_slot18();                          // slot 18 (+0x48)
    virtual void unknown_slot19();                          // slot 19 (+0x4C)
    virtual void unknown_slot20();                          // slot 20 (+0x50)
    virtual void unknown_slot21();                          // slot 21 (+0x54)
    virtual void unknown_slot22();                          // slot 22 (+0x58)
    virtual int Is_List_To_Redraw();                        // slot 23 (+0x5C) GScreenClass::Get_Input
};

#endif

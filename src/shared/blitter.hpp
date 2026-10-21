// Blitter: a pixel-run copier used by Bit_Blit (Westwood's blitter.h).
//
// Names from RTTI: Blitter (vtable 0x0079E52C: destructor and two pure
// slots), BlitPlain<T> and BlitTrans<T> for T = unsigned char / unsigned
// short (vtables 0x007AFC94 / 0x007AFC84 and 0x007AFCB4 / 0x007AFCA4).
// The objects hold only the vtable pointer. The member bodies (0x00775980-
// 0x00775B30, emitted with xsurface.cpp) are not recovered yet.
#ifndef RA2_SHARED_BLITTER_HPP
#define RA2_SHARED_BLITTER_HPP

class Surface;
class Rect;

class Blitter {
public:
    virtual ~Blitter() {}
    virtual void BlitForward(void *target, void const *source, int length) const = 0;   // slot 1
    virtual void BlitBackward(void *target, void const *source, int length) const = 0;  // slot 2
};

// Copies every pixel.
template <class T>
class BlitPlain : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length) const;
    virtual void BlitBackward(void *target, void const *source, int length) const;
};

// Copies all but colour 0 (transparent).
template <class T>
class BlitTrans : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length) const;
    virtual void BlitBackward(void *target, void const *source, int length) const;
};

// Copies sourcerect of source to destrect of dest through blitter
// (0x00434AE0). The four trailing arguments are passed as 0, 3, 1000, 0 by
// every surface copy; their meaning is not established.
bool __fastcall Bit_Blit(Surface &dest, Rect const &destrect, Surface &source, Rect const &sourcerect,
                         Blitter const &blitter, int unknown1, int unknown2, int unknown3, int unknown4);

#endif

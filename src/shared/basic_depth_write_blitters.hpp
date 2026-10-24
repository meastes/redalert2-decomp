// Non-alpha depth-test/write operations. Class names remain behavioral hypotheses.
#ifndef RA2_BASIC_DEPTH_WRITE_BLITTERS_HPP
#define RA2_BASIC_DEPTH_WRITE_BLITTERS_HPP
#include "shared/blitter.hpp"
template <class T> class BlitPlainXlatZReadWrite : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int depth, int depth_buffer, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    T const *Palette; // +0x04
};
template <class T> class BlitTransXlatZReadWrite : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int depth, int depth_buffer, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    T const *Palette; // +0x04
};
template <class T> class BlitTransZRemapXlatZReadWrite : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int depth, int depth_buffer, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    unsigned char const *const *RemapTable; // +0x04
    T const *Palette; // +0x08
};
template <class T> class BlitTransLucent50ZReadWrite : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int depth, int depth_buffer, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    T const *Palette; // +0x04
    unsigned short ChannelMask; // +0x08
};
#endif

// Palette-index translation blitters. The byte-output class names are hypotheses
// from their operations and the RTTI-named ushort families; byte vtables are not retained.
#ifndef RA2_BASIC_XLAT_BLITTERS_HPP
#define RA2_BASIC_XLAT_BLITTERS_HPP
#include "shared/blitter.hpp"
template <class T>
class BlitPlainXlat : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int, int, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    T const *Palette; // +0x04
};
template <class T>
class BlitTransXlat : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int, int, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    T const *Palette; // +0x04
};
template <class T>
class BlitTransZRemapXlat : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int, int, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    unsigned char const *const *RemapTable; // +0x04
    T const *Palette; // +0x08
};
template <class T>
class BlitTransRemapXlat : public Blitter {
public:
    virtual void BlitForward(void *target, void const *source, int length,
                             int, int, int, int, int) const;
    virtual void BlitBackward(void *target, void const *source, int length,
                              int, int, int, int) const;
    unsigned char const *RemapTable; // +0x04
    T const *Palette; // +0x08
};
#endif

// BlitTransRemapXlat<unsigned char>::BlitBackward (0x004864C0): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/basic_xlat_blitters.hpp"
template <>
void BlitTransRemapXlat<unsigned char>::BlitBackward(void *target, void const *source, int length,
                                                     int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

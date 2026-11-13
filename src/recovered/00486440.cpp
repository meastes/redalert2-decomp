// BlitTransRemapDest<unsigned char>::BlitBackward (0x00486440): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/destination_blitters.hpp"
template <>
void BlitTransRemapDest<unsigned char>::BlitBackward(void *target, void const *source, int length,
                                                     int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

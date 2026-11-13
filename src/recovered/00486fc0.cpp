// BlitTransDarken<unsigned short>::BlitBackward (0x00486FC0): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/destination_blitters.hpp"
template <>
void BlitTransDarken<unsigned short>::BlitBackward(void *target, void const *source, int length,
                                                   int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

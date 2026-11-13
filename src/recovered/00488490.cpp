// BlitTransXlatMultWriteAlpha<unsigned short>::BlitBackward (0x00488490): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/conditional_alpha_blitters.hpp"
template <>
void BlitTransXlatMultWriteAlpha<unsigned short>::BlitBackward(void *target, void const *source, int length,
                                                               int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

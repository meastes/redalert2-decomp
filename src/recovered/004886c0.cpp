// BlitTranslucentWriteAlpha<unsigned short>::BlitBackward (0x004886C0): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/translucent_write_alpha_blitter.hpp"
template <>
void BlitTranslucentWriteAlpha<unsigned short>::BlitBackward(void *target, void const *source, int length,
                                                             int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

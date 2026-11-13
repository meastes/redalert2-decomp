// BlitTransLucent75ZReadWrite<unsigned short>::BlitBackward (0x00487C20): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/basic_depth_write_blitters.hpp"
template <>
void BlitTransLucent75ZReadWrite<unsigned short>::BlitBackward(void *target, void const *source, int length,
                                                               int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

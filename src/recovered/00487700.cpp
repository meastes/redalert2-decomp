// BlitTransLucent75ZReadWarp<unsigned short>::BlitBackward (0x00487700): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/basic_depth_warp_blitters.hpp"
template <>
void BlitTransLucent75ZReadWarp<unsigned short>::BlitBackward(void *target, void const *source, int length,
                                                              int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

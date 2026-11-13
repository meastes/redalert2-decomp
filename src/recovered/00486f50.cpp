// BlitTransZRemapXlat<unsigned short>::BlitBackward (0x00486F50): the backward entry forwards through the virtual forward
// slot, with zero as the last argument.
#include "shared/basic_xlat_blitters.hpp"
template <>
void BlitTransZRemapXlat<unsigned short>::BlitBackward(void *target, void const *source, int length,
                                                       int a, void *b, void *c, int d) const
{
    BlitForward(target, source, length, a, b, c, d, 0);
}

// Buffer::Buffer(void *, long) (0x00438300)
// References caller memory (untyped pointer); with no pointer but a positive
// size, allocates and owns a block of that size instead.
#include "shared/buffer.hpp"

Buffer::Buffer(void * pointer, long size) :
    BufferPtr((char *)pointer),
    Size(size),
    IsAllocated(false)
{
    if (BufferPtr == 0 && Size > 0) {
        BufferPtr = new char[Size];
        IsAllocated = true;
    }
}

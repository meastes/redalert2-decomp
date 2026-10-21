// Buffer::Buffer(char *, long) (0x004382C0)
// References caller memory (char pointer); with no pointer but a positive
// size, allocates and owns a block of that size instead.
#include "shared/buffer.hpp"

Buffer::Buffer(char * pointer, long size) :
    BufferPtr((char *)pointer),
    Size(size),
    IsAllocated(false)
{
    if (BufferPtr == 0 && Size > 0) {
        BufferPtr = new char[Size];
        IsAllocated = true;
    }
}

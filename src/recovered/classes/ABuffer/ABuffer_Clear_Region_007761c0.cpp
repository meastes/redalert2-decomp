// Clear a by-value rectangle to FFFF in the ring at original global00839C6C.
#include "shared/blit.hpp"
// Preserve the original pair-fill tail behavior: the tail address is null
// unless a pair was written. Thus an aligned one-word span is left unchanged.
inline void Fill_Region_Words_007761C0(unsigned short *pointer, unsigned int count, unsigned short color)
{
    if (((unsigned int)pointer & 2u) && count) {
        *pointer++=color;
        --count;
    }
    unsigned int pairs=(unsigned int)((int)count>>1);
    unsigned int *tail=0;
    if(pairs) {
        unsigned int packed=((unsigned int)color<<16)+(unsigned int)color;
        unsigned int *output=(unsigned int *)pointer;
        for(unsigned int remaining=pairs;remaining;--remaining) *output++=packed;
        tail=output;
    }
    if((count&1u) && tail) *(unsigned short *)tail=color;
}


void ABuffer::Clear_Region_007761C0(Rect area)
{
    char *locked=(char *)Surface->Lock(Point2D(area.X,area.Y));
    Surface->Unlock();
    unsigned int pointer=(unsigned int)locked+(unsigned int)BufferOffset;
    if(pointer>=(unsigned int)BufferTail) pointer-=(unsigned int)BufferSize;
    if(area.Height>0) {
        int rows=area.Height;
        do {
            if(pointer+(unsigned int)area.Width*2u>=(unsigned int)BufferTail) {
                unsigned int first=((unsigned int)BufferTail-pointer)>>1;
                Fill_Region_Words_007761C0((unsigned short *)pointer,first,0xffff);
                Fill_Region_Words_007761C0((unsigned short *)BufferHead,(unsigned int)area.Width-first,0xffff);
            } else {
                Fill_Region_Words_007761C0((unsigned short *)pointer,(unsigned int)area.Width,0xffff);
            }
            pointer+=(unsigned int)Width*2u;
            if(pointer>=(unsigned int)BufferTail) pointer-=(unsigned int)BufferSize;
        } while(--rows);
    }
}

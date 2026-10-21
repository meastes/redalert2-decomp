// C runtime memory and integer helpers that VC6 expands inline at /O2.
//
// memset (rep stosd/stosb with the byte replicated) and abs (cdq/xor/sub)
// are intrinsics: no call is emitted, the declarations only have to exist.
#ifndef RA2_SHARED_CRT_MEMORY_HPP
#define RA2_SHARED_CRT_MEMORY_HPP

extern "C" void *__cdecl memset(void *destination, int value, unsigned int count);
extern "C" int __cdecl abs(int value);
#pragma intrinsic(memset, abs)

#endif

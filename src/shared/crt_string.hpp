// C runtime string functions used by recovered source.
//
// VC6 expands strcmp inline at /O2 (intrinsic), so no call is emitted for it;
// the declaration only has to exist.
#ifndef RA2_SHARED_CRT_STRING_HPP
#define RA2_SHARED_CRT_STRING_HPP

extern "C" int __cdecl strcmp(char const *left, char const *right);
extern "C" void *__cdecl memmove(void *destination, void const *source, unsigned int count);
#pragma intrinsic(strcmp)

#endif

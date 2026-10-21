// C runtime string functions used by recovered source.
//
// VC6 expands strcmp, strcpy and strcat inline at /O2 (intrinsics), so no
// call is emitted for them; the declarations only have to exist.
#ifndef RA2_SHARED_CRT_STRING_HPP
#define RA2_SHARED_CRT_STRING_HPP

extern "C" int __cdecl strcmp(char const *left, char const *right);
extern "C" char *__cdecl strcpy(char *destination, char const *source);
extern "C" char *__cdecl strcat(char *destination, char const *source);
extern "C" void *__cdecl memmove(void *destination, void const *source, unsigned int count);
#pragma intrinsic(strcmp, strcpy, strcat)

#endif

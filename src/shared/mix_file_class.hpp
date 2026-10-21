// MixFileClass<T>: mixfile archives (packed game files), through file class T.
//
// Only the parts recovered code uses are declared so far. Offset is the
// static lookup at 0x00595AA0 for MixFileClass<CCFileClass> (a __fastcall
// function: filename and realptr in registers, three more on the stack).
// Filename at +0x0C is read by CCFileClass; the fields before it are not yet
// identified (the class has no vtable).
#ifndef RA2_SHARED_MIX_FILE_CLASS_HPP
#define RA2_SHARED_MIX_FILE_CLASS_HPP

template <class T>
class MixFileClass {
public:
    // Finds filename in the registered mixfiles. On success fills the
    // optional outputs: realptr (the data when the mixfile is cached in
    // memory), mixfile (the containing archive), offset (member start in the
    // archive file) and size (member size).
    static bool __fastcall Offset(char const *filename, void **realptr = 0, MixFileClass **mixfile = 0,
                                  long *offset = 0, long *size = 0);

    int unknown_0x00;           // +0x00
    int unknown_0x04;           // +0x04
    int unknown_0x08;           // +0x08
    char const *Filename;       // +0x0C name of the archive file
};

#endif

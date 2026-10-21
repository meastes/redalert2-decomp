// CDFileClass: a BufferIOFileClass that searches a list of directories.
//
// Name from RTTI (vtable 0x0079A658, bases BufferIOFileClass < RawFileClass
// < FileClass); IsDisabled at +0x50 from the constructors; the search list
// head at 0x00850898 from Set_Name.
//
// Opening a file for reading tries the name as given, then each search
// directory in turn (the path prefix is prepended), and keeps the first name
// that exists. IsDisabled turns the search off for this object.
#ifndef RA2_SHARED_CD_FILE_CLASS_HPP
#define RA2_SHARED_CD_FILE_CLASS_HPP

#include "shared/buffer_io_file_class.hpp"

// One search directory; the list is singly linked through Next.
struct CDSearchDrive {
    CDSearchDrive *Next;        // +0x00
    char const *Path;           // +0x04 directory prefix, including the separator
};

class CDFileClass : public BufferIOFileClass {
public:
    CDFileClass(char const *filename);
    CDFileClass();
    virtual ~CDFileClass() {}
    virtual char const *Set_Name(char const *filename);
    virtual int Open(char const *filename, int rights);
    virtual int Open(int rights = FILE_RIGHTS_READ);

    bool IsDisabled;            // +0x50 do not search the directory list

    static CDSearchDrive *First;   // 0x00850898 head of the search list
};

#endif

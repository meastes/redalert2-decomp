// INIClass::Load (0x0050BBE0)
// Loads (or, with merge, merges) the INI text of a file by reading it
// through a FileStraw.
#include "shared/ini_class.hpp"

int INIClass::Load(FileClass &file, int merge)
{
    FileStraw straw(file);
    return Load(straw, merge);
}

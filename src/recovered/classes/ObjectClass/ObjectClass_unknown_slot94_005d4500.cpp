// bool ObjectClass::unknown_slot94(int arg1, int arg2) (0x005D4500)
#include "shared/object_type.hpp"

bool ObjectClass::unknown_slot94(int arg1, int arg2)
{
    return Class_Of()->unknown_slot37(arg1, arg2, 0, (int)Owning_House());
}

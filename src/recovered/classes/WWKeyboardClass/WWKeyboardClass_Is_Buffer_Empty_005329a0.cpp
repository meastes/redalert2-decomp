// bool WWKeyboardClass::Is_Buffer_Empty() (0x005329A0)
#include "shared/keyboard.hpp"

bool WWKeyboardClass::Is_Buffer_Empty()
{
    return Head == Tail ? true : false;
}

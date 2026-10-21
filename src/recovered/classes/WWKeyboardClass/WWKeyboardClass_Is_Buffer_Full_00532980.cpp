// bool WWKeyboardClass::Is_Buffer_Full() (0x00532980)
#include "shared/keyboard.hpp"

bool WWKeyboardClass::Is_Buffer_Full()
{
    return (Tail + 1) % 256 == Head ? true : false;
}

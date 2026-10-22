// TriggerTypeClass *__fastcall TriggerTypeClass::From_Name(char const *name) (0x006EE350)
#include "shared/object.hpp"

TriggerTypeClass *__fastcall TriggerTypeClass::From_Name(char const *name)
{
    if (name != 0) {
        for (int index = 0; index < unknown_TriggerTypeClass_list_00866208.Count(); index++) {
            if (!_stricmp(unknown_TriggerTypeClass_list_00866208[index]->ID, name) ||
                !_stricmp(unknown_TriggerTypeClass_list_00866208[index]->Name, name)) {
                return unknown_TriggerTypeClass_list_00866208[index];
            }
        }
    }
    return 0;
}

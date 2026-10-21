// int __fastcall BulletTypeClass::Index_Or_Make(char const *name) (0x00464D50)
// The index of the named bullet type in BulletTypes, created when missing;
// -1 for "<none>".
#include "shared/bullet_type.hpp"

int __fastcall BulletTypeClass::Index_Or_Make(char const *name)
{
    if (_stricmp(name, "<none>") == 0) {
        return -1;
    }
    for (int index = 0; index < unknown_BulletTypeClass_list_00a35cf0.Count(); index++) {
        if (_stricmp(name, unknown_BulletTypeClass_list_00a35cf0[index]->ID) == 0) {
            return index;
        }
    }
    BulletTypeClass *type = new BulletTypeClass(name);
    return unknown_BulletTypeClass_list_00a35cf0.ID(type);
}

// BulletTypeClass *__fastcall BulletTypeClass::Find_Or_Make(char const *name) (0x004650A0)
// The named bullet type, created when missing; 0 for "<none>" and "none".
#include "shared/bullet_type.hpp"

BulletTypeClass *__fastcall BulletTypeClass::Find_Or_Make(char const *name)
{
    if (!_stricmp("<none>", name) || !_stricmp("none", name)) {
        return 0;
    }
    for (int index = 0; index < unknown_BulletTypeClass_list_00a35cf0.Count(); index++) {
        if (!_stricmp(unknown_BulletTypeClass_list_00a35cf0[index]->ID, name)) {
            return unknown_BulletTypeClass_list_00a35cf0[index];
        }
    }
    return new BulletTypeClass(name);
}

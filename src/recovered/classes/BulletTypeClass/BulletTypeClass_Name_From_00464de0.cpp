// char const *__fastcall BulletTypeClass::Name_From(int index) (0x00464DE0)
#include "shared/bullet_type.hpp"

char const *__fastcall BulletTypeClass::Name_From(int index)
{
    if ((unsigned)index < (unsigned)unknown_BulletTypeClass_list_00a35cf0.Count()) {
        return unknown_BulletTypeClass_list_00a35cf0[index]->ID;
    }
    return 0;
}

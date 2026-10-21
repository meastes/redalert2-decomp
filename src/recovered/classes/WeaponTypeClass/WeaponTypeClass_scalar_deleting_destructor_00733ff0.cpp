// WeaponTypeClass scalar deleting destructor (0x00733FF0): compiler generated,
// with the destructor expanded inline. The destructor itself (0x00733120) is
// defined here: its frozen inventory bound is split at 0x00733205, so it is
// bound by reference until the bound is refined.
#include "shared/weapon_type.hpp"

WeaponTypeClass::~WeaponTypeClass()
{
    Unknown_006ECB90(this, true);
    Projectile = 0;
    Warhead = 0;
    unknown_WeaponTypeClass_list_00839b90.Delete(this);
}

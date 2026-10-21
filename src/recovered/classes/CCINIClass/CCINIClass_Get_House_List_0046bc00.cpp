// CCINIClass::Get_House_List (0x0046BC00).
// Layout and behaviour: shared/ccini_class.hpp.
// @ref ?Find_Index@HouseTypeClass@@SIHPBD@Z=004f94d0
// @ref ?Find_Index@SideClass@@SIHPBD@Z=0067af90
// @ref ?Sides@@3V?$DynamicVectorClass@PAVSideClass@@@@A=008661b0
#include "shared/abstract_type.hpp"

// House (country) types: Find_Index returns the index in HouseTypes of the
// type with this name, or -1 (0x004F94D0; -2 for one special name).
class HouseTypeClass {
public:
    static int __fastcall Find_Index(char const *name);
};

// A side: the house types (indices) that belong to it (vtable 0x007AB270,
// constructor 0x0067AE10 builds the list at +0x98). Find_Index returns the
// index in Sides whose ID equals the name ignoring case, or -1 (0x0067AF90).
class SideClass : public AbstractTypeClass {
public:
    static int __fastcall Find_Index(char const *name);

    TypeList<int> Houses;   // +0x98
};

extern DynamicVectorClass<SideClass *> Sides;   // 0x008661B0

TypeList<int> CCINIClass::Get_House_List(char const *section, char const *entry, TypeList<int> defvalue)
{
    char buffer[128];
    if (Get_String(section, entry, "", buffer, sizeof(buffer))) {
        TypeList<int> list;
        for (char *token = strtok(buffer, ","); token != 0 && *token != '\0'; token = strtok(0, ",")) {
            int index = HouseTypeClass::Find_Index(token);
            if (index != -1) {
                list.Add(index);
            } else {
                int side = SideClass::Find_Index(token);
                if (side != -1) {
                    SideClass *sideptr = Sides[side];
                    for (int house = 0; house < sideptr->Houses.Count(); house++) {
                        list.Add(sideptr->Houses[house]);
                    }
                }
            }
        }
        return list;
    }
    return defvalue;
}

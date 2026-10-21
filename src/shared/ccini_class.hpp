// CCINIClass list readers (CCINI unit, 0x0046B1B0-0x0046C87B): comma
// separated INI values parsed into a TypeList returned by value.
//
// Proposal: shared/abstract_type.hpp currently defines an empty CCINIClass;
// this header is meant to own it (abstract_type.hpp would include it).
//
// Each reader is a member (`this` is the INI, used for Get_String
// 0x0050E9A0), returns the list through a hidden pointer and takes the
// default list by value (0x1C bytes, destroyed by the callee): `ret 0x28`.
// Shape (0x0046B1B0): read the entry into a 512-byte buffer with an empty
// default; when it is present, strtok(",") the tokens into a local list
// (stopping at an empty token) and return a copy of it, otherwise return a
// copy of the default. Reader names are hypotheses.
#ifndef SHARED_CCINI_CLASS_HPP
#define SHARED_CCINI_CLASS_HPP

#ifndef VECTOR_IMPLEMENT_ALL
#define VECTOR_IMPLEMENT_ALL
#endif
#include "shared/ini_class.hpp"
#include "shared/crt_tokens.hpp"
#include "shared/type_list.hpp"
#include "shared/rgb_class.hpp"

class TechnoTypeClass;

class CCINIClass : public INIClass {
public:
    // 0x0046B1B0: integers (atoi of each token).
    TypeList<int> Get_Integer_List(char const *section, char const *entry, TypeList<int> defvalue);
    // 0x0046B460: animation names (AnimTypes first, then VoxelAnimTypes) as
    // packed object references (TargetClass, kind in the top byte); names
    // of neither kind and references of kind 0 are skipped.
    TypeList<int> Get_Anim_Target_List(char const *section, char const *entry, TypeList<int> defvalue);
    // 0x0046B930: techno types named by ID (case-insensitive scan of
    // TechnoTypes, first match; unknown names are skipped).
    TypeList<TechnoTypeClass *> Get_Techno_List(char const *section, char const *entry,
                                                TypeList<TechnoTypeClass *> defvalue);
    // 0x0046BC00: house type indices, 128-byte buffer: a house name adds
    // its index, a side name adds every house of the side (SideClass's
    // TypeList<int> at +0x98).
    TypeList<int> Get_House_List(char const *section, char const *entry, TypeList<int> defvalue);
    // 0x0046BF60: colours written "(r,g,b)" as three tokens: the first
    // skips its leading character, the last loses its final one.
    TypeList<RGBClass> Get_Color_List(char const *section, char const *entry, TypeList<RGBClass> defvalue);
    // 0x0046C490: a LayerType by name (AnimTypeClass "Layer="; hypothesis).
    int Get_Layer(char const *section, char const *entry, int defvalue) const;
};

// 0x0046C520 (not a member: __fastcall, result pointer in ECX, the INI in
// EDX): building prerequisites, 128-byte buffer. The group names POWER,
// FACTORY, BARRACKS, RADAR, TECH and PROC add -1 ... -6 (each name is tested,
// in that order); any other token adds its BuildingTypes index when found.
TypeList<int> __fastcall Get_Prerequisite_List(CCINIClass &ini, char const *section, char const *entry,
                                               TypeList<int> defvalue);

#endif

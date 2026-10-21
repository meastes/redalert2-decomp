// CCINIClass::Get_Anim_Target_List (0x0046B460).
// Layout and behaviour: shared/ccini_class.hpp.
// @ref ?Find_Index@AnimTypeClass@@SIHPBD@Z=0050a070
// @ref ?Find_Index@VoxelAnimTypeClass@@SIHPBD@Z=0070a890
// @ref ??0TargetClass@@QAE@PAVAbstractClass@@@Z=006b54a0
// @ref ?AnimTypes@@3V?$DynamicVectorClass@PAVAnimTypeClass@@@@A=00a40350
// @ref ?VoxelAnimTypes@@3V?$DynamicVectorClass@PAVVoxelAnimTypeClass@@@@A=00a35d48
#include "shared/object_type.hpp"

// Animation types (fields beyond ObjectTypeClass not recovered). Find_Index
// returns the index in the type list whose ID equals the name ignoring case,
// or -1 (0x0050A070 also answers -1 for "<none>" and "none").
class AnimTypeClass : public ObjectTypeClass {
public:
    static int __fastcall Find_Index(char const *name);
};

class VoxelAnimTypeClass : public ObjectTypeClass {
public:
    static int __fastcall Find_Index(char const *name);
};

extern DynamicVectorClass<AnimTypeClass *> AnimTypes;               // 0x00A40350
extern DynamicVectorClass<VoxelAnimTypeClass *> VoxelAnimTypes;     // 0x00A35D48

// A reference to a game object: its ID and its kind (Kind_Of, slot 11);
// kind 0 means none (constructor 0x006B54A0; names are hypotheses). Five
// bytes, byte-packed: copies move a dword and a byte.
#pragma pack(push, 1)
class TargetClass {
public:
    TargetClass() {}
    TargetClass(AbstractClass *object);

    bool Is_Valid() const { return Kind != 0; }
    // The packed form: kind in the top byte, the low 24 bits of the ID.
    int As_Target() const { return (Kind << 24) | (ID & 0x00FFFFFF); }

    int ID;                 // +0x00
    unsigned char Kind;     // +0x04
};
#pragma pack(pop)

TypeList<int> CCINIClass::Get_Anim_Target_List(char const *section, char const *entry, TypeList<int> defvalue)
{
    char buffer[512];
    if (Get_String(section, entry, "", buffer, sizeof(buffer))) {
        TypeList<int> list;
        for (char *token = strtok(buffer, ","); token != 0 && *token != '\0'; token = strtok(0, ",")) {
            TargetClass target;
            int index = AnimTypeClass::Find_Index(token);
            if (index != -1) {
                target = TargetClass(AnimTypes[index]);
            } else {
                index = VoxelAnimTypeClass::Find_Index(token);
                if (index == -1) {
                    continue;
                }
                target = TargetClass(VoxelAnimTypes[index]);
            }
            if (target.Is_Valid()) {
                list.Add(target.As_Target());
            }
        }
        return list;
    }
    return defvalue;
}

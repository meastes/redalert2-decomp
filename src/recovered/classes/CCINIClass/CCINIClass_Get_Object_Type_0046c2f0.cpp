// CCINIClass::Get_Object_Type (0x0046C2F0).
// Layout and behaviour: shared/ccini_class.hpp, shared/ccini_extra.hpp.
// @ref ?Find_Index@AircraftTypeClass@@SIHPBD@Z=0041be60
// @ref ?AircraftTypes@@3V?$DynamicVectorClass@PAVAircraftTypeClass@@@@A=00a3d278
// @ref ?BuildingTypes@@3V?$DynamicVectorClass@PAVBuildingTypeClass@@@@A=00a35cd8
// @ref ??_C@_06CPHF@?$DMnone?$DO?$AA@=007cdecc

ObjectTypeClass *CCINIClass::Get_Object_Type(char const *section, char const *entry)
{
    char buffer[128];
    ObjectTypeClass *type = 0;
    Get_String(section, entry, "<none>", buffer, sizeof(buffer));
    int index = AnimTypeClass::Find_Index(buffer);
    if (index != -1) {
        type = AnimTypes[index];
    } else {
        index = VoxelAnimTypeClass::Find_Index(buffer);
        if (index != -1) {
            type = VoxelAnimTypes[index];
        } else {
            index = AircraftTypeClass::Find_Index(buffer);
            if (index != -1) {
                type = AircraftTypes[index];
            } else {
                index = BuildingTypeClass::Find_Index(buffer);
                if (index != -1) {
                    type = BuildingTypes[index];
                }
            }
        }
    }
    return type;
}

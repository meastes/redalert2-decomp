// BuildingTypeClass *__fastcall unknown_ini_building_654060(INIClass const &ini, char const *section, char const *entry, BuildingTypeClass *defvalue) -- 0x00654060
// Purpose: the BuildingTypeClass named by the INI value (read into a 128-byte buffer,
// Find_Or_Make 0x0045E0E0), or defvalue when the entry is absent or empty.
// Callers: the Rules unit (0x0064AA4A).
// Assumptions: a Rules-unit helper (Westwood's per-type INI readers);
// its name is a placeholder.
// @ref ?Get_String@INIClass@@QBEHPBD00PADH@Z=0050e9a0
// @ref ??_C@_00A@?$AA@=0083c55c
// @ref ?Find_Or_Make@BuildingTypeClass@@SIPAV1@PBD@Z=0045e0e0

class INIClass {
public:
    int Get_String(char const *section, char const *entry, char const *defvalue, char *buffer, int size) const;
};

class BuildingTypeClass {
public:
    static BuildingTypeClass *__fastcall Find_Or_Make(char const *name);
};

BuildingTypeClass *__fastcall unknown_ini_building_654060(INIClass const &ini, char const *section, char const *entry, BuildingTypeClass *defvalue)
{
    char buffer[128];
    if (ini.Get_String(section, entry, "", buffer, sizeof(buffer))) {
        return BuildingTypeClass::Find_Or_Make(buffer);
    }
    return defvalue;
}

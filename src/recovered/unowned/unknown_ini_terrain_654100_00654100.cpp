// TerrainTypeClass *__fastcall unknown_ini_terrain_654100(INIClass const &ini, char const *section, char const *entry, TerrainTypeClass *defvalue) -- 0x00654100
// Purpose: the TerrainTypeClass named by the INI value (read into a 128-byte buffer,
// Find_Or_Make 0x006E5A20), or defvalue when the entry is absent or empty.
// Callers: the Rules unit (0x0064B524, key "VeinholeTypeClass").
// Assumptions: a Rules-unit helper (Westwood's per-type INI readers);
// its name is a placeholder.
// @ref ?Get_String@INIClass@@QBEHPBD00PADH@Z=0050e9a0
// @ref ??_C@_00A@?$AA@=0083c55c
// @ref ?Find_Or_Make@TerrainTypeClass@@SIPAV1@PBD@Z=006e5a20

class INIClass {
public:
    int Get_String(char const *section, char const *entry, char const *defvalue, char *buffer, int size) const;
};

class TerrainTypeClass {
public:
    static TerrainTypeClass *__fastcall Find_Or_Make(char const *name);
};

TerrainTypeClass *__fastcall unknown_ini_terrain_654100(INIClass const &ini, char const *section, char const *entry, TerrainTypeClass *defvalue)
{
    char buffer[128];
    if (ini.Get_String(section, entry, "", buffer, sizeof(buffer))) {
        return TerrainTypeClass::Find_Or_Make(buffer);
    }
    return defvalue;
}

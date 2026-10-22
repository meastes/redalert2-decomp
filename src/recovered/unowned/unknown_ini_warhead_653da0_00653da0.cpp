// WarheadTypeClass *__fastcall unknown_ini_warhead_653da0(INIClass const &ini, char const *section, char const *entry, WarheadTypeClass *defvalue) -- 0x00653DA0
// Purpose: the WarheadTypeClass named by the INI value (read into a 128-byte buffer,
// Find_Or_Make 0x00720F30), or defvalue when the entry is absent or empty.
// Callers: the Rules unit (0x0064AA0B).
// Assumptions: a Rules-unit helper (Westwood's per-type INI readers);
// its name is a placeholder.
// @ref ?Get_String@INIClass@@QBEHPBD00PADH@Z=0050e9a0
// @ref ??_C@_00A@?$AA@=0083c55c
// @ref ?Find_Or_Make@WarheadTypeClass@@SIPAV1@PBD@Z=00720f30

class INIClass {
public:
    int Get_String(char const *section, char const *entry, char const *defvalue, char *buffer, int size) const;
};

class WarheadTypeClass {
public:
    static WarheadTypeClass *__fastcall Find_Or_Make(char const *name);
};

WarheadTypeClass *__fastcall unknown_ini_warhead_653da0(INIClass const &ini, char const *section, char const *entry, WarheadTypeClass *defvalue)
{
    char buffer[128];
    if (ini.Get_String(section, entry, "", buffer, sizeof(buffer))) {
        return WarheadTypeClass::Find_Or_Make(buffer);
    }
    return defvalue;
}

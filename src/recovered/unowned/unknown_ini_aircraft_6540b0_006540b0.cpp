// AircraftTypeClass *__fastcall unknown_ini_aircraft_6540b0(INIClass const &ini, char const *section, char const *entry, AircraftTypeClass *defvalue) -- 0x006540B0
// Purpose: the AircraftTypeClass named by the INI value (read into a 128-byte buffer,
// Find_Or_Make 0x0041C250), or defvalue when the entry is absent or empty.
// Callers: the Rules unit (0x0064AC87, 0x0064AE17).
// Assumptions: a Rules-unit helper (Westwood's per-type INI readers);
// its name is a placeholder.
// @ref ?Get_String@INIClass@@QBEHPBD00PADH@Z=0050e9a0
// @ref ??_C@_00A@?$AA@=0083c55c
// @ref ?Find_Or_Make@AircraftTypeClass@@SIPAV1@PBD@Z=0041c250

class INIClass {
public:
    int Get_String(char const *section, char const *entry, char const *defvalue, char *buffer, int size) const;
};

class AircraftTypeClass {
public:
    static AircraftTypeClass *__fastcall Find_Or_Make(char const *name);
};

AircraftTypeClass *__fastcall unknown_ini_aircraft_6540b0(INIClass const &ini, char const *section, char const *entry, AircraftTypeClass *defvalue)
{
    char buffer[128];
    if (ini.Get_String(section, entry, "", buffer, sizeof(buffer))) {
        return AircraftTypeClass::Find_Or_Make(buffer);
    }
    return defvalue;
}

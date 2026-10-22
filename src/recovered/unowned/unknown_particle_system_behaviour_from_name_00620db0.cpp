// int __fastcall unknown_particle_system_behaviour_from_name(char const *name) -- 0x00620DB0
// Purpose: the index of name (case-insensitive) in the 5 particle-system behaviour
// names at 0x007EBFD8 ("Smoke", ...); -1 when it is not listed.
// Assumptions: the owning type's name for this lookup is unknown.
// @ref _stricmp=00781f20
// @ref ?unknown_behaviour_names_7ebfd8@@3PAPBDA=007ebfd8

extern "C" int __cdecl _stricmp(char const *left, char const *right);
extern char const *unknown_behaviour_names_7ebfd8[5];

int __fastcall unknown_particle_system_behaviour_from_name(char const *name)
{
    for (int index = 0; index < 5; index++) {
        if (_stricmp(name, unknown_behaviour_names_7ebfd8[index]) == 0) {
            return index;
        }
    }
    return -1;
}

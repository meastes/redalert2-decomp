// int __fastcall unknown_particle_behaviour_from_name(char const *name) -- 0x00621E00
// Purpose: the index of name (case-insensitive) in the 5 particle
// behaviour names at 0x007EC1B4 ("Gas", "Smoke", "Fire", "Spark",
// "Railgun"); -1 when it is not listed.
// Assumptions: the particle type's lookup (0x00620DB0 is the particle
// system's, with another order); name hypothesis.
// @ref _stricmp=00781f20
// @ref ?unknown_behaviour_names_7ec1b4@@3PAPBDA=007ec1b4

extern "C" int __cdecl _stricmp(char const *left, char const *right);
extern char const *unknown_behaviour_names_7ec1b4[5];

int __fastcall unknown_particle_behaviour_from_name(char const *name)
{
    for (int index = 0; index < 5; index++) {
        if (_stricmp(name, unknown_behaviour_names_7ec1b4[index]) == 0) {
            return index;
        }
    }
    return -1;
}

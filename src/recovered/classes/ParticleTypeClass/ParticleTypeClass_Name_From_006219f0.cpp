// char const *__fastcall ParticleTypeClass::Name_From(unsigned int index) (0x006219F0)
// The ID of the indexed particle type, 0 when the index is out of range.
#include "shared/particle_system.hpp"
// @ref ?unknown_ParticleTypeClass_list_00a35e00@@3V?$DynamicVectorClass@PAVParticleTypeClass@@@@A=00a35e00

char const *__fastcall ParticleTypeClass::Name_From(unsigned int index)
{
    if (index < (unsigned int)unknown_ParticleTypeClass_list_00a35e00.Count()) {
        return unknown_ParticleTypeClass_list_00a35e00[index]->ID;
    }
    return 0;
}

// ParticleClass *ParticleSystemClass::Spawn_Particle(CoordStruct const &coord, CoordStruct const &target) (0x0060B190)
// A particle of the type the system holds, added to the system.
#include "shared/particle_system.hpp"
// @ref ??0ParticleClass@@QAE@PAVParticleTypeClass@@ABUCoordStruct@@1PAVParticleSystemClass@@@Z=00608440
// @ref ?unknown_ParticleTypeClass_list_00a35e00@@3V?$DynamicVectorClass@PAVParticleTypeClass@@@@A=00a35e00
// @ref ??2@YAPAXI@Z=00782017

ParticleClass *ParticleSystemClass::Spawn_Particle(CoordStruct const &coord, CoordStruct const &target)
{
    if (Class->HoldsWhat != -1) {
        ParticleClass *particle = new ParticleClass(unknown_ParticleTypeClass_list_00a35e00[Class->HoldsWhat], coord, target, this);
        if (particle != 0) {
            Particles.Add(particle);
            return particle;
        }
    }
    return 0;
}

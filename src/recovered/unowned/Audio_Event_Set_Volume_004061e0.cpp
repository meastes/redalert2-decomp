// void __fastcall Audio_Event_Set_Volume(AudioEvent *event, int volume) -- 0x004061E0
// Purpose: sets the volume (0..0x4000) of an event, scaled by the event
// type's own volume: ramped while fading (state 3), at once otherwise.
#include "shared/audio.hpp"

static int Clamp_Volume(int volume)
{
    if (volume > 0x4000u) {
        volume = 0x4000;
    } else if (volume < 0) {
        volume = 0;
    }
    return volume;
}

void __fastcall Audio_Event_Set_Volume(AudioEvent *event, int volume)
{
    if (event->State == 3) {
        event->Levels.Volume.Set_Target((event->Type->VolumeLevel.Current >> 16) * Clamp_Volume(volume) >> 14);
    } else {
        event->Levels.Volume.Set((event->Type->VolumeLevel.Current >> 16) * Clamp_Volume(volume) >> 14);
        event->Levels.Volume.Update();
    }
}

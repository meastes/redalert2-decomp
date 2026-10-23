// void __fastcall Audio_Event_Stop(AudioEvent *event) -- 0x00405300
// Purpose: stops an event that is not stopped yet: takes it off its channel
// (0x00404120, expanded inline), lets go of its samples, and marks it
// stopped (state 4, flag 1).
#include "shared/audio.hpp"

void __fastcall Audio_Event_Stop(AudioEvent *event)
{
    if (!(event->Flags & AUDIO_EVENT_STOPPED)) {
        Audio_Event_Detach(event);
        Audio_Event_Release_Samples(event);
        event->State = 4;
        event->unknown_138 = 0;
        event->unknown_278 = 0;
        event->Flags |= AUDIO_EVENT_STOPPED;
    }
}

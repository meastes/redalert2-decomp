// void __fastcall Audio_Event_Set_Pan(AudioEvent *event, int pan) -- 0x00406280
// Purpose: sets the pan (0..0x4000) of an event: ramped while the event is
// fading (state 3), at once otherwise.
#include "shared/audio.hpp"

static int Clamp_Pan(int pan)
{
    if (pan > 0x4000u) {
        pan = 0x4000;
    } else if (pan < 0) {
        pan = 0;
    }
    return pan;
}

void __fastcall Audio_Event_Set_Pan(AudioEvent *event, int pan)
{
    if (event->State == 3) {
        event->Levels.Pan.Set_Target(Clamp_Pan(pan));
    } else {
        event->Levels.Pan.Set(Clamp_Pan(pan));
    }
}

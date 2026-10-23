// void Audio_Events_Clear() -- 0x00404E50
// Purpose: stops (0x00405300, expanded inline) and frees (0x00404DB0,
// expanded inline) every event.
// @ref ?Audio_Event_List@@3UAudioListNode@@A=00830ea0
// @ref ?Audio_Events_Ready@@3HA=00830fb8
// @ref ?Audio_Event_Count@@3HA=00830fa4
// @ref ?Audio_Event_Pool@@3PAUAudioPool@@A=00830fc0
#include "shared/audio.hpp"

void __cdecl operator delete(void *block);

void Audio_Events_Clear()
{
    if (Audio_Events_Ready != 0) {
        AudioEvent *event = (AudioEvent *)Audio_Event_List.Next;
        while (event != (AudioEvent *)&Audio_Event_List) {
            AudioEvent *next = (AudioEvent *)event->Next;
            Audio_Event_Stop(event);
            Audio_Event_Free(event);
            event = next;
        }
    }
}

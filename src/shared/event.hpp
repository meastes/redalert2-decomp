// EventClass and the outgoing event queue (proposal from the Sidebar unit).
// An event is 0x6F packed bytes: +0x00 type, +0x02 house index, +0x03 frame,
// then the payload (+0x07, +0x0B, +0x0F, +0x13 cell). OutList (0x00A32338)
// is a 128-entry queue: Count, Head, Tail, the events (0x00A32344) and their
// timeGetTime() stamps (0x00A35AC4).
#ifndef RA2_SHARED_EVENT_HPP
#define RA2_SHARED_EVENT_HPP

#include "shared/coord.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

#pragma pack(push, 1)
class EventClass {
public:
    // A production event (type 0x10 from the strips; payload kind, id, naval).
    EventClass(int house, int type, int rtti, int id, int naval);                         // 0x004B6280
    // The same with a cell (type 0x0B: place).
    EventClass(int house, int type, int rtti, int id, int naval, CellStruct const &cell);  // 0x004B63F0

    char unknown_00[0x6F];
};
#pragma pack(pop)

template <class T, int size>
class QueueClass {
public:
    bool Add(T const &q)
    {
        if (Count < size) {
            Array[Tail] = q;
            Timings[Tail] = timeGetTime();
            Tail = (Tail + 1) & (size - 1);
            Count++;
            return true;
        }
        return false;
    }

    int Count;
    int Head;
    int Tail;
    T Array[size];
    int Timings[size];
};

extern QueueClass<EventClass, 128> OutList;     // 0x00A32338

#endif

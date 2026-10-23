// EventClass and the outgoing event queue (proposal from the Sidebar unit).
// An event is 0x6F packed bytes: +0x00 type, +0x02 house index, +0x03 frame,
// then the payload (+0x07, +0x0B, +0x0F, +0x13 cell). OutList (0x00A32338)
// is a 128-entry queue: Count, Head, Tail, the events (0x00A32344) and their
// timeGetTime() stamps (0x00A35AC4).
#ifndef RA2_SHARED_EVENT_HPP
#define RA2_SHARED_EVENT_HPP

#include "shared/coord.hpp"
#include "shared/vector_class.hpp"
#include "shared/target.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

#pragma pack(push, 1)
class EventClass {
public:
    // An empty event (type 0): the outgoing queue's 128 entries (0x004D46D0)
    // and the planning copies (Planning.cpp) are built this way.
    EventClass() { Type = 0; }
    // An event with only a house and a type (0x004B5FD0; Planning.cpp).
    EventClass(int house, int type);
    // A production event (type 0x10 from the strips; payload kind, id, naval).
    EventClass(int house, int type, int rtti, int id, int naval);                         // 0x004B6280
    // The same with a cell (type 0x0B: place).
    EventClass(int house, int type, int rtti, int id, int naval, CellStruct const &cell);  // 0x004B63F0

    unsigned char Type;         // +0x00
    char unknown_01[0x6F - 0x01];

    // An event about an object (0x004B5EF0; BuildingClass slot 77 queues
    // type 0x16 for itself).
    EventClass(int house, int type, TargetClass target);
    // An event about two objects (0x004B6090; BuildingClass slot 78 queues
    // type 0x1E for itself and the target).
    EventClass(int house, int type, TargetClass target1, TargetClass target2);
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

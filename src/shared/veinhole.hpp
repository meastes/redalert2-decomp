// VeinholeMonsterClass: the veinhole monster and its veins (Veinhole.cpp,
// unit 0x0070F590-0x00712B2F; RTTI vtables 0x007AE7A0 primary, 0x007AE784
// IRTTITypeInfo at +4, 0x007AE77C INoticeSink, 0x007AE774 INoticeSource).
//
// Layout (constructor 0x0070F820, destructor 0x0070FDF0, the list loops;
// names are hypotheses):
//   +0x98  int unknown_98
//   +0x9C  int *unknown_9c            heap block; the first word counts (0: dead)
//   +0xA0  void *unknown_a0           heap block
//   +0xA4  int unknown_a4             frame when constructed
//   +0xAC  int unknown_ac
//   +0xB0  unsigned char *unknown_b0  per-cell bytes (rules +0xD4 * 8 at first)
//   +0xB8  int unknown_b8             state (slot 86 sets 2 or 3)
//   +0xE0  CellStruct Cell
//   +0xE4  int unknown_e4
//   +0xE8  bool unknown_e8
//   size 0xF0 (Size_Of)
// Every monster is in VeinholeMonsterClass::Array (0x00AD0748), a static
// member defined in this unit.
#ifndef RA2_SHARED_VEINHOLE_HPP
#define RA2_SHARED_VEINHOLE_HPP

#include "shared/object.hpp"

extern "C" GUID const CLSID_VeinholeMonsterClass;      // 0x007A1EF0

// The isometric cell number of a cell (0x00428A90; the cell index used by
// per-cell tables; name hypothesis).
int __fastcall unknown_cell_index_428a90(CellStruct const &cell);

// Shape file retrieval by name (0x005956C0; also declared by shared/aircraft_type.hpp).
void *__fastcall Unknown_005956C0(char const *name);

// The veinhole shape file (0x00AD079C), loaded for the theater.
extern void *unknown_veinhole_shape_ad079c;

class VeinholeMonsterClass : public ObjectClass {
public:
    virtual ~VeinholeMonsterClass();                                // 0x0070FDF0

    static VeinholeMonsterClass *__fastcall Find_At(CellStruct const &cell);   // 0x00710160 (name hypothesis)
    static VeinholeMonsterClass *__fastcall Find_Covering(CellStruct const &cell);   // 0x007101B0 (the last monster whose +0xB0 table is set at the cell; name hypothesis)
    static void __cdecl All_AI();                                   // 0x007101F0 (AI, then deletes dead ones; near miss)
    static void __cdecl All_Draw();                                 // 0x00710820 (unknown_func_710880 on each)
    void unknown_func_710880();                                     // 0x00710880
    static void __fastcall Load_Shape(int theater);                 // 0x00710840 (VEINHOLE.<theater suffix>; name hypothesis)
    static void __cdecl Clear_All();                                // 0x00710B50
    static void __cdecl Delete_Dead();                              // 0x00711E20 (near miss)

    virtual HRESULT __stdcall GetClassID(GUID *clsid);              // 0x007126C0 slot 3
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);  // 0x007122D0 slot 6
    virtual int Kind_Of() const;                                    // 0x00712700 slot 11
    virtual int Size_Of() const;                                    // 0x00712710 slot 12
    virtual void AI();                                              // 0x00710250 slot 23
    virtual int unknown_slot29() const;                             // 0x00712720 (-1)
    virtual ObjectTypeClass *Class_Of() const;                      // 0x007122F0 slot 33
    virtual int unknown_slot86(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);  // 0x007109C0

    int unknown_98;                 // +0x98
    int *unknown_9c;                // +0x9C
    void *unknown_a0;               // +0xA0
    int unknown_a4;                 // +0xA4
    int unknown_a8;                 // +0xA8
    int unknown_ac;                 // +0xAC
    unsigned char *unknown_b0;      // +0xB0
    int unknown_b4;                 // +0xB4
    int unknown_b8;                 // +0xB8
    char unknown_bc[0xE0 - 0xBC];
    CellStruct Cell;                // +0xE0
    int unknown_e4;                 // +0xE4
    bool unknown_e8;                // +0xE8
    char unknown_e9[0xF0 - 0xE9];

    static DynamicVectorClass<VeinholeMonsterClass *> Array;       // 0x00AD0748
};

#endif

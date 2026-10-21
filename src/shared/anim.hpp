// AnimClass: a playing animation on the map (Anim.cpp, members
// 0x00420110-0x00423F62; RTTI vtables 0x0079C084 primary (118 slots),
// 0x0079C068 IRTTITypeInfo at +4, 0x0079C060 INoticeSink, 0x0079C058
// INoticeSource; bases ObjectClass and StageClass at +0x98).
//
// Layout (from the constructors 0x00420110 and 0x004208E0, the destructor
// 0x00420A90, Load 0x00422C30, Compute_CRC 0x00422DB0; names are
// hypotheses unless they follow an AnimTypeClass key):
//   +0x000  ObjectClass (0x98)
//   +0x098  StageClass: int Stage, CDTimerClass<FrameTimerClass> StageTimer
//           (+0x9C), int Rate (+0xA8)
//   +0x0AC  int unknown_ac        frame step (1, -1 for Reverse types)
//   +0x0B0  AnimTypeClass *Class  (swizzled; slot 33 returns it)
//   +0x0B4  ObjectClass *unknown_b4   the object the animation is attached
//           to (swizzled; Detach clears it)
//   +0x0B8  int unknown_b8 (-1), +0x0BC int unknown_bc, +0x0C0 int unknown_c0 (-1)
//   +0x0C4  unknown_c4 (Load reads a pointer through it)
//   +0x0E4  int unknown_e4 (1000), +0x0E8 int ZAdjust, +0x0EC int YSortAdjust
//   +0x0F0  CoordStruct unknown_f0
//   +0x108  UnknownBounce unknown_108 (0x30 bytes; init 0x00436DC0)
//   +0x138, +0x148  UnknownQuaternion (4 floats; constructor 0x00622160)
//   +0x15C  AbstractClass *unknown_15c (swizzled; Detach clears it)
//   +0x164  int LoopDelay, +0x168 double unknown_168, +0x170 int unknown_170
//   +0x174..+0x17E  bool flags (+0x175 Loops count byte)
//   +0x180, +0x194  UnknownAudioController
//   size 0x1A8
// Every animation is added to Anims (0x00A40960).
#ifndef RA2_SHARED_ANIM_HPP
#define RA2_SHARED_ANIM_HPP

#include "shared/anim_type.hpp"
#include "shared/cd_timer.hpp"

// Westwood's animation stage counter (base class of AnimClass at +0x98).
class StageClass {
public:
    StageClass() : Stage(0), StageTimer(0), Rate(0) {}
    StageClass(NoInitClass const &noinit) : StageTimer(noinit) {}

    void Set_Rate(int rate)
    {
        StageTimer = rate;
        Rate = rate;
    }

    int Stage;                                  // +0x00
    CDTimerClass<FrameTimerClass> StageTimer;   // +0x04
    int Rate;                                   // +0x10
};

// A 0x30-byte motion helper (hypothesis: the bounce state of bouncing
// animations; 0x00436DC0 starts it).
struct UnknownBounce {
    UnknownBounce(NoInitClass const &noinit) {}
    UnknownBounce()
    {
        unknown_00 = 0;
        unknown_08 = 0;
        unknown_10 = 0;
        unknown_04 = 0;
        unknown_0c = 0;
        unknown_14 = 0;
    }
    int unknown_00;
    int unknown_04;
    int unknown_08;
    int unknown_0c;
    int unknown_10;
    int unknown_14;
    int unknown_18[6];
};

// Four floats set by an out-of-line constructor (0x00622160; hypothesis: a
// quaternion, built as 0, 0, 0, 1).
struct UnknownQuaternion {
    UnknownQuaternion(float x, float y, float z, float w);   // 0x00622160
    UnknownQuaternion(NoInitClass const &noinit) {}
    float X;
    float Y;
    float Z;
    float W;
};

// Entries of the list at 0x00AB6EF8 (type unknown); AnimClass saves the
// index of the entry whose +0x30C value equals its unknown_bc.
struct UnknownAB6EF8Entry {
    char unknown_000[0x30C];
    int unknown_30c;                        // +0x30C
};
extern DynamicVectorClass<UnknownAB6EF8Entry *> unknown_list_ab6ef8;   // 0x00AB6EF8

extern "C" GUID const CLSID_AnimClass;      // 0x007A1BE0

class AnimClass : public ObjectClass, public StageClass {
public:
    AnimClass(AnimTypeClass *type, CoordStruct const &coord, int loop_delay, int loops, int flags, int zadjust);   // 0x00420110
    AnimClass();                                                        // 0x004208E0
    AnimClass(NoInitClass const &noinit) :                              // inline (Load)
        ObjectClass(noinit), StageClass(noinit), unknown_108(noinit), unknown_138(noinit), unknown_148(noinit) {}
    virtual ~AnimClass();                                               // 0x00420A90

    virtual HRESULT __stdcall GetClassID(GUID *clsid)                   // 0x00423E80 slot 3 (inline)
    {
        if (clsid == 0) {
            return E_POINTER;
        }
        *clsid = CLSID_AnimClass;
        return S_OK;
    }
    virtual HRESULT __stdcall Load(IStream *stream);                    // 0x00422C30 slot 5
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);  // 0x00422D50 slot 6
    virtual void Detach(AbstractClass *target, bool all = true);        // 0x00422B20 slot 10
    virtual int Kind_Of() const { return 4; }                           // 0x00423EC0 slot 11 (inline)
    virtual int Size_Of() const { return sizeof(AnimClass); }           // 0x00423E70 slot 12 (inline)
    virtual void Compute_CRC(WWCRCEngine &crc) const;                   // 0x00422DB0 slot 13
    virtual CoordStruct Center_Coord() const;                           // 0x00420D90 slot 18
    virtual void AI();                                                  // 0x00421710 slot 23
    virtual int unknown_slot29() const;                                 // 0x004226A0 (layer)
    virtual ObjectTypeClass *Class_Of() const;                          // 0x00422EC0 slot 33
    virtual int unknown_slot45() const;                                 // 0x00420D70
    virtual int unknown_slot52();                                       // 0x00422ED0
    virtual void unknown_slot60();                                      // 0x00423070
    virtual int unknown_slot63(int arg1, int arg2, int arg3);           // 0x00420E20
    virtual int unknown_slot110() const;                                // 0x004230E0
    virtual void unknown_slot116();                                     // 0x00421580 (new)
    virtual int unknown_slot117() const;                                // 0x00422EB0 (new: Class->End)

    void unknown_func_422540(int arg1);                                 // 0x00422540
    void unknown_func_4226d0();                                         // 0x004226D0 (start)
    void unknown_func_422680(AbstractClass *value);                     // 0x00422680 (sets unknown_15c)
    void unknown_func_422c10();                                         // 0x00422C10 (unknown_17e = true)
    void unknown_func_422c20();                                         // 0x00422C20 (unknown_17e = false)

    int unknown_ac;                         // +0x0AC
    AnimTypeClass *Class;                   // +0x0B0
    ObjectClass *unknown_b4;                // +0x0B4
    int unknown_b8;                         // +0x0B8
    int unknown_bc;                         // +0x0BC
    int unknown_c0;                         // +0x0C0
    bool unknown_c4;                        // +0x0C4
    char unknown_c5[0xE4 - 0xC5];
    int unknown_e4;                         // +0x0E4
    int ZAdjust;                            // +0x0E8
    int YSortAdjust;                        // +0x0EC
    CoordStruct unknown_f0;                 // +0x0F0
    int unknown_fc;                         // +0x0FC
    bool unknown_100;                       // +0x100
    bool unknown_101;                       // +0x101
    bool unknown_102;                       // +0x102
    bool unknown_103;                       // +0x103
    int unknown_104;                        // +0x104
    UnknownBounce unknown_108;              // +0x108
    UnknownQuaternion unknown_138;          // +0x138
    UnknownQuaternion unknown_148;          // +0x148
    bool unknown_158;                       // +0x158
    bool unknown_159;                       // +0x159
    AbstractClass *unknown_15c;             // +0x15C
    int unknown_160;                        // +0x160
    int LoopDelay;                          // +0x164
    double unknown_168;                     // +0x168
    int unknown_170;                        // +0x170
    bool unknown_174;                       // +0x174
    unsigned char Loops;                    // +0x175
    bool unknown_176;                       // +0x176
    bool unknown_177;                       // +0x177
    bool unknown_178;                       // +0x178
    bool unknown_179;                       // +0x179
    bool unknown_17a;                       // +0x17A
    bool unknown_17b;                       // +0x17B
    bool unknown_17c;                       // +0x17C
    bool unknown_17d;                       // +0x17D
    bool unknown_17e;                       // +0x17E
    UnknownAudioController unknown_180;     // +0x180
    UnknownAudioController unknown_194;     // +0x194
};

extern DynamicVectorClass<AnimClass *> Anims;     // 0x00A40960

// The index of the animation type with this ID; -1 for none or "<none>"
// (0x00420CD0; name hypothesis).
int __fastcall Anim_From_Name(char const *name);
// Stops the looping of every animation attached to an object (0x00420D30;
// name hypothesis).
void __fastcall Unknown_00420D30(ObjectClass *object);

#endif

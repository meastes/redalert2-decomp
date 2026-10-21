// BounceClass (name hypothesis): the bouncing-motion state of AnimClass
// (+0x108) and VoxelAnimClass (+0x98); 0x50 bytes. The constructors clear
// three doubles at +0x00, +0x08, +0x10 and build two 4-float values
// (0, 0, 0, 1) at +0x30 and +0x40 with the out-of-line 0x00622160.
#ifndef RA2_SHARED_BOUNCE_HPP
#define RA2_SHARED_BOUNCE_HPP

class NoInitClass;

// Four floats (hypothesis: a quaternion, built as 0, 0, 0, 1).
struct UnknownQuaternion {
    UnknownQuaternion(float x, float y, float z, float w);   // 0x00622160
    UnknownQuaternion(NoInitClass const &noinit) {}
    float X;
    float Y;
    float Z;
    float W;
};

// The first 0x30 bytes (AnimClass's UnknownBounce): three doubles cleared
// by the constructor (VC6 stores the three low words, then the three high
// words; six int members cleared in order do not schedule the same).
struct UnknownBounce {
    UnknownBounce() : unknown_00(0), unknown_08(0), unknown_10(0) {}
    UnknownBounce(NoInitClass const &noinit) {}
    double unknown_00;
    double unknown_08;
    double unknown_10;
    int unknown_18[6];
};

class BounceClass {
public:
    BounceClass() : unknown_30(0, 0, 0, 1.0f), unknown_40(0, 0, 0, 1.0f) {}
    BounceClass(NoInitClass const &noinit) : unknown_00(noinit), unknown_30(noinit), unknown_40(noinit) {}

    UnknownBounce unknown_00;               // +0x00
    UnknownQuaternion unknown_30;           // +0x30
    UnknownQuaternion unknown_40;           // +0x40
};

#endif

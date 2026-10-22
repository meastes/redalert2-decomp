// FoggedObjectClass: what a fogged cell still shows of an object
// (FoggedObject.cpp, 0x004BFCD0 unit; RTTI vtables 0x007A1148 primary,
// 0x007A112C at +4, 0x007A1124, 0x007A111C). Layout from the default
// constructor 0x004C0020 and Save 0x004C1C10: DrawRecords (16-byte records)
// at +0x5C; Size_Of 0x78, Kind_Of 0x3D. Member names are placeholders.
#ifndef RA2_SHARED_FOGGED_OBJECT_HPP
#define RA2_SHARED_FOGGED_OBJECT_HPP

#include "shared/abstract.hpp"
#include "shared/vector_class.hpp"

#ifndef E_POINTER
#define E_POINTER ((HRESULT)0x80004003L)
#endif

extern "C" GUID const CLSID_FoggedObjectClass;     // 0x007A1ED0

class FoggedObjectClass : public AbstractClass {
public:
    // One drawn piece (16 bytes; fields not recovered).
    struct DrawRecord {
        bool operator==(DrawRecord const &that) const
        {
            return unknown[0] == that.unknown[0] && unknown[1] == that.unknown[1]
                && unknown[2] == that.unknown[2] && unknown[3] == that.unknown[3];
        }
        bool operator!=(DrawRecord const &that) const { return !(*this == that); }
        int unknown[4];
    };

    FoggedObjectClass();                                        // 0x004C0020
    virtual ~FoggedObjectClass();                               // 0x004C0DD0

    virtual HRESULT __stdcall GetClassID(GUID *classid);        // 0x004C1F40
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);  // 0x004C1C10
    virtual int Kind_Of() const;                                // 0x004C1F20
    virtual int Size_Of() const;                                // 0x004C1F30

    static DynamicVectorClass<FoggedObjectClass *> Array;       // 0x00865E90

    int unknown_24;                                 // +0x24 (-1)
    int unknown_28;                                 // +0x28
    int unknown_2c;                                 // +0x2C
    int unknown_30;                                 // +0x30
    int unknown_34;                                 // +0x34
    int unknown_38;                                 // +0x38
    int unknown_3c;                                 // +0x3C
    int unknown_40;                                 // +0x40
    int unknown_44;                                 // +0x44
    int unknown_48;                                 // +0x48
    int unknown_4c;                                 // +0x4C
    // +0x50 / +0x54 (0 / -1); the constructor sets the second first.
    struct UnknownPair {
        UnknownPair() : Second(-1) { First = 0; }
        int First;
        int Second;
    } unknown_50;
    int unknown_58;                                 // +0x58
    DynamicVectorClass<DrawRecord> DrawRecords;     // +0x5C
    bool unknown_74;                                // +0x74 (true)
};

#endif

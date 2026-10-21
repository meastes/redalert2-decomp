// SHAEngine: SHA-1 message digest (Westwood's SHAEngine).
//
// Layout from the inline constructor expanded in RandomStraw (initial
// accumulator 67452301 EFCDAB89 98BADCFE 10325476 C3D2E1F0). Hash
// (0x00674C90) and Result (0x00674D10) are in SHA.cpp, not recovered here.
#ifndef RA2_SHARED_SHA_HPP
#define RA2_SHARED_SHA_HPP

class SHAEngine {
public:
    SHAEngine() : IsCached(false), Length(0), PartialCount(0)
    {
        Acc.Long[0] = 0x67452301L;
        Acc.Long[1] = 0xEFCDAB89L;
        Acc.Long[2] = 0x98BADCFEL;
        Acc.Long[3] = 0x10325476L;
        Acc.Long[4] = 0xC3D2E1F0L;
    }

    // Adds length bytes to the digest.
    void Hash(void const *data, long length);       // 0x00674C90
    // Writes the 20-byte digest; returns its size.
    int Result(void *result) const;                 // 0x00674D10

    typedef union {
        unsigned long Long[5];
        unsigned char Char[20];
    } SHADigest;

    bool IsCached;              // +0x00 FinalResult is current
    SHADigest FinalResult;      // +0x04 cached digest
    SHADigest Acc;              // +0x18 running accumulator
    long Length;                // +0x2C bytes hashed
    int PartialCount;           // +0x30 bytes held in Partial
    char Partial[64];           // +0x34 incomplete source block
};

#endif

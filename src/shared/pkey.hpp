// PKey: an RSA-style public/private key (Westwood's PKey).
//
// Layout from PKPipe/PKStraw, which read BitPrecision (+0x200) for the
// key's block sizes. Encrypt (0x0060F520) and Decrypt (0x0060F650) are in
// PK.cpp; their bodies (multi-precision arithmetic) are not part of this
// recovery. The two 256-byte numbers are multi-precision integers.
#ifndef RA2_SHARED_PKEY_HPP
#define RA2_SHARED_PKEY_HPP

class PKey {
public:
    // Encrypt or decrypt length bytes block by block; return the bytes
    // written to dest.
    int Encrypt(void const *source, int length, void *dest) const;     // 0x0060F520
    int Decrypt(void const *source, int length, void *dest) const;     // 0x0060F650

    // Plaintext bytes per block (one byte less than the modulus holds).
    int Plain_Block_Size() const { return (BitPrecision - 1) / 8; }
    // Cyphertext bytes per block.
    int Crypt_Block_Size() const { return Plain_Block_Size() + 1; }
    // Blocks needed for length bytes of plaintext.
    int Block_Count(int length) const { return ((length - 1) / Plain_Block_Size()) + 1; }

    unsigned long Modulus[64];      // +0x000 multi-precision modulus
    unsigned long Exponent[64];     // +0x100 multi-precision exponent
    int BitPrecision;               // +0x200 significant bits of the modulus
};

#endif

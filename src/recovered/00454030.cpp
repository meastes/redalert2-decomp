#include "shared/word_sequence_views.hpp"

// Original VA 0x00454030, target e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f.
// Return the unsigned wrapped address-minus-base shifted right by 2 when
// the raw gate byte is nonzero; otherwise return zero. No alignment/bounds check.
// Concrete class, gate purpose and address-space identity remain unknown.
class WordOffset_454030 {
    GuardedAddressOffsetView32 view;

public:
    unsigned int GetGuardedScaledOffset_00454030(unsigned int address_word) const;
};

unsigned int WordOffset_454030::GetGuardedScaledOffset_00454030(unsigned int address_word) const
{
    if (!view.offset_gate) {
        return 0;
    }
    return (address_word - view.base_address_word) >> 2;
}

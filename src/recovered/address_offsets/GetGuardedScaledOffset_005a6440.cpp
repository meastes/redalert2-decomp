#include "shared/word_sequence_views.hpp"

// Original VA 0x005a6440, target e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f.
// Return the unsigned wrapped address-minus-base shifted right by 2 when
// the raw gate byte is nonzero; otherwise return zero. No alignment/bounds check.
// Concrete class, gate purpose and address-space identity remain unknown.
class WordOffset_5a6440 {
    GuardedAddressOffsetView32 view;

public:
    unsigned int GetGuardedScaledOffset_005a6440(unsigned int address_word) const;
};

unsigned int WordOffset_5a6440::GetGuardedScaledOffset_005a6440(unsigned int address_word) const
{
    if (!view.offset_gate) {
        return 0;
    }
    return (address_word - view.base_address_word) >> 2;
}

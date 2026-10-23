// Unknown4A5690Record::operator=(Unknown4A5690Record const &) (0x004A5690)
#include "shared/unknown_base_539000.hpp"
// @ref ??4UnknownBase539000@@QAEAAV0@ABV0@@Z=00539000

// A record of 0x54 bytes assigned member by member after its base.
class Unknown4A5690Record : public UnknownBase539000 {
public:
    Unknown4A5690Record &operator=(Unknown4A5690Record const &other);   // 0x004A5690
    int unknown_0c;
    int unknown_10;
    int unknown_14;
    int unknown_18;
    char unknown_1c;
    char unknown_1d;
    char unknown_1e;
    int unknown_20;
    int unknown_24;
    int unknown_28;
    char unknown_2c;
    char unknown_2d;
    char unknown_2e;
    int unknown_30;
    int unknown_34;
    int unknown_38;
    int unknown_3c;
    int unknown_40;
    char unknown_44;
    int unknown_48;
    int unknown_4c;
    int unknown_50;
};

Unknown4A5690Record &Unknown4A5690Record::operator=(Unknown4A5690Record const &other)
{
    UnknownBase539000::operator=(other);
    unknown_0c = other.unknown_0c;
    unknown_10 = other.unknown_10;
    unknown_14 = other.unknown_14;
    unknown_18 = other.unknown_18;
    unknown_1c = other.unknown_1c;
    unknown_1d = other.unknown_1d;
    unknown_1e = other.unknown_1e;
    unknown_20 = other.unknown_20;
    unknown_24 = other.unknown_24;
    unknown_28 = other.unknown_28;
    unknown_2c = other.unknown_2c;
    unknown_2d = other.unknown_2d;
    unknown_2e = other.unknown_2e;
    unknown_30 = other.unknown_30;
    unknown_34 = other.unknown_34;
    unknown_38 = other.unknown_38;
    unknown_3c = other.unknown_3c;
    unknown_40 = other.unknown_40;
    unknown_44 = other.unknown_44;
    unknown_48 = other.unknown_48;
    unknown_4c = other.unknown_4c;
    unknown_50 = other.unknown_50;
    return *this;
}

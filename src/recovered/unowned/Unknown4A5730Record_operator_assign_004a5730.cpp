// Unknown4A5730Record::operator=(Unknown4A5730Record const &) (0x004A5730)
#include "shared/unknown_base_539000.hpp"
// @ref ??4UnknownBase539000@@QAEAAV0@ABV0@@Z=00539000

// A record of 0x24 bytes assigned member by member after its base.
class Unknown4A5730Record : public UnknownBase539000 {
public:
    Unknown4A5730Record &operator=(Unknown4A5730Record const &other);   // 0x004A5730
    int unknown_0c;
    int unknown_10;
    int unknown_14;
    int unknown_18;
    char unknown_1c;
    char unknown_1d;
    char unknown_1e;
    int unknown_20;
};

Unknown4A5730Record &Unknown4A5730Record::operator=(Unknown4A5730Record const &other)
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
    return *this;
}

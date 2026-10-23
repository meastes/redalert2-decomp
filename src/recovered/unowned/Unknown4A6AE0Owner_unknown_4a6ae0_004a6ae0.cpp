// Unknown4A6AE0Owner::unknown_4a6ae0() (0x004A6AE0)
// Runs the 0x004A6A10 step once per used element, then empties the list (+0x10, +0x28).
// @ref ?unknown_4a6a10@Unknown4A6AE0Owner@@QAEXH@Z=004a6a10
class Unknown4A6AE0Owner {
public:
    void unknown_4a6ae0();
    void unknown_4a6a10(int unknown);               // 0x004A6A10
    char unknown_pad0[0xc];
    bool unknown_0c;
    int unknown_10;
    char unknown_pad1[0x14];
    int unknown_28;
};
void Unknown4A6AE0Owner::unknown_4a6ae0()
{
    unknown_0c = false;
    for (int count = unknown_10; count > 0; count--) {
        unknown_4a6a10(0);
    }
    unknown_10 = 0;
    unknown_28 = 0;
}

// 0x004314a0: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined1 __thiscall Set_Bold_004314a0(int param_1,undefined1 param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004314a0 {

struct Owner_004314a0 { unsigned char Set_Bold_004314a0(unsigned char bold); };

unsigned char Owner_004314a0::Set_Bold_004314a0(unsigned char bold)
{
    int self = (int)this;
    unsigned char previous;

    previous = (unsigned char)(*(unsigned char *)(self + 0x40));
    *(unsigned char *)(self + 0x40) = bold;
    return previous;
}

}  // namespace seed_004314a0

// 0x00661940: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall Used_Local_Count_00661940(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00661940 {

int __fastcall Used_Local_Count_00661940(int scenario)
{
    int count;
    char *name;
    int remaining;

    count = (int)(0);
    name = (char *)(scenario + 0x1a12);
    remaining = (int)(0x32);
    do {
        if (*name != '\0') {
            count = (int)(count + 1);
        }
        name = (char *)(name + 0x29);
        remaining = (int)(remaining + -1);
    } while (remaining != 0);
    return count;
}

}  // namespace seed_00661940

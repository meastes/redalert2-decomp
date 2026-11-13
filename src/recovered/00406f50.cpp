// 0x00406f50: function not yet identified
//
// Body: 21 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void FUN_00406f50(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406f50 {

extern void  Audio_DS_Stop_Primary_0040a860(void);
extern "C" unsigned int DAT_00831440;

void  FUN_00406f50(void)
{
    if (DAT_00831440 == 0) {
        Audio_DS_Stop_Primary_0040a860();
    }
    DAT_00831440 = DAT_00831440 + 1;
    return;
}

}  // namespace seed_00406f50

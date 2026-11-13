// 0x00406f70: function not yet identified
//
// Body: 23 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void FUN_00406f70(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406f70 {

extern void  Audio_DS_Restart_Primary_0040a870(void);
extern "C" unsigned int DAT_00831440;

void  FUN_00406f70(void)
{
    if ((DAT_00831440 != 0) && (DAT_00831440 = DAT_00831440 + -1, DAT_00831440 == 0)) {
        Audio_DS_Restart_Primary_0040a870();
        return;
    }
    return;
}

}  // namespace seed_00406f70

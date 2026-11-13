// 0x005c8660: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: bool __fastcall Is_Host_Name_005c8660(undefined4 param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005c8660 {

extern unsigned int  Compare_Wide_007837d3(unsigned short *, unsigned short *);
extern "C" unsigned int host_name_00a3f618;

bool __fastcall Is_Host_Name_005c8660(unsigned int name)
{
    int result;

    result = (int)(Compare_Wide_007837d3((unsigned short *)(name), (unsigned short *)(&host_name_00a3f618)));
    return result == 0;
}

}  // namespace seed_005c8660

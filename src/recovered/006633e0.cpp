// 0x006633e0: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall Clear_Waypoint_006633e0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006633e0 {

extern "C" unsigned int waypoint_none_00ab6e88;

struct Owner_006633e0 { void Clear_Waypoint_006633e0(int index); };

void Owner_006633e0::Clear_Waypoint_006633e0(int index)
{
    int self = (int)this;
    *(unsigned int *)(self + 0x632 + index * 4) = waypoint_none_00ab6e88;
    return;
}

}  // namespace seed_006633e0

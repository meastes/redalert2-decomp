// 0x00663420: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall Get_Waypoint_CellClass_00663420(int param_1,int param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00663420 {

struct Callee_00548070 { unsigned int Cell_At_00548070(short *); };
extern "C" unsigned int DAT_008324e0;

struct Owner_00663420 { void Get_Waypoint_CellClass_00663420(int index); };

void Owner_00663420::Get_Waypoint_CellClass_00663420(int index)
{
    int self = (int)this;
    ((Callee_00548070*)(&DAT_008324e0))->Cell_At_00548070((short *)(self + 0x632 + index * 4));
    return;
}

}  // namespace seed_00663420

// 0x006816b0: function not yet identified
//
// Owner: SidebarClass::SBGadgetClass, virtual slot 31 (vtable +0x7c) (from RTTI/vtables).
// Body: 22 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_006816b0(void)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006816b0 {

struct Callee_0059f250 { unsigned int Override_Mouse_Shape_0059f250(int mouse_shape, char wsmall); };
extern "C" unsigned int DAT_008324e0;

unsigned int __stdcall FUN_006816b0(int unused_0, int unused_1)
{
    ((Callee_0059f250*)(&DAT_008324e0))->Override_Mouse_Shape_0059f250((int)(0), (char)(0));
    return 1;
}

}  // namespace seed_006816b0

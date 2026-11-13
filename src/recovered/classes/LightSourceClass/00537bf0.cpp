// 0x00537bf0: function not yet identified
//
// Owner: LightSourceClass, virtual slot 6 (vtable +0x18) (from RTTI/vtables).
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int FUN_00537bf0(undefined4 param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00537bf0 {

extern unsigned int __stdcall FUN_004100c0(int, int, int);

int __stdcall FUN_00537bf0(unsigned int param_1, unsigned int param_2, unsigned int param_3)
{
    int iVar1;

    iVar1 = (int)(FUN_004100c0((int)(param_1), (int)(param_2), (int)(param_3)));
    if (iVar1 >= 0) {
        iVar1 = (int)(0);
    }
    return iVar1;
}

}  // namespace seed_00537bf0

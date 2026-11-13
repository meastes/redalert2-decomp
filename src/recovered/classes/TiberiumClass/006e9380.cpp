// 0x006e9380: function not yet identified
//
// Owner: TiberiumClass, virtual slot 7 (vtable +0x1c) (from RTTI/vtables).
// Body: 47 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int GetSizeMax_006e9380(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006e9380 {

extern unsigned int __stdcall AbstractClass_GetSizeMax_00410180(int *, int *);

int __stdcall GetSizeMax_006e9380(int self, int *size)
{
    int result;

    result = (int)(AbstractClass_GetSizeMax_00410180((int *)(self), (int *)(size)));
    if (result >= 0) {
        *size = *size + *(int *)(self + 0xd4) * 4 + 4;
        result = (int)(0);
    }
    return result;
}

}  // namespace seed_006e9380

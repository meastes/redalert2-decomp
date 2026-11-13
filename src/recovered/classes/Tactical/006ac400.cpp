// 0x006ac400: function not yet identified
//
// Owner: Tactical, virtual slot 6 (vtable +0x18) (from RTTI/vtables).
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int Save_006ac400(undefined4 param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006ac400 {

extern unsigned int __stdcall AbstractClass_Save_004100c0(int, int, int);

int __stdcall Save_006ac400(unsigned int self, unsigned int stream, unsigned int clear_dirty)
{
    int result;

    result = (int)(AbstractClass_Save_004100c0((int)(self), (int)(stream), (int)(clear_dirty)));
    if (result >= 0) {
        result = (int)(0);
    }
    return result;
}

}  // namespace seed_006ac400

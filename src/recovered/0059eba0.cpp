// 0x0059eba0: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 18 sites (unconditional call).
// Ghidra prototype: void __fastcall MotionLibrary_dtor_0059eba0(int param_1)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0059eba0 {

extern void  operator_delete_00781d3b(unsigned int);

void __fastcall MotionLibrary_dtor_0059eba0(int self)
{
    if (*(int *)(self + 0xc) != 0) {
        operator_delete_00781d3b((unsigned int)(*(int *)(self + 0xc)));
    }
    *(unsigned int *)(self + 0xc) = 0;
    return;
}

}  // namespace seed_0059eba0

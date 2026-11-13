// 0x00600510: function not yet identified
//
// Body: 75 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: void __thiscall Set_Wide_Text_00600510(int param_1,short *param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//   Wide_Length_00783605 -> src/recovered/00783605.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00600510 {

extern void  operator_delete_00781d3b(unsigned int);
extern unsigned int  Wide_Length_00783605(short *);
extern void  Wide_Copy_00783689(short *, short *);
extern "C" unsigned int __cdecl operator_new(...);  // @ref _operator_new=00782017

struct Owner_00600510 { void Set_Wide_Text_00600510(short *text); };

void Owner_00600510::Set_Wide_Text_00600510(short *text)
{
    int self = (int)this;
    int length;
    void *copy;

    if (*(int *)(self + 0x28) != 0) {
        operator_delete_00781d3b((unsigned int)(*(int *)(self + 0x28)));
        *(unsigned int *)(self + 0x28) = 0;
    }
    if ((text != (short *)0x0) && (*text != 0)) {
        length = (int)(Wide_Length_00783605((short *)(text)));
        copy = (void *)(operator_new(length * 2 + 2));
        *(void **)(self + 0x28) = copy;
        Wide_Copy_00783689((short *)(copy), (short *)(text));
    }
    return;
}

}  // namespace seed_00600510

// 0x006ea7f0: function not yet identified
//
// Body: 135 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall Clear_Growth_006ea7f0(int param_1)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006ea7f0 {

extern void  operator_delete_00781d3b(unsigned int);

void __fastcall Clear_Growth_006ea7f0(int self)
{
    int *queue;
    int slot;

    queue = (int *)(*(int **)(self + 0x110));
    if (queue != (int *)0x0) {
        slot = (int)(0);
        if (*queue >= 0) {
            do {
                slot = (int)(slot + 1);
                *(unsigned int *)(queue[2] + -4 + slot * 4) = 0;
            } while (slot <= *queue);
        }
        *queue = 0;
        slot = (int)(*(int *)(self + 0x110));
        if (slot != 0) {
            operator_delete_00781d3b((unsigned int)(*(unsigned int *)(slot + 8)));
            operator_delete_00781d3b((unsigned int)(slot));
        }
        *(unsigned int *)(self + 0x110) = 0;
    }
    if (*(int *)(self + 0x118) != 0) {
        operator_delete_00781d3b((unsigned int)(*(int *)(self + 0x118)));
        *(unsigned int *)(self + 0x118) = 0;
    }
    if (*(int *)(self + 0x114) != 0) {
        operator_delete_00781d3b((unsigned int)(*(int *)(self + 0x114)));
        *(unsigned int *)(self + 0x114) = 0;
    }
    *(unsigned int *)(self + 0x10c) = 0;
    return;
}

}  // namespace seed_006ea7f0

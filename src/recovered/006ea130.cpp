// 0x006ea130: function not yet identified
//
// Body: 172 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call, unconditional jump).
// Ghidra prototype: void Deinit_Tiberium_Growth_System_006ea130(void)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_006ea130 {

extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int Tiberiums_Vector_00ac0b34;
extern "C" int Tiberiums_ActiveCount_00ac0b40;

void  Deinit_Tiberium_Growth_System_006ea130(void)
{
    int tiberium;
    int *queue;
    int slot;
    int index;

    index = (int)(0);
    if (0 < Tiberiums_ActiveCount_00ac0b40) {
        do {
            tiberium = (int)(*(int *)(Tiberiums_Vector_00ac0b34 + index * 4));
            queue = (int *)(*(int **)(tiberium + 0x110));
            if (queue != (int *)0x0) {
                slot = (int)(0);
                if (*queue >= 0) {
                    do {
                        slot = (int)(slot + 1);
                        *(unsigned int *)(queue[2] + -4 + slot * 4) = 0;
                    } while (slot <= *queue);
                }
                *queue = 0;
                slot = (int)(*(int *)(tiberium + 0x110));
                if (slot != 0) {
                    operator_delete_00781d3b((unsigned int)(*(unsigned int *)(slot + 8)));
                    operator_delete_00781d3b((unsigned int)(slot));
                }
                *(unsigned int *)(tiberium + 0x110) = 0;
            }
            if (*(int *)(tiberium + 0x118) != 0) {
                operator_delete_00781d3b((unsigned int)(*(int *)(tiberium + 0x118)));
                *(unsigned int *)(tiberium + 0x118) = 0;
            }
            if (*(int *)(tiberium + 0x114) != 0) {
                operator_delete_00781d3b((unsigned int)(*(int *)(tiberium + 0x114)));
                *(unsigned int *)(tiberium + 0x114) = 0;
            }
            *(unsigned int *)(tiberium + 0x10c) = 0;
            index = (int)(index + 1);
        } while (index < Tiberiums_ActiveCount_00ac0b40);
    }
    return;
}

}  // namespace seed_006ea130

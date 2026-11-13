// 0x0069b120: function not yet identified
//
// Body: 76 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall SubTitle_Set_Caption_0069b120(int param_1,int param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//   FUN_00783605 -> src/recovered/00783605.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0069b120 {

extern void  FUN_00781d3b(unsigned int allocation_address);
extern unsigned int  FUN_00783605(short *text_argument);
extern void  FUN_00783689(short *destination_buffer, short *source_buffer);
extern "C" unsigned int __cdecl operator_new(...);  // @ref _operator_new=00782017

struct Owner_0069b120 { void SubTitle_Set_Caption_0069b120(int source_text); };

void Owner_0069b120::SubTitle_Set_Caption_0069b120(int source_text)
{
    int object_address = (int)this;
    int length;
    void *text_buffer;

    if (*(int *)(object_address + 0x14) != 0) {
        FUN_00781d3b((unsigned int)(*(int *)(object_address + 0x14)));
        *(unsigned int *)(object_address + 0x14) = 0;
    }
    if (source_text != 0) {
        length = (int)(FUN_00783605((short *)(source_text)));
        text_buffer = (void *)(operator_new(length * 2 + 2));
        *(void **)(object_address + 0x14) = text_buffer;
        if (text_buffer != (void *)0x0) {
            FUN_00783689((short *)(text_buffer), (short *)(source_text));
        }
    }
    return;
}

}  // namespace seed_0069b120

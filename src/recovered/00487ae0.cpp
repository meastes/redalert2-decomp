// 0x00487ae0: function not yet identified
//
// Body: 109 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __thiscall BlitForward_00487ae0(int param_1,ushort *param_2,char *param_3,int param_4,int param_5,ushort *param_6)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.

namespace seed_00487ae0 {

extern "C" unsigned int DepthBuffer_00839c6c;

struct Owner_00487ae0 { void BlitForward_00487ae0(unsigned short *dest, char *source, int length, int z_min, unsigned short *z_buff, int a_buff, int alpha_level, int warp_offset); };

void Owner_00487ae0::BlitForward_00487ae0(unsigned short *dest, char *source, int length, int z_min, unsigned short *z_buff, int a_buff, int alpha_level, int warp_offset)
{
    int self = (int)this;
    unsigned short *z_ptr;
    int depth_buffer;

    z_ptr = (unsigned short *)(z_buff);
    if (0 < length) {
        z_buff = (unsigned short *)length;
        depth_buffer = (int)(DepthBuffer_00839c6c);
        do {
            if ((z_min < (int)(unsigned int)*z_ptr) && (*source != '\0')) {
                *dest = *dest >> 1 & *(unsigned short *)(self + 4);
                *z_ptr = (unsigned short)z_min;
                depth_buffer = (int)(DepthBuffer_00839c6c);
            }
            z_ptr = (unsigned short *)(z_ptr + 1);
            source = (char *)(source + 1);
            dest = (unsigned short *)(dest + 1);
            if (z_ptr >= *(unsigned short **)(depth_buffer + 0x1c)) {
                z_ptr = (unsigned short *)((int)z_ptr - *(int *)(depth_buffer + 0x20));
            }
            z_buff = (unsigned short *)((int)z_buff + -1);
        } while (z_buff != (unsigned short *)0x0);
    }
    return;
}

}  // namespace seed_00487ae0

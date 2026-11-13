// 0x007693f0: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void unknown_free_block_00b2ad70_007693f0(void)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_007693f0 {

extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int unknown_wdt_block_00b2ad70;

void  unknown_free_block_00b2ad70_007693f0(void)
{
    if (unknown_wdt_block_00b2ad70 != 0) {
        operator_delete_00781d3b((unsigned int)(unknown_wdt_block_00b2ad70));
        unknown_wdt_block_00b2ad70 = 0;
    }
    return;
}

}  // namespace seed_007693f0

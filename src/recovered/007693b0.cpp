// 0x007693b0: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void unknown_free_block_00b2ad60_007693b0(void)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_007693b0 {

extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int unknown_wdt_block_00b2ad60;

void  unknown_free_block_00b2ad60_007693b0(void)
{
    if (unknown_wdt_block_00b2ad60 != 0) {
        operator_delete_00781d3b((unsigned int)(unknown_wdt_block_00b2ad60));
        unknown_wdt_block_00b2ad60 = 0;
    }
    return;
}

}  // namespace seed_007693b0

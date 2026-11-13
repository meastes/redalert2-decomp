// 0x00769620: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall unknown_set_block_00b2ad60_00769620(undefined4 param_1)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00769620 {

extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int unknown_wdt_block_00b2ad60;

void __fastcall unknown_set_block_00b2ad60_00769620(unsigned int block)
{
    if (unknown_wdt_block_00b2ad60 != 0) {
        operator_delete_00781d3b((unsigned int)(unknown_wdt_block_00b2ad60));
    }
    unknown_wdt_block_00b2ad60 = block;
    return;
}

}  // namespace seed_00769620

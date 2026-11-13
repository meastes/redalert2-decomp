// 0x00769390: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void unknown_init_block_00b2ad60_00769390(void)
// Callees with accepted source:
//   unknown_free_block_00b2ad60_007693b0 -> src/recovered/007693b0.cpp
//   atexit_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00769390 {

extern void __cdecl unknown_free_block_00b2ad60_007693b0(void);
extern unsigned int  atexit_0078298a(unsigned int);
extern "C" unsigned int unknown_wdt_block_00b2ad60;

void  unknown_init_block_00b2ad60_00769390(void)
{
    unknown_wdt_block_00b2ad60 = 0;
    atexit_0078298a((unsigned int)(unknown_free_block_00b2ad60_007693b0));
    return;
}

}  // namespace seed_00769390

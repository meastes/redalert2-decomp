// 0x00668390: function not yet identified
//
// Owner: ScoreTimeClass, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 32 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_00668390(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00668390 {

extern void  FUN_00781d3b(unsigned int allocation_address);
extern "C" void* PTR_FUN_007a928c;

struct Owner_00668390 { unsigned int * FUN_00668390(unsigned char deletion_flags); };

unsigned int * Owner_00668390::FUN_00668390(unsigned char deletion_flags)
{
    unsigned int * object_words = (unsigned int *)this;
    *object_words = (unsigned int)(&PTR_FUN_007a928c);
    if ((deletion_flags & 1) != 0) {
        FUN_00781d3b((unsigned int)(object_words));
    }
    return object_words;
}

}  // namespace seed_00668390

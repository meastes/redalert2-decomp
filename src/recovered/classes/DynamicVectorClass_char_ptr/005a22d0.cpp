// 0x005a22d0: function not yet identified
//
// Owner: DynamicVectorClass<char *>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 73 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall FUN_005a22d0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005a22d0 {

extern void  FUN_00781d3b(unsigned int allocation_address);
extern "C" void* PTR_FUN_007a6604;

struct Owner_005a22d0 { unsigned int * FUN_005a22d0(unsigned char deletion_flags); };

unsigned int * Owner_005a22d0::FUN_005a22d0(unsigned char deletion_flags)
{
    unsigned int * object_words = (unsigned int *)this;
    *object_words = (unsigned int)(&PTR_FUN_007a6604);
    if ((object_words[1] != 0) && (*(char *)((int)object_words + 0xd) != '\0')) {
        FUN_00781d3b((unsigned int)(object_words[1]));
        object_words[1] = 0;
    }
    *(unsigned char *)((int)object_words + 0xd) = 0;
    object_words[2] = 0;
    if ((deletion_flags & 1) != 0) {
        FUN_00781d3b((unsigned int)(object_words));
    }
    return object_words;
}

}  // namespace seed_005a22d0

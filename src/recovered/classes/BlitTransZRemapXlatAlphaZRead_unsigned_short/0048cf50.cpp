// 0x0048cf50: function not yet identified
//
// Owner: BlitTransZRemapXlatAlphaZRead<unsigned short>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 59 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_0048cf50(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0048cf50 {

struct Callee_0041e510 { void Deinit_0041e510(int); };
extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int AlphaLightingRemapInit_008315b8;
extern "C" void* BlitTransZRemapXlatAlphaZRead_unsigned_short_vtable_0079e1fc;
extern "C" void* Blitter_vtable_0079e52c;

struct Owner_0048cf50 { unsigned int * scalar_deleting_destructor_0048cf50(unsigned char flags); };

unsigned int * Owner_0048cf50::scalar_deleting_destructor_0048cf50(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&BlitTransZRemapXlatAlphaZRead_unsigned_short_vtable_0079e1fc);
    ((Callee_0041e510*)(&AlphaLightingRemapInit_008315b8))->Deinit_0041e510((int)(self[3]));
    self[3] = 0;
    *self = (unsigned int)(&Blitter_vtable_0079e52c);
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_0048cf50

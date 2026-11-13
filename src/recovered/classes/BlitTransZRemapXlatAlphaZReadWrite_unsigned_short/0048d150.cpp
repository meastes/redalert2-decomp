// 0x0048d150: function not yet identified
//
// Owner: BlitTransZRemapXlatAlphaZReadWrite<unsigned short>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 59 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_0048d150(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0048d150 {

struct Callee_0041e510 { void Deinit_0041e510(int); };
extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int AlphaLightingRemapInit_008315b8;
extern "C" void* BlitTransZRemapXlatAlphaZReadWrite_unsigned_short_vtable_0079e17c;
extern "C" void* Blitter_vtable_0079e52c;

struct Owner_0048d150 { unsigned int * scalar_deleting_destructor_0048d150(unsigned char flags); };

unsigned int * Owner_0048d150::scalar_deleting_destructor_0048d150(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&BlitTransZRemapXlatAlphaZReadWrite_unsigned_short_vtable_0079e17c);
    ((Callee_0041e510*)(&AlphaLightingRemapInit_008315b8))->Deinit_0041e510((int)(self[3]));
    self[3] = 0;
    *self = (unsigned int)(&Blitter_vtable_0079e52c);
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_0048d150

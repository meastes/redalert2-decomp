// 0x0048d1d0: function not yet identified
//
// Owner: BlitTransLucent50AlphaZReadWrite<unsigned short>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 59 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_0048d1d0(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0048d1d0 {

struct Callee_0041e510 { void Deinit_0041e510(int); };
extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int AlphaLightingRemapInit_008315b8;
extern "C" void* BlitTransLucent50AlphaZReadWrite_unsigned_short_vtable_0079e15c;
extern "C" void* Blitter_vtable_0079e52c;

struct Owner_0048d1d0 { unsigned int * scalar_deleting_destructor_0048d1d0(unsigned char flags); };

unsigned int * Owner_0048d1d0::scalar_deleting_destructor_0048d1d0(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&BlitTransLucent50AlphaZReadWrite_unsigned_short_vtable_0079e15c);
    ((Callee_0041e510*)(&AlphaLightingRemapInit_008315b8))->Deinit_0041e510((int)(self[2]));
    self[2] = 0;
    *self = (unsigned int)(&Blitter_vtable_0079e52c);
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_0048d1d0

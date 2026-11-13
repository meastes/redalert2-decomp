// 0x0048d930: function not yet identified
//
// Owner: RLEBlitTransLucent25AlphaZReadWrite<unsigned short>, virtual slot 0 (vtable +0x0) (from RTTI/vtables).
// Body: 59 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_0048d930(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0048d930 {

struct Callee_0041e510 { void Deinit_0041e510(int); };
extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int AlphaLightingRemapInit_008315b8;
extern "C" void* RLEBlitTransLucent25AlphaZReadWrite_unsigned_short_vtable_0079df78;
extern "C" void* RLEBlitter_vtable_0079e53c;

struct Owner_0048d930 { unsigned int * scalar_deleting_destructor_0048d930(unsigned char flags); };

unsigned int * Owner_0048d930::scalar_deleting_destructor_0048d930(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&RLEBlitTransLucent25AlphaZReadWrite_unsigned_short_vtable_0079df78);
    ((Callee_0041e510*)(&AlphaLightingRemapInit_008315b8))->Deinit_0041e510((int)(self[2]));
    self[2] = 0;
    *self = (unsigned int)(&RLEBlitter_vtable_0079e53c);
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_0048d930

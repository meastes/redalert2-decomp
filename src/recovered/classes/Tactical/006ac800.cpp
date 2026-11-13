// 0x006ac800: function not yet identified
//
// Owner: Tactical, virtual slot 8 (vtable +0x20) (from RTTI/vtables).
// Body: 67 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 * __thiscall scalar_deleting_destructor_006ac800(undefined4 *param_1,byte param_2)
// Callees with accepted source:
//   AbstractClass_dtor_0040ff90 -> src/recovered/classes/AbstractClass/0040ff90.cpp
//   operator_delete_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006ac800 {

extern void __fastcall AbstractClass_dtor_0040ff90(void);
extern void  operator_delete_00781d3b(unsigned int);
extern "C" unsigned int TacticalMap_0083996c;
extern "C" void* Tactical_INoticeSource_vtable_007ac544;
extern "C" void* Tactical_INoticeSink_vtable_007ac54c;
extern "C" void* Tactical_IRTTITypeInfo_vtable_007ac554;
extern "C" void* Tactical_vtable_007ac570;

struct Owner_006ac800 { unsigned int * scalar_deleting_destructor_006ac800(unsigned char flags); };

unsigned int * Owner_006ac800::scalar_deleting_destructor_006ac800(unsigned char flags)
{
    unsigned int * self = (unsigned int *)this;
    *self = (unsigned int)(&Tactical_vtable_007ac570);
    self[1] = (unsigned int)(&Tactical_IRTTITypeInfo_vtable_007ac554);
    self[2] = (unsigned int)(&Tactical_INoticeSink_vtable_007ac54c);
    self[3] = (unsigned int)(&Tactical_INoticeSource_vtable_007ac544);
    TacticalMap_0083996c = 0;
    AbstractClass_dtor_0040ff90();
    if ((flags & 1) != 0) {
        operator_delete_00781d3b((unsigned int)(self));
    }
    return self;
}

}  // namespace seed_006ac800

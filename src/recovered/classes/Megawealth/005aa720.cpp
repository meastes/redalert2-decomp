// 0x005aa720: function not yet identified
//
// Owner: Megawealth, stores the Megawealth vtable (constructor or destructor) (from RTTI/vtables).
// Body: 52 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 * __thiscall Megawealth_ctor_005aa720(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6,undefined4 param_7)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_005aa720 {

struct Callee_005b6cd0 { void MultiplayerGameMode_ctor_005b6cd0(unsigned int, unsigned int, unsigned int, unsigned int, unsigned char, unsigned int); };
extern "C" void* Megawealth_vtable_007a6aa4;

struct Owner_005aa720 { unsigned int * Megawealth_ctor_005aa720(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int flag, unsigned int e); };

unsigned int * Owner_005aa720::Megawealth_ctor_005aa720(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int flag, unsigned int e)
{
    unsigned int * self = (unsigned int *)this;
    ((Callee_005b6cd0*)(self))->MultiplayerGameMode_ctor_005b6cd0((unsigned int)(a), (unsigned int)(b), (unsigned int)(c), (unsigned int)(d), (unsigned char)(flag), (unsigned int)(e));
    *self = (unsigned int)(&Megawealth_vtable_007a6aa4);
    return self;
}

}  // namespace seed_005aa720

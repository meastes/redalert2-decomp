// 0x0065b4b0: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void unknown_timer_init_0065b4b0(void)
// Callees with accepted source:
//   unknown_timer_atexit_0065b4e0 -> src/recovered/0065b4e0.cpp
//   atexit_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0065b4b0 {

extern void __cdecl unknown_timer_atexit_0065b4e0(void);
struct Callee_0069a430 { unsigned int SystemTimer_Value_0069a430(); };
extern unsigned int  atexit_0078298a(unsigned int);
extern "C" unsigned int unknown_system_timer_00ab6eac;
extern "C" unsigned int _unknown_timer_start_00ab6ea8;
extern "C" unsigned int _unknown_timer_accum_00ab6eb0;

void  unknown_timer_init_0065b4b0(void)
{
    _unknown_timer_start_00ab6ea8 = ((Callee_0069a430*)(&unknown_system_timer_00ab6eac))->SystemTimer_Value_0069a430();
    _unknown_timer_accum_00ab6eb0 = 0;
    atexit_0078298a((unsigned int)(unknown_timer_atexit_0065b4e0));
    return;
}

}  // namespace seed_0065b4b0

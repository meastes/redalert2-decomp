// 0x0073bfc0: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void unknown_timer_init_0073bfc0(void)
// Callees with accepted source:
//   unknown_timer_atexit_0073bff0 -> src/recovered/0073bff0.cpp
//   atexit_0078298a -> src/recovered/0078298a.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0073bfc0 {

struct Callee_0069a430 { unsigned int SystemTimer_Value_0069a430(); };
extern void __cdecl unknown_timer_atexit_0073bff0(void);
extern unsigned int  atexit_0078298a(unsigned int);
extern "C" unsigned int unknown_timer_start_00b292e8;
extern "C" unsigned int unknown_system_timer_00b292ec;
extern "C" unsigned int unknown_timer_accum_00b292f0;

void  unknown_timer_init_0073bfc0(void)
{
    unknown_timer_start_00b292e8 = ((Callee_0069a430*)(&unknown_system_timer_00b292ec))->SystemTimer_Value_0069a430();
    unknown_timer_accum_00b292f0 = 0;
    atexit_0078298a((unsigned int)(unknown_timer_atexit_0073bff0));
    return;
}

}  // namespace seed_0073bfc0

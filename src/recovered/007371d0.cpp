extern "C" double global_7371d0_79a700_f64;
extern "C" double global_7371d0_79a6f8_f64;
extern "C" double global_7371d0_b25f60_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_7371d0(double);
extern "C" void __cdecl recover_7371d0() { double value = pow(global_7371d0_79a700_f64, global_7371d0_79a6f8_f64); global_7371d0_b25f60_f64 = math_7371d0(value + value); }

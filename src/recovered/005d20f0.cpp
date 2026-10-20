extern "C" double global_5d20f0_79a700_f64;
extern "C" double global_5d20f0_79a6f8_f64;
extern "C" double global_5d20f0_a72ee8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5d20f0(double);
extern "C" void __cdecl recover_5d20f0() { double value = pow(global_5d20f0_79a700_f64, global_5d20f0_79a6f8_f64); global_5d20f0_a72ee8_f64 = math_5d20f0(value + value); }

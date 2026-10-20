extern "C" double global_60d7a0_79a700_f64;
extern "C" double global_60d7a0_79a6f8_f64;
extern "C" double global_60d7a0_a765d0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_60d7a0(double);
extern "C" void __cdecl recover_60d7a0() { double value = pow(global_60d7a0_79a700_f64, global_60d7a0_79a6f8_f64); global_60d7a0_a765d0_f64 = math_60d7a0(value + value); }

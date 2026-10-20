extern "C" double global_53cdf0_79a700_f64;
extern "C" double global_53cdf0_79a6f8_f64;
extern "C" double global_53cdf0_a6ea48_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_53cdf0(double);
extern "C" void __cdecl recover_53cdf0() { double value = pow(global_53cdf0_79a700_f64, global_53cdf0_79a6f8_f64); global_53cdf0_a6ea48_f64 = math_53cdf0(value + value); }

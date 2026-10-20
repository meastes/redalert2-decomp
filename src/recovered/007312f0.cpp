extern "C" double global_7312f0_79a700_f64;
extern "C" double global_7312f0_79a6f8_f64;
extern "C" double global_7312f0_b25ad0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_7312f0(double);
extern "C" void __cdecl recover_7312f0() { double value = pow(global_7312f0_79a700_f64, global_7312f0_79a6f8_f64); global_7312f0_b25ad0_f64 = math_7312f0(value + value); }

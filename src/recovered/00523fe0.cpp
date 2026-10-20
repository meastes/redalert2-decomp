extern "C" double global_523fe0_79a700_f64;
extern "C" double global_523fe0_79a6f8_f64;
extern "C" double global_523fe0_a52430_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_523fe0(double);
extern "C" void __cdecl recover_523fe0() { double value = pow(global_523fe0_79a700_f64, global_523fe0_79a6f8_f64); global_523fe0_a52430_f64 = math_523fe0(value + value); }

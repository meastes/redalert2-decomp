extern "C" double global_5283a0_79a700_f64;
extern "C" double global_5283a0_79a6f8_f64;
extern "C" double global_5283a0_a52ec0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5283a0(double);
extern "C" void __cdecl recover_5283a0() { double value = pow(global_5283a0_79a700_f64, global_5283a0_79a6f8_f64); global_5283a0_a52ec0_f64 = math_5283a0(value + value); }

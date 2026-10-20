extern "C" double global_7284a0_79a700_f64;
extern "C" double global_7284a0_79a6f8_f64;
extern "C" double global_7284a0_b25710_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_7284a0(double);
extern "C" void __cdecl recover_7284a0() { double value = pow(global_7284a0_79a700_f64, global_7284a0_79a6f8_f64); global_7284a0_b25710_f64 = math_7284a0(value + value); }

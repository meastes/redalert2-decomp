extern "C" double global_5da5e0_79a700_f64;
extern "C" double global_5da5e0_79a6f8_f64;
extern "C" double global_5da5e0_a73090_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5da5e0(double);
extern "C" void __cdecl recover_5da5e0() { double value = pow(global_5da5e0_79a700_f64, global_5da5e0_79a6f8_f64); global_5da5e0_a73090_f64 = math_5da5e0(value + value); }

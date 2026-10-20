extern "C" double global_4fb6e0_79a700_f64;
extern "C" double global_4fb6e0_79a6f8_f64;
extern "C" double global_4fb6e0_a41068_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4fb6e0(double);
extern "C" void __cdecl recover_4fb6e0() { double value = pow(global_4fb6e0_79a700_f64, global_4fb6e0_79a6f8_f64); global_4fb6e0_a41068_f64 = math_4fb6e0(value + value); }

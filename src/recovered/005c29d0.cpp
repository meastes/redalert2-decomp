extern "C" double global_5c29d0_79a700_f64;
extern "C" double global_5c29d0_79a6f8_f64;
extern "C" double global_5c29d0_a72888_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5c29d0(double);
extern "C" void __cdecl recover_5c29d0() { double value = pow(global_5c29d0_79a700_f64, global_5c29d0_79a6f8_f64); global_5c29d0_a72888_f64 = math_5c29d0(value + value); }

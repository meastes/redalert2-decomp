extern "C" double global_7135c0_79a700_f64;
extern "C" double global_7135c0_79a6f8_f64;
extern "C" double global_7135c0_ad07c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_7135c0(double);
extern "C" void __cdecl recover_7135c0() { double value = pow(global_7135c0_79a700_f64, global_7135c0_79a6f8_f64); global_7135c0_ad07c8_f64 = math_7135c0(value + value); }

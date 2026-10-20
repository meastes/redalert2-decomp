extern "C" double global_4ff450_79a700_f64;
extern "C" double global_4ff450_79a6f8_f64;
extern "C" double global_4ff450_a410e0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4ff450(double);
extern "C" void __cdecl recover_4ff450() { double value = pow(global_4ff450_79a700_f64, global_4ff450_79a6f8_f64); global_4ff450_a410e0_f64 = math_4ff450(value + value); }

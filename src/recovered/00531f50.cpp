extern "C" double global_531f50_79a700_f64;
extern "C" double global_531f50_79a6f8_f64;
extern "C" double global_531f50_a6e4e0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_531f50(double);
extern "C" void __cdecl recover_531f50() { double value = pow(global_531f50_79a700_f64, global_531f50_79a6f8_f64); global_531f50_a6e4e0_f64 = math_531f50(value + value); }

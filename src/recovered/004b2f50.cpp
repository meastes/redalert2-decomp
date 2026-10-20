extern "C" double global_4b2f50_79a700_f64;
extern "C" double global_4b2f50_79a6f8_f64;
extern "C" double global_4b2f50_8530b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4b2f50(double);
extern "C" void __cdecl recover_4b2f50() { double value = pow(global_4b2f50_79a700_f64, global_4b2f50_79a6f8_f64); global_4b2f50_8530b0_f64 = math_4b2f50(value + value); }

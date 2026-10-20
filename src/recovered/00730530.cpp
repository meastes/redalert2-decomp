extern "C" double global_730530_79a700_f64;
extern "C" double global_730530_79a6f8_f64;
extern "C" double global_730530_b259e0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_730530(double);
extern "C" void __cdecl recover_730530() { double value = pow(global_730530_79a700_f64, global_730530_79a6f8_f64); global_730530_b259e0_f64 = math_730530(value + value); }

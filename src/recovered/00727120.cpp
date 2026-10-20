extern "C" double global_727120_79a700_f64;
extern "C" double global_727120_79a6f8_f64;
extern "C" double global_727120_b25680_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_727120(double);
extern "C" void __cdecl recover_727120() { double value = pow(global_727120_79a700_f64, global_727120_79a6f8_f64); global_727120_b25680_f64 = math_727120(value + value); }

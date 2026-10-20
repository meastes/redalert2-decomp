extern "C" double global_467b40_79a700_f64;
extern "C" double global_467b40_79a6f8_f64;
extern "C" double global_467b40_8505d0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_467b40(double);
extern "C" void __cdecl recover_467b40() { double value = pow(global_467b40_79a700_f64, global_467b40_79a6f8_f64); global_467b40_8505d0_f64 = math_467b40(value + value); }

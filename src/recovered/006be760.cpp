extern "C" double global_6be760_79a700_f64;
extern "C" double global_6be760_79a6f8_f64;
extern "C" double global_6be760_ac00d0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6be760(double);
extern "C" void __cdecl recover_6be760() { double value = pow(global_6be760_79a700_f64, global_6be760_79a6f8_f64); global_6be760_ac00d0_f64 = math_6be760(value + value); }

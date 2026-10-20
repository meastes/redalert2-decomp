extern "C" double global_63b300_79a700_f64;
extern "C" double global_63b300_79a6f8_f64;
extern "C" double global_63b300_ab67b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_63b300(double);
extern "C" void __cdecl recover_63b300() { double value = pow(global_63b300_79a700_f64, global_63b300_79a6f8_f64); global_63b300_ab67b0_f64 = math_63b300(value + value); }

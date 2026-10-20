extern "C" double global_53af10_79a700_f64;
extern "C" double global_53af10_79a6f8_f64;
extern "C" double global_53af10_a6e9d0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_53af10(double);
extern "C" void __cdecl recover_53af10() { double value = pow(global_53af10_79a700_f64, global_53af10_79a6f8_f64); global_53af10_a6e9d0_f64 = math_53af10(value + value); }

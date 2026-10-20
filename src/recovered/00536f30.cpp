extern "C" double global_536f30_79a700_f64;
extern "C" double global_536f30_79a6f8_f64;
extern "C" double global_536f30_a6e7f0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_536f30(double);
extern "C" void __cdecl recover_536f30() { double value = pow(global_536f30_79a700_f64, global_536f30_79a6f8_f64); global_536f30_a6e7f0_f64 = math_536f30(value + value); }

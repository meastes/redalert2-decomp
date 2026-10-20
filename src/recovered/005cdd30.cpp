extern "C" double global_5cdd30_79a700_f64;
extern "C" double global_5cdd30_79a6f8_f64;
extern "C" double global_5cdd30_a72da0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5cdd30(double);
extern "C" void __cdecl recover_5cdd30() { double value = pow(global_5cdd30_79a700_f64, global_5cdd30_79a6f8_f64); global_5cdd30_a72da0_f64 = math_5cdd30(value + value); }
